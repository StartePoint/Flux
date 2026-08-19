/**
 * @file    ControlBar.cpp
 * @brief   播放控制条实现
 * @author  StartePoint
 * @date    2026-08-19
 * @version V1.0
 * @copyright Copyright (c) 2026 All Rights Reserved
 *
 * @details
 * 主要功能：把按钮与滑条接到 PlayerEngine
 * 依赖模块：ControlBar.h, ui_ControlBar.h
 * 修改记录：
 *  V1.0 2026-08-19 StartePoint: 初始版本
 */

#include "ControlBar.h"
#include "ui_ControlBar.h"

#include "player/PlayerEngine.h"

#include <QTime>

ControlBar::ControlBar(PlayerEngine *engine, QWidget *parent)
    : QWidget(parent)
{
    ui = new Ui::ControlBar();
    m_engine = engine;
    m_durationMs = 0;
    m_positionMs = 0;
    m_sliderPressed = false;
    ui->setupUi(this);

    connect(ui->playButton, &QPushButton::clicked, m_engine, &PlayerEngine::play);
    connect(ui->pauseButton, &QPushButton::clicked, m_engine, &PlayerEngine::pause);
    connect(ui->stopButton, &QPushButton::clicked, m_engine, &PlayerEngine::stop);
    connect(ui->fullscreenButton, &QPushButton::clicked, this, &ControlBar::fullscreenRequested);
    connect(ui->muteButton, &QPushButton::toggled, m_engine, &PlayerEngine::setMuted);
    connect(ui->volumeSlider, &QSlider::valueChanged, this, [this](int value) {
        m_engine->setVolume(static_cast<qreal>(value) / 100.0);
    });
    connect(ui->positionSlider, &QSlider::sliderPressed, this, [this]() {
        m_sliderPressed = true;
    });
    connect(ui->positionSlider, &QSlider::sliderReleased, this, [this]() {
        m_sliderPressed = false;
        if (m_durationMs > 0)
        {
            const qint64 pos = m_durationMs * ui->positionSlider->value() / 1000;
            m_engine->seek(pos);
        }
    });
    connect(m_engine, &PlayerEngine::stateChanged, this, &ControlBar::onStateChanged);
    connect(m_engine, &PlayerEngine::positionChanged, this, &ControlBar::onPositionChanged);
    connect(m_engine, &PlayerEngine::durationChanged, this, &ControlBar::onDurationChanged);
    onStateChanged(m_engine->state());
}

ControlBar::~ControlBar()
{
    delete ui;
}

void ControlBar::onStateChanged(PlayerState state)
{
    const bool hasMedia = (state != PlayerState::Idle && state != PlayerState::Error);
    ui->playButton->setEnabled(hasMedia);
    ui->pauseButton->setEnabled(state == PlayerState::Playing);
    ui->stopButton->setEnabled(hasMedia);
    ui->positionSlider->setEnabled(hasMedia);
}

void ControlBar::onPositionChanged(qint64 positionMs)
{
    m_positionMs = positionMs;
    if (!m_sliderPressed && m_durationMs > 0)
    {
        ui->positionSlider->setValue(static_cast<int>(positionMs * 1000 / m_durationMs));
    }
    updateTimeLabel();
}

void ControlBar::onDurationChanged(qint64 durationMs)
{
    m_durationMs = durationMs;
    updateTimeLabel();
}

void ControlBar::updateTimeLabel()
{
    const QTime pos = QTime(0, 0).addMSecs(static_cast<int>(m_positionMs));
    const QTime dur = QTime(0, 0).addMSecs(static_cast<int>(m_durationMs));
    ui->timeLabel->setText(pos.toString(QStringLiteral("mm:ss"))
                           + QStringLiteral(" / ")
                           + dur.toString(QStringLiteral("mm:ss")));
}
