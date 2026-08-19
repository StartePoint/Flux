/**
 * @file    PlayerEngine.cpp
 * @brief   PlayerEngine 基类
 * @author  StartePoint
 * @date    2026-08-19
 * @version V1.0
 * @copyright Copyright (c) 2026 All Rights Reserved
 *
 * @details
 * 主要功能：QObject 基类构造
 * 依赖模块：PlayerEngine.h
 * 修改记录：
 *  V1.0 2026-08-19 StartePoint: 初始版本
 */

#include "PlayerEngine.h"

PlayerEngine::PlayerEngine(QObject *parent)
    : QObject(parent)
{
    qRegisterMetaType<PlayerState>("PlayerState");
}
