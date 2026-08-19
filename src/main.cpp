/**
 * @file    main.cpp
 * @brief   Flux 程序入口
 * @author  StartePoint
 * @date    2026-08-19
 * @version V1.0
 * @copyright Copyright (c) 2026 All Rights Reserved
 *
 * @details
 * 主要功能：启动 Application 组合根
 * 依赖模块：Application.h
 * 修改记录：
 *  V1.0 2026-08-19 StartePoint: 初始版本
 */

#include "app/Application.h"

int main(int argc, char *argv[])
{
    Application application;
    return application.run(argc, argv);
}
