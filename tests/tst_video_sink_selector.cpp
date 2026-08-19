/**
 * @file    tst_video_sink_selector.cpp
 * @brief   VideoSinkSelector 单元测试
 * @author  StartePoint
 * @date    2026-08-19
 * @version V1.0
 * @copyright Copyright (c) 2026 All Rights Reserved
 *
 * @details
 * 主要功能：校验 Win/Linux 硬解优先与软件回退候选顺序
 * 依赖模块：VideoSinkSelector.h
 * 修改记录：
 *  V1.0 2026-08-19 StartePoint: 初始版本
 */

#include "player/VideoSinkSelector.h"

#include <QtTest>

class TstVideoSinkSelector : public QObject
{
    Q_OBJECT

private slots:
    void windowsHwListsD3d11First();
    void windowsSoftwareSkipsD3d11();
    void linuxHwListsGlFirst();
    void alwaysEndsWithAutovideosink();
};

void TstVideoSinkSelector::windowsHwListsD3d11First()
{
    const QStringList names = VideoSinkSelector::factoryNames(true, VideoSinkSelector::Os::Windows);
    QCOMPARE(names.first(), QStringLiteral("d3d11videosink"));
    QVERIFY(names.contains(QStringLiteral("autovideosink")));
}

void TstVideoSinkSelector::windowsSoftwareSkipsD3d11()
{
    const QStringList names = VideoSinkSelector::factoryNames(false, VideoSinkSelector::Os::Windows);
    QVERIFY(!names.contains(QStringLiteral("d3d11videosink")));
    QCOMPARE(names.first(), QStringLiteral("autovideosink"));
}

void TstVideoSinkSelector::linuxHwListsGlFirst()
{
    const QStringList names = VideoSinkSelector::factoryNames(true, VideoSinkSelector::Os::Linux);
    QCOMPARE(names.first(), QStringLiteral("glimagesink"));
    QVERIFY(names.contains(QStringLiteral("autovideosink")));
}

void TstVideoSinkSelector::alwaysEndsWithAutovideosink()
{
    QCOMPARE(VideoSinkSelector::factoryNames(true, VideoSinkSelector::Os::Linux).last(),
             QStringLiteral("autovideosink"));
    QCOMPARE(VideoSinkSelector::factoryNames(true, VideoSinkSelector::Os::Windows).last(),
             QStringLiteral("autovideosink"));
}

QTEST_APPLESS_MAIN(TstVideoSinkSelector)
#include "tst_video_sink_selector.moc"
