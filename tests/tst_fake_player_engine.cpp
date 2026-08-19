/**
 * @file    tst_fake_player_engine.cpp
 * @brief   FakePlayerEngine 行为测试
 * @author  StartePoint
 * @date    2026-08-19
 * @version V1.0
 * @copyright Copyright (c) 2026 All Rights Reserved
 *
 * @details
 * 主要功能：校验 open/play/pause 与信号
 * 依赖模块：FakePlayerEngine.h
 * 修改记录：
 *  V1.0 2026-08-19 StartePoint: 初始版本
 */

#include "player/FakePlayerEngine.h"

#include <QSignalSpy>
#include <QtTest>

class TstFakePlayerEngine : public QObject
{
    Q_OBJECT

private slots:
    void openPlayPause();
    void openEmptyUriErrors();
};

void TstFakePlayerEngine::openPlayPause()
{
    FakePlayerEngine engine;
    QSignalSpy spy(&engine, &PlayerEngine::stateChanged);
    engine.open(QUrl::fromLocalFile(QStringLiteral("/tmp/a.mp4")), QStringList());
    QCOMPARE(engine.state(), PlayerState::Ready);
    engine.play();
    QCOMPARE(engine.state(), PlayerState::Playing);
    engine.pause();
    QCOMPARE(engine.state(), PlayerState::Paused);
    QVERIFY(spy.count() >= 3);
}

void TstFakePlayerEngine::openEmptyUriErrors()
{
    FakePlayerEngine engine;
    QSignalSpy err(&engine, &PlayerEngine::errorOccurred);
    engine.open(QUrl(), QStringList());
    QCOMPARE(engine.state(), PlayerState::Error);
    QCOMPARE(err.count(), 1);
}

QTEST_APPLESS_MAIN(TstFakePlayerEngine)
#include "tst_fake_player_engine.moc"
