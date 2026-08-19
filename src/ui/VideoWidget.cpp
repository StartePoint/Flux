/**
 * @file    VideoWidget.cpp
 * @brief   承载 GStreamer 画面的原生窗口实现
 * @author  StartePoint
 * @date    2026-08-19
 * @version V1.0
 * @copyright Copyright (c) 2026 All Rights Reserved
 *
 * @details
 * 主要功能：NativeWindow、拖放、黑色背景
 * 依赖模块：VideoWidget.h
 * 修改记录：
 *  V1.0 2026-08-19 StartePoint: 初始版本
 */

#include "VideoWidget.h"

#include <QDragEnterEvent>
#include <QDropEvent>
#include <QMimeData>
#include <QShowEvent>
#include <QUrl>

VideoWidget::VideoWidget(QWidget *parent)
    : QWidget(parent)
{
    setAttribute(Qt::WA_NativeWindow, true);
    setAcceptDrops(true);
    setAutoFillBackground(true);
    QPalette pal = palette();
    pal.setColor(QPalette::Window, Qt::black);
    setPalette(pal);
}

void VideoWidget::showEvent(QShowEvent *event)
{
    QWidget::showEvent(event);
    emit nativeWindowReady(static_cast<quintptr>(winId()));
}

void VideoWidget::dragEnterEvent(QDragEnterEvent *event)
{
    if (event->mimeData()->hasUrls())
    {
        event->acceptProposedAction();
    }
}

void VideoWidget::dropEvent(QDropEvent *event)
{
    QStringList paths;
    const QList<QUrl> urls = event->mimeData()->urls();
    for (const QUrl &url : urls)
    {
        if (url.isLocalFile())
        {
            paths.append(url.toLocalFile());
        }
    }
    if (!paths.isEmpty())
    {
        emit filesDropped(paths);
    }
}
