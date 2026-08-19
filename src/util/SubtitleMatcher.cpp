/**
 * @file    SubtitleMatcher.cpp
 * @brief   同目录外挂字幕发现实现
 * @author  StartePoint
 * @date    2026-08-19
 * @version V1.0
 * @copyright Copyright (c) 2026 All Rights Reserved
 *
 * @details
 * 主要功能：扫描目录、打分、排序
 * 依赖模块：SubtitleMatcher.h
 * 修改记录：
 *  V1.0 2026-08-19 StartePoint: 初始版本
 */

#include "SubtitleMatcher.h"

#include <QDir>
#include <QFileInfo>

static bool isSubtitleExt(const QString &ext)
{
    const QString e = ext.toLower();
    return e == QLatin1String("srt") || e == QLatin1String("ass");
}

static bool isCandidate(const QString &stem, const QFileInfo &sub)
{
    if (!isSubtitleExt(sub.suffix()))
    {
        return false;
    }
    const QString subStem = sub.completeBaseName();
    if (subStem.compare(stem, Qt::CaseInsensitive) == 0)
    {
        return true;
    }
    const QString prefix = stem + QLatin1Char('.');
    return subStem.startsWith(prefix, Qt::CaseInsensitive);
}

static int score(const QString &stem, const QFileInfo &sub)
{
    const QString subStem = sub.completeBaseName();
    const QString ext = sub.suffix().toLower();
    int value = 10;
    if (subStem.compare(stem, Qt::CaseInsensitive) == 0)
    {
        value = 100;
    }
    else
    {
        const QString rest = subStem.mid(stem.size() + 1).toLower();
        const QStringList tags = rest.split(QLatin1Char('.'), Qt::SkipEmptyParts);
        if (tags.contains(QLatin1String("zh-hans"))
            || tags.contains(QLatin1String("zh-cn"))
            || tags.contains(QLatin1String("chs"))
            || tags.contains(QLatin1String("sc")))
        {
            value = 90;
        }
        else if (tags.contains(QLatin1String("zh")))
        {
            value = 80;
        }
    }
    if (ext == QLatin1String("srt"))
    {
        value += 1;
    }
    return value;
}

QStringList SubtitleMatcher::findMatches(const QString &mediaPath)
{
    QStringList result;
    const QFileInfo media(mediaPath);
    if (!media.exists())
    {
        return result;
    }
    const QString stem = media.completeBaseName();
    const QDir dir = media.dir();
    const QFileInfoList files = dir.entryInfoList(QDir::Files | QDir::Readable);
    for (const QFileInfo &info : files)
    {
        if (isCandidate(stem, info))
        {
            result.append(info.absoluteFilePath());
        }
    }
    result.sort();
    return result;
}

QString SubtitleMatcher::bestMatch(const QString &mediaPath)
{
    const QStringList matches = findMatches(mediaPath);
    QString best;
    int bestScore = -1;
    const QFileInfo media(mediaPath);
    const QString stem = media.completeBaseName();
    for (const QString &path : matches)
    {
        const int s = score(stem, QFileInfo(path));
        if (s > bestScore)
        {
            bestScore = s;
            best = path;
        }
        else if (s == bestScore && path < best)
        {
            best = path;
        }
    }
    return best;
}
