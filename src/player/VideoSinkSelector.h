/**
 * @file    VideoSinkSelector.h
 * @brief   视频 sink 工厂名候选
 * @author  StartePoint
 * @date    2026-08-19
 * @version V1.0
 * @copyright Copyright (c) 2026 All Rights Reserved
 *
 * @details
 * 主要功能：按平台与是否优先硬解返回 Gst 元件名列表
 * 依赖模块：Qt Core
 * 修改记录：
 *  V1.0 2026-08-19 StartePoint: 初始版本
 */

#pragma once

#include <QStringList>

class VideoSinkSelector
{
public:
    enum class Os
    {
        Windows,
        Linux
    };

    static QStringList factoryNames(bool preferHw, Os os);
};
