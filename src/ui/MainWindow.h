/**
 * @file    MainWindow.h
 * @brief   Flux 主窗口
 * @author  StartePoint
 * @date    2026-08-19
 * @version V1.0
 * @copyright Copyright (c) 2026 All Rights Reserved
 *
 * @details
 * 主要功能：打开文件、拖放、全屏、错误提示
 * 依赖模块：PlayerEngine.h
 * 修改记录：
 *  V1.0 2026-08-19 StartePoint: 初始版本
 */

#pragma once

#include <QMainWindow>

class PlayerEngine;
class ControlBar;
namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(PlayerEngine *engine, QWidget *parent = nullptr);
    ~MainWindow() override;

    void openLocalFile(const QString &path);

private slots:
    void onOpenAction();
    void onFilesDropped(const QStringList &paths);
    void onErrorOccurred(const QString &message);
    void toggleFullscreen();

private:
    Ui::MainWindow *ui;
    PlayerEngine *m_engine;
    ControlBar *m_controlBar;
};
