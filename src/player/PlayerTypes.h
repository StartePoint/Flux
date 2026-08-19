/**
 * @file    PlayerTypes.h
 * @brief   播放器状态与事件类型
 * @author  StartePoint
 * @date    2026-08-19
 * @version V1.0
 * @copyright Copyright (c) 2026 All Rights Reserved
 *
 * @details
 * 主要功能：定义 PlayerState / PlayerEvent
 * 依赖模块：无
 * 修改记录：
 *  V1.0 2026-08-19 StartePoint: 初始版本
 */

#pragma once

#include <QMetaType>

enum class PlayerState
{
    Idle,
    Ready,
    Playing,
    Paused,
    End,
    Error
};

enum class PlayerEvent
{
    OpenSucceeded,
    OpenFailed,
    PlayRequested,
    PauseRequested,
    StopRequested,
    EndOfStream,
    FatalError
};

Q_DECLARE_METATYPE(PlayerState)
