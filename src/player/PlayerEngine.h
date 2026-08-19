/**
 * @file    PlayerEngine.h
 * @brief   播放器抽象接口（UI 唯一依赖）
 * @author  StartePoint
 * @date    2026-08-19
 * @version V1.0
 * @copyright Copyright (c) 2026 All Rights Reserved
 *
 * @details
 * 主要功能：声明打开/播控/音量/窗口句柄与状态信号
 * 依赖模块：PlayerTypes.h
 * 修改记录：
 *  V1.0 2026-08-19 StartePoint: 初始版本
 */

#pragma once

#include "PlayerTypes.h"

#include <QObject>
#include <QString>
#include <QStringList>
#include <QUrl>

class PlayerEngine : public QObject
{
    Q_OBJECT

public:
    explicit PlayerEngine(QObject *parent = nullptr);

    virtual void open(const QUrl &uri, const QStringList &subtitlePaths) = 0;
    virtual void close() = 0;
    virtual void play() = 0;
    virtual void pause() = 0;
    virtual void stop() = 0;
    virtual void seek(qint64 positionMs) = 0;
    virtual void setVolume(qreal volume) = 0;
    virtual void setMuted(bool muted) = 0;
    virtual void setVideoWindow(quintptr windowId) = 0;

    virtual PlayerState state() const = 0;
    virtual qint64 positionMs() const = 0;
    virtual qint64 durationMs() const = 0;
    virtual bool hasVideo() const = 0;

signals:
    void stateChanged(PlayerState state);
    void positionChanged(qint64 positionMs);
    void durationChanged(qint64 durationMs);
    void errorOccurred(const QString &message);
    void endOfStream();
};
