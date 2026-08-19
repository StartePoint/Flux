/**
 * @file    PlayerStateMachine.h
 * @brief   播放会话状态迁移
 * @author  StartePoint
 * @date    2026-08-19
 * @version V1.0
 * @copyright Copyright (c) 2026 All Rights Reserved
 *
 * @details
 * 主要功能：根据 PlayerEvent 计算下一状态；非法事件空操作
 * 依赖模块：PlayerTypes.h
 * 修改记录：
 *  V1.0 2026-08-19 StartePoint: 初始版本
 */

#pragma once

#include "PlayerTypes.h"

struct PlayerTransition
{
    PlayerState state;
    bool changed;
};

class PlayerStateMachine
{
public:
    PlayerStateMachine();
    PlayerState state() const;
    PlayerTransition apply(PlayerEvent event);

private:
    PlayerState m_state;
};
