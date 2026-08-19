# Flux

GStreamer + Qt Widgets 桌面播放器（Core）。

本仓库在 Windows 上使用 **Qt 5.14.2（MinGW 64）** 与 **GStreamer MinGW 64** 构建（API 限制在 Qt 5.14.2）。Linux 同样依赖系统 Qt 与 GStreamer。

## 依赖

- Qt 5.14.2 Widgets（Core / Gui / Test）
- GStreamer 1.x（含 playbin3、基础解码插件）
- CMake ≥ 3.16，C++17 编译器

### Windows

安装 [GStreamer MinGW runtime + devel](https://gstreamer.freedesktop.org/download/)。
配置后确认环境变量 `GSTREAMER_1_0_ROOT_MINGW_X86_64`（MSVC 包则用 `GSTREAMER_1_0_ROOT_MSVC_X86_64`）。
`PATH` 需包含对应 `bin` 目录。

Qt 示例路径：`C:\Qt\Qt5.14.2\5.14.2\mingw73_64`。

### Linux（Debian/Ubuntu 示例）

```bash
sudo apt install cmake qtbase5-dev \
  libgstreamer1.0-dev libgstreamer-plugins-base1.0-dev \
  gstreamer1.0-plugins-base gstreamer1.0-plugins-good \
  gstreamer1.0-plugins-bad gstreamer1.0-libav
```

## 构建

Windows（MinGW 64 与本机 Qt 5.14.2）：

```bash
cmake -S . -B build -G "MinGW Makefiles" ^
  -DCMAKE_PREFIX_PATH=C:/Qt/Qt5.14.2/5.14.2/mingw73_64 ^
  -DCMAKE_C_COMPILER=C:/Qt/Qt5.14.2/Tools/mingw730_64/bin/gcc.exe ^
  -DCMAKE_CXX_COMPILER=C:/Qt/Qt5.14.2/Tools/mingw730_64/bin/g++.exe
cmake --build build -j16
ctest --test-dir build --output-on-failure
```

Linux：

```bash
cmake -S . -B build
cmake --build build -j16
ctest --test-dir build --output-on-failure
```

## Core 手工验收

1. 打开本地 mp4/mkv，画面在窗口内（不是独立 Gst 窗口）。
2. 播放/暂停/停止/拖动进度/音量/静音。
3. F 全屏，Esc 退出。
4. 拖放文件到窗口可播放。
5. `Flux path/to/file.mkv` 启动即播。
6. `Movie.mkv` 旁放 `Movie.srt`，字幕出现；无外挂时内嵌字幕（若有）仍可用。
7. 拔掉硬解（或用无 d3d11 环境）仍能软件播放，不弹硬解失败框。
8. 打开坏文件：对话框/提示，进程不崩溃。
