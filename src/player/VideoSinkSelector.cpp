/**
 * @file    VideoSinkSelector.cpp
 * @brief   视频 sink 工厂名候选实现
 * @author  StartePoint
 * @date    2026-08-19
 * @version V1.0
 * @copyright Copyright (c) 2026 All Rights Reserved
 *
 * @details
 * 主要功能：Windows d3d11 → autovideosink；Linux glimagesink → autovideosink
 * 依赖模块：VideoSinkSelector.h
 * 修改记录：
 *  V1.0 2026-08-19 StartePoint: 初始版本
 */

#include "VideoSinkSelector.h"

QStringList VideoSinkSelector::factoryNames(bool preferHw, Os os)
{
    QStringList names;
    if (os == Os::Windows)
    {
        if (preferHw)
        {
            names.append(QStringLiteral("d3d11videosink"));
            names.append(QStringLiteral("d3dvideosink"));
        }
        names.append(QStringLiteral("autovideosink"));
    }
    else
    {
        if (preferHw)
        {
            names.append(QStringLiteral("glimagesink"));
            names.append(QStringLiteral("xvimagesink"));
        }
        names.append(QStringLiteral("autovideosink"));
    }
    return names;
}
