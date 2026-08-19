/**
 * @file    FakePlayerEngine.h
 * @brief   无 Gst 的 PlayerEngine 替身
 * @author  StartePoint
 * @date    2026-08-19
 * @version V1.0
 * @copyright Copyright (c) 2026 All Rights Reserved
 *
 * @details
 * 主要功能：用状态机模拟播控，供测试与 UI 先行接线
 * 依赖模块：PlayerEngine.h, PlayerStateMachine.h
 * 修改记录：
 *  V1.0 2026-08-19 StartePoint: 初始版本
 */

#pragma once

#include "PlayerEngine.h"
#include "PlayerStateMachine.h"

class FakePlayerEngine : public PlayerEngine
{
    Q_OBJECT

public:
    explicit FakePlayerEngine(QObject *parent = nullptr);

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

private:
    void emitIfChanged(const PlayerTransition &transition);

    PlayerStateMachine m_machine;
    qint64 m_positionMs;
    qint64 m_durationMs;
    qreal m_volume;
    bool m_muted;
    quintptr m_windowId;
};
