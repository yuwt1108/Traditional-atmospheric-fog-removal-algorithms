# 大气去雾

C++17 / OpenCV 大气去雾算法库。公共头文件为 `Demo/szpt.h`，主要入口为 `dehazeFrame()` 和 `percentileStretch()`。

本仓库的 CMake 配置为算法库及演示程序锁定了 OpenCV 4.5.5。原 Visual Studio 演示工程使用 OpenCV 4.12.0，Visual Studio 工程文件未包含在此仓库中。

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```

## 图片和视频测试

启用 CMake 选项 `DEHAZE_BUILD_DEMOS` 可构建 `demo_photo` 和 `demo_video`。

```sh
cmake -S . -B build -DDEHAZE_BUILD_DEMOS=ON
cmake --build build --config Release
```

在仓库根目录运行生成的程序。图片示例读取 `samples/00044.JPG`，输出 `photo_output.png`。视频示例读取 `samples/139.mp4`，输出 `video_output.mp4`。

| 类型 | 原始输入 | 处理结果 |
| --- | --- | --- |
| 图片 | [00044.JPG](samples/00044.JPG) | [00044_processed_2.png](samples/00044_processed_2.png) |
| 视频 | [139.mp4](samples/139.mp4) | [139_processed.mp4](samples/139_processed.mp4) |
