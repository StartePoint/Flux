/**
 * @file    tst_main_window.cpp
 * @brief   MainWindow 打开文件接线测试
 * @author  StartePoint
 * @date    2026-08-19
 * @version V1.0
 * @copyright Copyright (c) 2026 All Rights Reserved
 *
 * @details
 * 主要功能：注入 FakePlayerEngine，openLocalFile 后状态为 Ready
 * 依赖模块：MainWindow.h, FakePlayerEngine.h
 * 修改记录：
 *  V1.0 2026-08-19 StartePoint: 初始版本
 */

#include "player/FakePlayerEngine.h"
#include "ui/MainWindow.h"

#include <QFile>
#include <QTemporaryDir>
#include <QtTest>

class TstMainWindow : public QObject
{
    Q_OBJECT

private slots:
    void openLocalFileSetsReady();
};

void TstMainWindow::openLocalFileSetsReady()
{
    FakePlayerEngine engine;
    MainWindow window(&engine);
    QTemporaryDir dir;
    const QString media = dir.filePath(QStringLiteral("clip.mp4"));
    QFile f(media);
    QVERIFY(f.open(QIODevice::WriteOnly));
    f.close();
    window.openLocalFile(media);
    QCOMPARE(engine.state(), PlayerState::Ready);
}

QTEST_MAIN(TstMainWindow)
#include "tst_main_window.moc"
