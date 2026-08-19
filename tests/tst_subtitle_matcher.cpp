/**
 * @file    tst_subtitle_matcher.cpp
 * @brief   SubtitleMatcher 单元测试
 * @author  StartePoint
 * @date    2026-08-19
 * @version V1.0
 * @copyright Copyright (c) 2026 All Rights Reserved
 *
 * @details
 * 主要功能：校验同目录字幕发现与优先级
 * 依赖模块：SubtitleMatcher.h
 * 修改记录：
 *  V1.0 2026-08-19 StartePoint: 初始版本
 */

#include "util/SubtitleMatcher.h"

#include <QDir>
#include <QFile>
#include <QTemporaryDir>
#include <QtTest>

class TstSubtitleMatcher : public QObject
{
    Q_OBJECT

private slots:
    void emptyWhenNoSidecar();
    void exactSrtPreferredOverAss();
    void languageZhBeatsEnglish();
    void ignoresUnrelatedNames();
};

static void touch(const QString &path)
{
    QFile f(path);
    QVERIFY(f.open(QIODevice::WriteOnly));
    f.close();
}

void TstSubtitleMatcher::emptyWhenNoSidecar()
{
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString media = dir.filePath(QStringLiteral("Movie.mkv"));
    touch(media);
    QCOMPARE(SubtitleMatcher::findMatches(media), QStringList());
    QCOMPARE(SubtitleMatcher::bestMatch(media), QString());
}

void TstSubtitleMatcher::exactSrtPreferredOverAss()
{
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString media = dir.filePath(QStringLiteral("Movie.mkv"));
    touch(media);
    touch(dir.filePath(QStringLiteral("Movie.ass")));
    touch(dir.filePath(QStringLiteral("Movie.srt")));
    QCOMPARE(SubtitleMatcher::bestMatch(media), dir.filePath(QStringLiteral("Movie.srt")));
}

void TstSubtitleMatcher::languageZhBeatsEnglish()
{
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString media = dir.filePath(QStringLiteral("Movie.mkv"));
    touch(media);
    touch(dir.filePath(QStringLiteral("Movie.en.srt")));
    touch(dir.filePath(QStringLiteral("Movie.zh.srt")));
    QCOMPARE(SubtitleMatcher::bestMatch(media), dir.filePath(QStringLiteral("Movie.zh.srt")));
}

void TstSubtitleMatcher::ignoresUnrelatedNames()
{
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString media = dir.filePath(QStringLiteral("Movie.mkv"));
    touch(media);
    touch(dir.filePath(QStringLiteral("Movie2.srt")));
    touch(dir.filePath(QStringLiteral("other.srt")));
    QCOMPARE(SubtitleMatcher::findMatches(media), QStringList());
}

QTEST_APPLESS_MAIN(TstSubtitleMatcher)
#include "tst_subtitle_matcher.moc"
