/**
 * @file    Application.h
 * @brief   Flux 组合根
 * @author  StartePoint
 * @date    2026-08-19
 * @version V1.0
 * @copyright Copyright (c) 2026 All Rights Reserved
 *
 * @details
 * 主要功能：初始化 Qt 与 GStreamer，注入后端并显示主窗口
 * 依赖模块：无
 * 修改记录：
 *  V1.0 2026-08-19 StartePoint: 初始版本
 */

#pragma once

class Application
{
public:
    int run(int argc, char **argv);
};
