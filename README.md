# 大气去雾

C++17 / OpenCV 大气去雾算法库。公共头文件为 `Demo/szpt.h`，主要入口为 `dehazeFrame()` 和 `percentileStretch()`。

使用 CMake 构建，需要 OpenCV 4.5.5 开发库。

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```
