# 大气去雾

C++17 / OpenCV 大气去雾算法库。公共头文件为 `Demo/szpt.h`，主要入口为 `dehazeFrame()` 和 `percentileStretch()`。

本仓库的 CMake 配置为算法库及其 CTest 测试锁定了 OpenCV 4.5.5（`core` 和 `imgproc`）。原 Visual Studio 演示工程使用 OpenCV 4.12.0，演示工程未包含在此仓库中。

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```

## 测试

在根目录运行 CTest 可验证去雾、CLAHE 和百分位拉伸。另有 `library/validation/consumer.cpp`，可读取 `samples/139.mp4` 的首帧并保存去雾结果。

| 类型 | 原始输入 | 处理结果 |
| --- | --- | --- |
| 图片 | [00044.JPG](samples/00044.JPG) | [00044_processed_2.png](samples/00044_processed_2.png) |
| 视频 | [139.mp4](samples/139.mp4) | [139_processed.mp4](samples/139_processed.mp4) |
