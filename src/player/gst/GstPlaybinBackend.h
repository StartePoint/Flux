/**
 * @file    GstPlaybinBackend.h
 * @brief   playbin3 播放后端
 * @author  StartePoint
 * @date    2026-08-19
 * @version V1.0
 * @copyright Copyright (c) 2026 All Rights Reserved
 *
 * @details
 * 主要功能：URI 播放、字幕 suburi、视频 overlay、硬解回退、bus 转发
 * 依赖模块：PlayerEngine.h, PlayerStateMachine.h, VideoSinkSelector.h, GStreamer
 * 修改记录：
 *  V1.0 2026-08-19 StartePoint: 初始版本
 */

#pragma once

#include "player/PlayerEngine.h"
#include "player/PlayerStateMachine.h"

#include <QTimer>

#include <gst/gst.h>

class GstPlaybinBackend : public PlayerEngine
{
    Q_OBJECT

public:
    explicit GstPlaybinBackend(QObject *parent = nullptr);
    ~GstPlaybinBackend() override;

    void open(const QUrl &uri, const QStringList &subtitlePaths) override;
    void close() override;
    void play() override;
    void pause() override;
    void stop() override;
    void seek(qint64 positionMs) override;
    void setVolume(qreal volume) override;
    void setMuted(bool muted) override;
    void setVideoWindow(quintptr windowId) override;

    PlayerState state() const override;
    qint64 positionMs() const override;
    qint64 durationMs() const override;
    bool hasVideo() const override;

    void handleBusMessage(GstMessage *message);

private:
    void emitIfChanged(const PlayerTransition &transition);
    bool createPlaybin();
    GstElement *pickVideoSink(bool preferHw);
    void bindOverlay();
    void retrySoftwareSink();
    void destroyPlaybin();
    void pollPosition();
    static GstBusSyncReply busSync(GstBus *bus, GstMessage *message, gpointer userData);

    PlayerStateMachine m_machine;
    GstElement *m_playbin;
    GstElement *m_videoSink;
    quintptr m_windowId;
    bool m_usingHwSink;
    bool m_retriedSoftware;
    qint64 m_positionMs;
    qint64 m_durationMs;
    qreal m_volume;
    bool m_muted;
    int m_nVideo;
    QTimer m_pollTimer;
};
