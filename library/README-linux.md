# Linux 动态库构建

需要目标 Linux 的 C++17 编译器、CMake >= 3.16 和 OpenCV 4.5.5 开发文件。
当前构建固定 OpenCV 4.5.5，与 Windows 库使用的版本一致。目标宿主也应使用同版本 OpenCV 和兼容的 C++ ABI。
不安装或替换服务器现有 OpenCV；自定义安装位置通过 OpenCV_DIR 指定。

在源代码根目录执行：

```sh
cmake -S . -B build-linux -DCMAKE_BUILD_TYPE=Release -DOpenCV_DIR=/path/to/opencv455/lib/cmake/opencv4
cmake --build build-linux --parallel 2
ctest --test-dir build-linux --output-on-failure
cmake --install build-linux --prefix "$PWD/dist-linux"
```

OpenCV 已能被 CMake 找到时可省略 OpenCV_DIR。
安装输出为 dist-linux/lib/libDehaze.so 和 dist-linux/include/szpt.h。
Linux 调用方包含 szpt.h 并链接 Dehaze、OpenCV core/imgproc，不需要 Windows 导入库或 SZPT_USE_DLL 宏。
运行时通过 rpath 或 LD_LIBRARY_PATH 指向库目录。
原 main.cpp 是本地视频预览入口，不参与动态库构建。算法全程处理原尺寸，参数不变。
