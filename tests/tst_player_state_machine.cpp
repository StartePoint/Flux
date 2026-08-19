/**
 * @file    tst_player_state_machine.cpp
 * @brief   PlayerStateMachine 单元测试
 * @author  StartePoint
 * @date    2026-08-19
 * @version V1.0
 * @copyright Copyright (c) 2026 All Rights Reserved
 *
 * @details
 * 主要功能：校验合法迁移与非法空操作
 * 依赖模块：PlayerStateMachine.h
 * 修改记录：
 *  V1.0 2026-08-19 StartePoint: 初始版本
 */

#include "player/PlayerStateMachine.h"

#include <QtTest>

class TstPlayerStateMachine : public QObject
{
    Q_OBJECT

private slots:
    void startsIdle();
    void openSuccessGoesReady();
    void openFailGoesError();
    void playPauseFromReadyAndPlaying();
    void eosGoesEnd();
    void fatalGoesErrorFromAnywhere();
    void stopGoesIdle();
    void reopenFromEndAndError();
    void illegalPlayFromIdleIsNoop();
    void endThenPlayResumes();
};

void TstPlayerStateMachine::startsIdle()
{
    PlayerStateMachine sm;
    QCOMPARE(sm.state(), PlayerState::Idle);
}

void TstPlayerStateMachine::openSuccessGoesReady()
{
    PlayerStateMachine sm;
    const PlayerTransition t = sm.apply(PlayerEvent::OpenSucceeded);
    QVERIFY(t.changed);
    QCOMPARE(t.state, PlayerState::Ready);
    QCOMPARE(sm.state(), PlayerState::Ready);
}

void TstPlayerStateMachine::openFailGoesError()
{
    PlayerStateMachine sm;
    const PlayerTransition t = sm.apply(PlayerEvent::OpenFailed);
    QVERIFY(t.changed);
    QCOMPARE(sm.state(), PlayerState::Error);
}

void TstPlayerStateMachine::playPauseFromReadyAndPlaying()
{
    PlayerStateMachine sm;
    sm.apply(PlayerEvent::OpenSucceeded);
    sm.apply(PlayerEvent::PlayRequested);
    QCOMPARE(sm.state(), PlayerState::Playing);
    sm.apply(PlayerEvent::PauseRequested);
    QCOMPARE(sm.state(), PlayerState::Paused);
    sm.apply(PlayerEvent::PlayRequested);
    QCOMPARE(sm.state(), PlayerState::Playing);
}

void TstPlayerStateMachine::eosGoesEnd()
{
    PlayerStateMachine sm;
    sm.apply(PlayerEvent::OpenSucceeded);
    sm.apply(PlayerEvent::PlayRequested);
    sm.apply(PlayerEvent::EndOfStream);
    QCOMPARE(sm.state(), PlayerState::End);
}

void TstPlayerStateMachine::fatalGoesErrorFromAnywhere()
{
    PlayerStateMachine sm;
    sm.apply(PlayerEvent::OpenSucceeded);
    sm.apply(PlayerEvent::PlayRequested);
    sm.apply(PlayerEvent::FatalError);
    QCOMPARE(sm.state(), PlayerState::Error);
}

void TstPlayerStateMachine::stopGoesIdle()
{
    PlayerStateMachine sm;
    sm.apply(PlayerEvent::OpenSucceeded);
    sm.apply(PlayerEvent::PlayRequested);
    sm.apply(PlayerEvent::StopRequested);
    QCOMPARE(sm.state(), PlayerState::Idle);
}

void TstPlayerStateMachine::reopenFromEndAndError()
{
    PlayerStateMachine sm;
    sm.apply(PlayerEvent::OpenSucceeded);
    sm.apply(PlayerEvent::PlayRequested);
    sm.apply(PlayerEvent::EndOfStream);
    sm.apply(PlayerEvent::OpenSucceeded);
    QCOMPARE(sm.state(), PlayerState::Ready);

    sm.apply(PlayerEvent::FatalError);
    sm.apply(PlayerEvent::OpenSucceeded);
    QCOMPARE(sm.state(), PlayerState::Ready);
}

void TstPlayerStateMachine::illegalPlayFromIdleIsNoop()
{
    PlayerStateMachine sm;
    const PlayerTransition t = sm.apply(PlayerEvent::PlayRequested);
    QVERIFY(!t.changed);
    QCOMPARE(sm.state(), PlayerState::Idle);
}

void TstPlayerStateMachine::endThenPlayResumes()
{
    PlayerStateMachine sm;
    sm.apply(PlayerEvent::OpenSucceeded);
    sm.apply(PlayerEvent::PlayRequested);
    sm.apply(PlayerEvent::EndOfStream);
    sm.apply(PlayerEvent::PlayRequested);
    QCOMPARE(sm.state(), PlayerState::Playing);
}

QTEST_APPLESS_MAIN(TstPlayerStateMachine)
#include "tst_player_state_machine.moc"
