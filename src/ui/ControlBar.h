/**
 * @file    ControlBar.h
 * @brief   播放控制条
 * @author  StartePoint
 * @date    2026-08-19
 * @version V1.0
 * @copyright Copyright (c) 2026 All Rights Reserved
 *
 * @details
 * 主要功能：播放/暂停/停止、进度、音量、全屏按钮
 * 依赖模块：PlayerEngine.h
 * 修改记录：
 *  V1.0 2026-08-19 StartePoint: 初始版本
 */

#pragma once

#include "player/PlayerTypes.h"

#include <QWidget>

class PlayerEngine;
namespace Ui {
class ControlBar;
}

class ControlBar : public QWidget
{
    Q_OBJECT

public:
    explicit ControlBar(PlayerEngine *engine, QWidget *parent = nullptr);
    ~ControlBar() override;

signals:
    void fullscreenRequested();

private slots:
    void onStateChanged(PlayerState state);
    void onPositionChanged(qint64 positionMs);
    void onDurationChanged(qint64 durationMs);

private:
    void updateTimeLabel();

    Ui::ControlBar *ui;
    PlayerEngine *m_engine;
    qint64 m_durationMs;
    qint64 m_positionMs;
    bool m_sliderPressed;
};
