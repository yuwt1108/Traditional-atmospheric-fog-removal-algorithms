# Linux 动态库构建与调用

本目录已包含算法源码、跨平台头文件和 CMake 配置，可单独复制到 Linux。
Windows 的 DLL/LIB 不能直接在 Linux 加载，需要重新编译为 libDehaze.so。

需要 C++17 编译器、CMake >= 3.16 和 OpenCV 4.5.5 开发文件。
调用程序与动态库应使用同版本 OpenCV、兼容的编译器和 C++/STL ABI。

在本目录执行（OpenCV 已可被找到时省略 OpenCV_DIR）：

```sh
cmake -S . -B build-linux -DCMAKE_BUILD_TYPE=Release \
  -DOpenCV_DIR=/path/to/opencv455/lib/cmake/opencv4
cmake --build build-linux --parallel 2
ctest --test-dir build-linux --output-on-failure
cmake --install build-linux --prefix "$PWD/dist-linux"
```

安装输出为 dist-linux/lib/libDehaze.so 和 dist-linux/include/szpt.h。
Linux 调用方包含 szpt.h，不需要 SZPT_USE_DLL 宏。宿主 CMake 示例：

```cmake
find_package(OpenCV 4.5.5 EXACT REQUIRED COMPONENTS core imgproc)
target_include_directories(your_app PRIVATE /path/to/dist-linux/include ${OpenCV_INCLUDE_DIRS})
target_link_libraries(your_app PRIVATE /path/to/dist-linux/lib/libDehaze.so ${OpenCV_LIBS})
```

将 your_app 替换成宿主的目标名称，并按实际位置修改路径。
运行时通过 rpath 或 LD_LIBRARY_PATH 指向动态库目录；自定义安装的 OpenCV 也需加入其库目录：

```sh
export LD_LIBRARY_PATH="$PWD/dist-linux/lib${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}"
```

视频示例改为从命令行接收视频路径，使用 OpenCV 默认视频后端。
示例需要 videoio/highgui 和图形桌面，默认不构建：

```sh
cmake -S . -B build-linux -DDEHAZE_BUILD_EXAMPLE=ON
cmake --build build-linux --parallel 2
./build-linux/dehaze_example /path/to/video.mp4
```

自动测试使用合成图像，无需桌面或视频，覆盖去雾、CLAHE、ROI、输入不变、黑帧和空输入拒绝。
Linux 二进制需在目标 Linux 上构建及验证。
