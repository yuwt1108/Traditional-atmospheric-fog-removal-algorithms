Linux 动态库构建与调用见 [README-linux.md](README-linux.md)。本目录现包含可独立构建的源码与 CMake 配置。视频示例现从命令行接收视频路径。

# 去雾算法库（x64 Release）

编译环境与 宿主项目 的 Release|x64 一致：VS2019 / MSVC v142、C++17、Windows SDK 10.0.19041.0、/MD、OpenCV 4.5.5。
算法直接按输入原分辨率处理；dehazeFrame 和 SmoothCLAHE 均可调用。

## 文件

- Dehaze.dll：动态库。
- Dehaze.lib：Dehaze.dll 的导入库，不是独立静态库。
- DehazeStatic.lib：独立静态算法库，仍需链接 OpenCV。
- szpt.h：公共头文件。
- opencv_world455.dll：运行时 OpenCV 依赖。
- opencv_videoio_ffmpeg455_64.dll：示例程序读取视频时使用的解码插件。
- example.cpp：调用示例。

## DLL 接入

1. 使用 Release / x64 / C++17，运行库选择 /MD。
2. 附加包含目录添加此文件夹和 <OPENCV455_ROOT>\include。
3. 预处理器定义添加 SZPT_USE_DLL（不要定义 SZPT_EXPORTS）。
4. 链接 Dehaze.lib、opencv_world455.lib，库目录添加此文件夹及 <OPENCV455_ROOT>\x64\vc15\lib。
5. Dehaze.dll、opencv_world455.dll 放在调用程序 exe 同目录或 PATH 内。
6. 如需读取视频，将 opencv_videoio_ffmpeg455_64.dll 也放在 exe 同目录或 PATH 内。

## 静态库接入

同上使用 Release / x64 / C++17 /MD，但不定义 SZPT_USE_DLL 或 SZPT_EXPORTS。
链接 DehazeStatic.lib 和 opencv_world455.lib；不链接 Dehaze.lib，不需要 Dehaze.dll，仍需要 opencv_world455.dll。

## 调用

```cpp
#include "szpt.h"
cv::Mat output = dehazeFrame(frame); // sv=11, p=0.35, zq=4.0

SmoothCLAHE clahe(4.0, cv::Size(16, 16), true, true);
clahe.apply(gray, enhanced); // 输入单通道 CV_8UC1；彩色图需拆通道处理
```

dehazeFrame 输入非空 CV_8UC3 BGR，输出保持尺寸和类型，不修改输入。
异常以 cv::Exception 抛出，调用方可捕获。
接口使用 cv::Mat 和 STL，调用工程应使用兼容的 MSVC、相同 /MD Release、OpenCV 4.5.5 及默认 STL ABI；不要传入 OpenCV 4.12 对象或混用 Debug 库。
同一 SmoothCLAHE 对象不要被多个线程同时调用。

## 已验证

分别通过 DLL 和静态库构建独立调用程序，使用 1.mp4 的首帧验证 dehazeFrame、SmoothCLAHE、输出尺寸类型、输入不变、黑帧和空输入拒绝。
DLL 与静态库输出 PNG 的 SHA256 完全一致。
未在 宿主项目 宿主程序中集成运行，未测 Debug/Win32。

重新生成：当前源工程目录的 library\build.cmd。
验证：library\test.cmd。
