/**
 * @file    GstPlaybinBackend.cpp
 * @brief   playbin3 播放后端实现
 * @author  StartePoint
 * @date    2026-08-19
 * @version V1.0
 * @copyright Copyright (c) 2026 All Rights Reserved
 *
 * @details
 * 主要功能：创建 playbin、设置 uri/suburi/sink、bus 投递到 Qt 线程、硬解回退
 * 依赖模块：GstPlaybinBackend.h, gst/video/videooverlay.h
 * 修改记录：
 *  V1.0 2026-08-19 StartePoint: 初始版本
 */

#include "GstPlaybinBackend.h"

#include "player/VideoSinkSelector.h"

#include <QMetaObject>
#include <QtGlobal>

#include <gst/video/videooverlay.h>

GstPlaybinBackend::GstPlaybinBackend(QObject *parent)
    : PlayerEngine(parent)
{
    m_playbin = nullptr;
    m_videoSink = nullptr;
    m_windowId = 0;
    m_usingHwSink = false;
    m_retriedSoftware = false;
    m_positionMs = 0;
    m_durationMs = 0;
    m_volume = 1.0;
    m_muted = false;
    m_nVideo = 0;
    m_pollTimer.setInterval(200);
    connect(&m_pollTimer, &QTimer::timeout, this, [this]() {
        pollPosition();
    });
}

GstPlaybinBackend::~GstPlaybinBackend()
{
    destroyPlaybin();
}

void GstPlaybinBackend::emitIfChanged(const PlayerTransition &transition)
{
    if (transition.changed)
    {
        emit stateChanged(transition.state);
    }
}

GstBusSyncReply GstPlaybinBackend::busSync(GstBus *, GstMessage *message, gpointer userData)
{
    GstPlaybinBackend *self = static_cast<GstPlaybinBackend *>(userData);
    gst_message_ref(message);
    QMetaObject::invokeMethod(self, [self, message]() {
        self->handleBusMessage(message);
        gst_message_unref(message);
    }, Qt::QueuedConnection);
    return GST_BUS_DROP;
}

GstElement *GstPlaybinBackend::pickVideoSink(bool preferHw)
{
#ifdef Q_OS_WIN
    const VideoSinkSelector::Os os = VideoSinkSelector::Os::Windows;
#else
    const VideoSinkSelector::Os os = VideoSinkSelector::Os::Linux;
#endif
    const QStringList names = VideoSinkSelector::factoryNames(preferHw, os);
    for (const QString &name : names)
    {
        GstElement *sink = gst_element_factory_make(name.toUtf8().constData(), "flux-videosink");
        if (sink)
        {
            m_usingHwSink = preferHw && (name != QLatin1String("autovideosink"));
            return sink;
        }
    }
    return nullptr;
}

void GstPlaybinBackend::bindOverlay()
{
    if (!m_videoSink || m_windowId == 0)
    {
        return;
    }
    if (GST_IS_VIDEO_OVERLAY(m_videoSink))
    {
        gst_video_overlay_set_window_handle(GST_VIDEO_OVERLAY(m_videoSink),
                                            static_cast<guintptr>(m_windowId));
    }
}

bool GstPlaybinBackend::createPlaybin()
{
    destroyPlaybin();
    m_playbin = gst_element_factory_make("playbin3", "flux-playbin");
    if (!m_playbin)
    {
        m_playbin = gst_element_factory_make("playbin", "flux-playbin");
    }
    if (!m_playbin)
    {
        return false;
    }
    m_videoSink = pickVideoSink(true);
    if (m_videoSink)
    {
        g_object_set(m_playbin, "video-sink", m_videoSink, nullptr);
        bindOverlay();
    }
    GstBus *bus = gst_element_get_bus(m_playbin);
    gst_bus_set_sync_handler(bus, &GstPlaybinBackend::busSync, this, nullptr);
    gst_object_unref(bus);
    return true;
}

void GstPlaybinBackend::destroyPlaybin()
{
    m_pollTimer.stop();
    if (!m_playbin)
    {
        return;
    }
    GstBus *bus = gst_element_get_bus(m_playbin);
    gst_bus_set_sync_handler(bus, nullptr, nullptr, nullptr);
    gst_object_unref(bus);
    gst_element_set_state(m_playbin, GST_STATE_NULL);
    gst_object_unref(m_playbin);
    m_playbin = nullptr;
    m_videoSink = nullptr;
}

void GstPlaybinBackend::retrySoftwareSink()
{
    if (m_retriedSoftware || !m_playbin)
    {
        return;
    }
    m_retriedSoftware = true;
    GstState current = GST_STATE_NULL;
    gst_element_get_state(m_playbin, &current, nullptr, 0);
    gst_element_set_state(m_playbin, GST_STATE_NULL);
    GstElement *sink = pickVideoSink(false);
    if (!sink)
    {
        return;
    }
    m_videoSink = sink;
    g_object_set(m_playbin, "video-sink", m_videoSink, nullptr);
    bindOverlay();
    gst_element_set_state(m_playbin, current == GST_STATE_PLAYING ? GST_STATE_PLAYING : GST_STATE_PAUSED);
}

void GstPlaybinBackend::handleBusMessage(GstMessage *message)
{
    if (!message)
    {
        return;
    }
    switch (GST_MESSAGE_TYPE(message))
    {
    case GST_MESSAGE_ERROR:
    {
        GError *err = nullptr;
        gchar *debug = nullptr;
        gst_message_parse_error(message, &err, &debug);
        const QString text = QString::fromUtf8(err ? err->message : "GStreamer error");
        if (err)
        {
            g_error_free(err);
        }
        g_free(debug);
        if (m_usingHwSink && !m_retriedSoftware)
        {
            retrySoftwareSink();
            return;
        }
        emitIfChanged(m_machine.apply(PlayerEvent::FatalError));
        emit errorOccurred(text);
        break;
    }
    case GST_MESSAGE_EOS:
        emitIfChanged(m_machine.apply(PlayerEvent::EndOfStream));
        emit endOfStream();
        m_pollTimer.stop();
        break;
    case GST_MESSAGE_STATE_CHANGED:
        if (GST_MESSAGE_SRC(message) == GST_OBJECT(m_playbin))
        {
            gint nVideo = 0;
            g_object_get(m_playbin, "n-video", &nVideo, nullptr);
            m_nVideo = nVideo;
        }
        break;
    default:
        break;
    }
}

void GstPlaybinBackend::pollPosition()
{
    if (!m_playbin)
    {
        return;
    }
    gint64 pos = 0;
    gint64 dur = 0;
    if (gst_element_query_position(m_playbin, GST_FORMAT_TIME, &pos))
    {
        m_positionMs = pos / GST_MSECOND;
        emit positionChanged(m_positionMs);
    }
    if (gst_element_query_duration(m_playbin, GST_FORMAT_TIME, &dur))
    {
        const qint64 ms = dur / GST_MSECOND;
        if (ms != m_durationMs)
        {
            m_durationMs = ms;
            emit durationChanged(m_durationMs);
        }
    }
}

void GstPlaybinBackend::open(const QUrl &uri, const QStringList &subtitlePaths)
{
    close();
    m_retriedSoftware = false;
    if (!uri.isValid() || uri.isEmpty())
    {
        emitIfChanged(m_machine.apply(PlayerEvent::OpenFailed));
        emit errorOccurred(tr("无效的媒体路径"));
        return;
    }
    if (!createPlaybin())
    {
        emitIfChanged(m_machine.apply(PlayerEvent::OpenFailed));
        emit errorOccurred(tr("无法创建 playbin"));
        return;
    }
    const QByteArray uriBytes = uri.toEncoded();
    g_object_set(m_playbin, "uri", uriBytes.constData(), nullptr);
    if (!subtitlePaths.isEmpty())
    {
        const QByteArray sub = QUrl::fromLocalFile(subtitlePaths.first()).toEncoded();
        g_object_set(m_playbin, "suburi", sub.constData(), nullptr);
    }
    g_object_set(m_playbin, "volume", static_cast<gdouble>(m_volume), "mute", static_cast<gboolean>(m_muted), nullptr);
    const GstStateChangeReturn ret = gst_element_set_state(m_playbin, GST_STATE_PAUSED);
    if (ret == GST_STATE_CHANGE_FAILURE)
    {
        emitIfChanged(m_machine.apply(PlayerEvent::OpenFailed));
        emit errorOccurred(tr("无法打开媒体"));
        return;
    }
    emitIfChanged(m_machine.apply(PlayerEvent::OpenSucceeded));
}

void GstPlaybinBackend::close()
{
    destroyPlaybin();
    m_positionMs = 0;
    m_durationMs = 0;
    m_nVideo = 0;
    emitIfChanged(m_machine.apply(PlayerEvent::StopRequested));
}

void GstPlaybinBackend::play()
{
    if (!m_playbin)
    {
        return;
    }
    if (m_machine.state() == PlayerState::End)
    {
        seek(0);
    }
    if (gst_element_set_state(m_playbin, GST_STATE_PLAYING) == GST_STATE_CHANGE_FAILURE)
    {
        return;
    }
    m_pollTimer.start();
    emitIfChanged(m_machine.apply(PlayerEvent::PlayRequested));
}

void GstPlaybinBackend::pause()
{
    if (!m_playbin)
    {
        return;
    }
    gst_element_set_state(m_playbin, GST_STATE_PAUSED);
    emitIfChanged(m_machine.apply(PlayerEvent::PauseRequested));
}

void GstPlaybinBackend::stop()
{
    close();
}

void GstPlaybinBackend::seek(qint64 positionMs)
{
    if (!m_playbin)
    {
        return;
    }
    const gint64 ns = static_cast<gint64>(positionMs) * GST_MSECOND;
    gst_element_seek_simple(m_playbin, GST_FORMAT_TIME,
                            static_cast<GstSeekFlags>(GST_SEEK_FLAG_FLUSH | GST_SEEK_FLAG_KEY_UNIT),
                            ns);
}

void GstPlaybinBackend::setVolume(qreal volume)
{
    if (volume < 0.0)
    {
        volume = 0.0;
    }
    if (volume > 1.0)
    {
        volume = 1.0;
    }
    m_volume = volume;
    if (m_playbin)
    {
        g_object_set(m_playbin, "volume", static_cast<gdouble>(m_volume), nullptr);
    }
}

void GstPlaybinBackend::setMuted(bool muted)
{
    m_muted = muted;
    if (m_playbin)
    {
        g_object_set(m_playbin, "mute", static_cast<gboolean>(m_muted), nullptr);
    }
}

void GstPlaybinBackend::setVideoWindow(quintptr windowId)
{
    m_windowId = windowId;
    bindOverlay();
}

PlayerState GstPlaybinBackend::state() const
{
    return m_machine.state();
}

qint64 GstPlaybinBackend::positionMs() const
{
    return m_positionMs;
}

qint64 GstPlaybinBackend::durationMs() const
{
    return m_durationMs;
}

bool GstPlaybinBackend::hasVideo() const
{
    return m_nVideo > 0;
}
