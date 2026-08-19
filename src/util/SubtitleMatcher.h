/**
 * @file    SubtitleMatcher.h
 * @brief   同目录外挂字幕发现
 * @author  StartePoint
 * @date    2026-08-19
 * @version V1.0
 * @copyright Copyright (c) 2026 All Rights Reserved
 *
 * @details
 * 主要功能：按 basename 规则查找 .srt/.ass 并选出最佳
 * 依赖模块：Qt Core
 * 修改记录：
 *  V1.0 2026-08-19 StartePoint: 初始版本
 */

#pragma once

#include <QString>
#include <QStringList>

class SubtitleMatcher
{
public:
    static QStringList findMatches(const QString &mediaPath);
    static QString bestMatch(const QString &mediaPath);
};
