/**
 * @file    MainWindow.cpp
 * @brief   Flux 主窗口实现
 * @author  StartePoint
 * @date    2026-08-19
 * @version V1.0
 * @copyright Copyright (c) 2026 All Rights Reserved
 *
 * @details
 * 主要功能：菜单打开、字幕匹配、快捷键全屏、拖放
 * 依赖模块：MainWindow.h, ControlBar.h, SubtitleMatcher.h
 * 修改记录：
 *  V1.0 2026-08-19 StartePoint: 初始版本
 */

#include "MainWindow.h"
#include "ui_MainWindow.h"

#include "ControlBar.h"
#include "VideoWidget.h"
#include "player/PlayerEngine.h"
#include "util/SubtitleMatcher.h"

#include <QAction>
#include <QFileDialog>
#include <QKeySequence>
#include <QMenu>
#include <QMenuBar>
#include <QMessageBox>
#include <QShortcut>
#include <QUrl>
#include <QVBoxLayout>

MainWindow::MainWindow(PlayerEngine *engine, QWidget *parent)
    : QMainWindow(parent)
{
    ui = new Ui::MainWindow();
    m_engine = engine;
    m_controlBar = nullptr;
    ui->setupUi(this);

    QVBoxLayout *controlLayout = new QVBoxLayout(ui->controlHost);
    controlLayout->setContentsMargins(8, 4, 8, 4);
    m_controlBar = new ControlBar(m_engine, ui->controlHost);
    controlLayout->addWidget(m_controlBar);

    QMenu *fileMenu = menuBar()->addMenu(tr("文件"));
    QAction *openAction = fileMenu->addAction(tr("打开..."));
    openAction->setShortcut(QKeySequence::Open);
    connect(openAction, &QAction::triggered, this, &MainWindow::onOpenAction);

    connect(ui->videoWidget, &VideoWidget::nativeWindowReady, this, [this](quintptr windowId) {
        m_engine->setVideoWindow(windowId);
    });
    connect(ui->videoWidget, &VideoWidget::filesDropped, this, &MainWindow::onFilesDropped);
    connect(m_engine, &PlayerEngine::errorOccurred, this, &MainWindow::onErrorOccurred);
    connect(m_controlBar, &ControlBar::fullscreenRequested, this, &MainWindow::toggleFullscreen);

    QShortcut *fullShortcut = new QShortcut(QKeySequence(QStringLiteral("F")), this);
    connect(fullShortcut, &QShortcut::activated, this, &MainWindow::toggleFullscreen);
    QShortcut *escShortcut = new QShortcut(QKeySequence(Qt::Key_Escape), this);
    connect(escShortcut, &QShortcut::activated, this, [this]() {
        if (isFullScreen())
        {
            showNormal();
        }
    });
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::openLocalFile(const QString &path)
{
    QStringList subs;
    const QString best = SubtitleMatcher::bestMatch(path);
    if (!best.isEmpty())
    {
        subs.append(best);
    }
    m_engine->open(QUrl::fromLocalFile(path), subs);
}

void MainWindow::onOpenAction()
{
    const QString path = QFileDialog::getOpenFileName(this, tr("打开媒体"));
    if (!path.isEmpty())
    {
        openLocalFile(path);
    }
}

void MainWindow::onFilesDropped(const QStringList &paths)
{
    if (!paths.isEmpty())
    {
        openLocalFile(paths.first());
    }
}

void MainWindow::onErrorOccurred(const QString &message)
{
    QMessageBox::warning(this, tr("Flux"), message);
}

void MainWindow::toggleFullscreen()
{
    if (isFullScreen())
    {
        showNormal();
    }
    else
    {
        showFullScreen();
    }
}
