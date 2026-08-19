/**
 * @file    PlayerStateMachine.cpp
 * @brief   播放会话状态迁移实现
 * @author  StartePoint
 * @date    2026-08-19
 * @version V1.0
 * @copyright Copyright (c) 2026 All Rights Reserved
 *
 * @details
 * 主要功能：实现 Idle/Ready/Playing/Paused/End/Error 迁移表
 * 依赖模块：PlayerStateMachine.h
 * 修改记录：
 *  V1.0 2026-08-19 StartePoint: 初始版本
 */

#include "PlayerStateMachine.h"

PlayerStateMachine::PlayerStateMachine()
{
    m_state = PlayerState::Idle;
}

PlayerState PlayerStateMachine::state() const
{
    return m_state;
}

PlayerTransition PlayerStateMachine::apply(PlayerEvent event)
{
    const PlayerState previous = m_state;
    PlayerState next = m_state;

    if (event == PlayerEvent::FatalError)
    {
        next = PlayerState::Error;
    }
    else if (event == PlayerEvent::StopRequested)
    {
        next = PlayerState::Idle;
    }
    else if (event == PlayerEvent::OpenSucceeded)
    {
        next = PlayerState::Ready;
    }
    else if (event == PlayerEvent::OpenFailed)
    {
        next = PlayerState::Error;
    }
    else if (event == PlayerEvent::PlayRequested)
    {
        if (m_state == PlayerState::Ready
            || m_state == PlayerState::Paused
            || m_state == PlayerState::End)
        {
            next = PlayerState::Playing;
        }
    }
    else if (event == PlayerEvent::PauseRequested)
    {
        if (m_state == PlayerState::Playing)
        {
            next = PlayerState::Paused;
        }
    }
    else if (event == PlayerEvent::EndOfStream)
    {
        if (m_state == PlayerState::Playing || m_state == PlayerState::Paused)
        {
            next = PlayerState::End;
        }
    }

    m_state = next;
    PlayerTransition result;
    result.state = m_state;
    result.changed = (m_state != previous);
    return result;
}
