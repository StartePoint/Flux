# Flux

GStreamer + Qt Widgets 妗岄潰鎾斁鍣紙Core锛夈€?

鏈粨搴撳湪 Windows 涓婁娇鐢?**Qt 5.14.2锛圡inGW 64锛?* 涓?**GStreamer MinGW 64** 鏋勫缓锛圓PI 闄愬埗鍦?Qt 5.14.2锛夈€侺inux 鍚屾牱渚濊禆绯荤粺 Qt 涓?GStreamer銆?

## 渚濊禆

- Qt 5.14.2 Widgets锛圕ore / Gui / Test锛?
- GStreamer 1.x锛堝惈 playbin3銆佸熀纭€瑙ｇ爜鎻掍欢锛?
- CMake 鈮?3.16锛孋++17 缂栬瘧鍣?

### Windows

瀹夎 [GStreamer MinGW runtime + devel](https://gstreamer.freedesktop.org/download/)銆?
閰嶇疆鍚庣‘璁ょ幆澧冨彉閲?`GSTREAMER_1_0_ROOT_MINGW_X86_64`锛圡SVC 鍖呭垯鐢?`GSTREAMER_1_0_ROOT_MSVC_X86_64`锛夈€?
`PATH` 闇€鍖呭惈瀵瑰簲 `bin` 鐩綍銆?

Qt 绀轰緥璺緞锛歚C:\Qt\Qt5.14.2\5.14.2\mingw73_64`銆?

### Linux锛圖ebian/Ubuntu 绀轰緥锛?

```bash
sudo apt install cmake qtbase5-dev \
  libgstreamer1.0-dev libgstreamer-plugins-base1.0-dev \
  gstreamer1.0-plugins-base gstreamer1.0-plugins-good \
  gstreamer1.0-plugins-bad gstreamer1.0-libav
```

## 鏋勫缓

Windows锛圡inGW 64 涓庢湰鏈?Qt 5.14.2锛夛細

```bash
cmake -S . -B build -G "MinGW Makefiles" ^
  -DCMAKE_PREFIX_PATH=C:/Qt/Qt5.14.2/5.14.2/mingw73_64 ^
  -DCMAKE_C_COMPILER=C:/Qt/Qt5.14.2/Tools/mingw730_64/bin/gcc.exe ^
  -DCMAKE_CXX_COMPILER=C:/Qt/Qt5.14.2/Tools/mingw730_64/bin/g++.exe
cmake --build build -j16
ctest --test-dir build --output-on-failure
```

Linux锛?

```bash
cmake -S . -B build
cmake --build build -j16
ctest --test-dir build --output-on-failure
```

## Core 鎵嬪伐楠屾敹

1. 鎵撳紑鏈湴 mp4/mkv锛岀敾闈㈠湪绐楀彛鍐咃紙涓嶆槸鐙珛 Gst 绐楀彛锛夈€?
2. 鎾斁/鏆傚仠/鍋滄/鎷栧姩杩涘害/闊抽噺/闈欓煶銆?
3. F 鍏ㄥ睆锛孍sc 閫€鍑恒€?
4. 鎷栨斁鏂囦欢鍒扮獥鍙ｅ彲鎾斁銆?
5. `Flux path/to/file.mkv` 鍚姩鍗虫挱銆?
6. `Movie.mkv` 鏃佹斁 `Movie.srt`锛屽瓧骞曞嚭鐜帮紱鏃犲鎸傛椂鍐呭祵瀛楀箷锛堣嫢鏈夛級浠嶅彲鐢ㄣ€?
7. 鎷旀帀纭В锛堟垨鐢ㄦ棤 d3d11 鐜锛変粛鑳借蒋浠舵挱鏀撅紝涓嶅脊纭В澶辫触妗嗐€?
8. 鎵撳紑鍧忔枃浠讹細瀵硅瘽妗?鎻愮ず锛岃繘绋嬩笉宕╂簝銆?
