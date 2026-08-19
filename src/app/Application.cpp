/**
 * @file    Application.cpp
 * @brief   Flux 组合根实现
 * @author  StartePoint
 * @date    2026-08-19
 * @version V1.0
 * @copyright Copyright (c) 2026 All Rights Reserved
 *
 * @details
 * 主要功能：gst_init、创建 GstPlaybinBackend 与 MainWindow、处理 argv
 * 依赖模块：Application.h, GstPlaybinBackend.h, MainWindow.h
 * 修改记录：
 *  V1.0 2026-08-19 StartePoint: 初始版本
 */

#include "Application.h"

#include "player/gst/GstPlaybinBackend.h"
#include "ui/MainWindow.h"

#include <QApplication>

#include <gst/gst.h>

int Application::run(int argc, char **argv)
{
    QApplication app(argc, argv);
    app.setApplicationName(QStringLiteral("Flux"));
    gst_init(nullptr, nullptr);
    GstPlaybinBackend *engine = new GstPlaybinBackend(&app);
    MainWindow window(engine);
    if (app.arguments().size() > 1)
    {
        window.openLocalFile(app.arguments().at(1));
    }
    window.show();
    return app.exec();
}
