/**
 * @file    FakePlayerEngine.cpp
 * @brief   无 Gst 的 PlayerEngine 替身实现
 * @author  StartePoint
 * @date    2026-08-19
 * @version V1.0
 * @copyright Copyright (c) 2026 All Rights Reserved
 *
 * @details
 * 主要功能：用状态机模拟 open/play/pause/stop/seek
 * 依赖模块：FakePlayerEngine.h
 * 修改记录：
 *  V1.0 2026-08-19 StartePoint: 初始版本
 */

#include "FakePlayerEngine.h"

FakePlayerEngine::FakePlayerEngine(QObject *parent)
    : PlayerEngine(parent)
{
    m_positionMs = 0;
    m_durationMs = 0;
    m_volume = 1.0;
    m_muted = false;
    m_windowId = 0;
}

void FakePlayerEngine::emitIfChanged(const PlayerTransition &transition)
{
    if (transition.changed)
    {
        emit stateChanged(transition.state);
    }
}

void FakePlayerEngine::open(const QUrl &uri, const QStringList &subtitlePaths)
{
    Q_UNUSED(subtitlePaths);
    if (!uri.isValid() || uri.isEmpty())
    {
        emitIfChanged(m_machine.apply(PlayerEvent::OpenFailed));
        emit errorOccurred(tr("无效的媒体路径"));
        return;
    }
    m_positionMs = 0;
    m_durationMs = 100000;
    emit durationChanged(m_durationMs);
    emitIfChanged(m_machine.apply(PlayerEvent::OpenSucceeded));
}

void FakePlayerEngine::close()
{
    emitIfChanged(m_machine.apply(PlayerEvent::StopRequested));
    m_positionMs = 0;
    m_durationMs = 0;
}

void FakePlayerEngine::play()
{
    emitIfChanged(m_machine.apply(PlayerEvent::PlayRequested));
}

void FakePlayerEngine::pause()
{
    emitIfChanged(m_machine.apply(PlayerEvent::PauseRequested));
}

void FakePlayerEngine::stop()
{
    emitIfChanged(m_machine.apply(PlayerEvent::StopRequested));
    m_positionMs = 0;
}

void FakePlayerEngine::seek(qint64 positionMs)
{
    if (m_durationMs <= 0)
    {
        return;
    }
    if (positionMs < 0)
    {
        positionMs = 0;
    }
    if (positionMs > m_durationMs)
    {
        positionMs = m_durationMs;
    }
    m_positionMs = positionMs;
    emit positionChanged(m_positionMs);
}

void FakePlayerEngine::setVolume(qreal volume)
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
}

void FakePlayerEngine::setMuted(bool muted)
{
    m_muted = muted;
}

void FakePlayerEngine::setVideoWindow(quintptr windowId)
{
    m_windowId = windowId;
}

PlayerState FakePlayerEngine::state() const
{
    return m_machine.state();
}

qint64 FakePlayerEngine::positionMs() const
{
    return m_positionMs;
}

qint64 FakePlayerEngine::durationMs() const
{
    return m_durationMs;
}

bool FakePlayerEngine::hasVideo() const
{
    return m_durationMs > 0;
}
