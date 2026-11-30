#include "szpt.h"
#include <iostream>
#include <filesystem>
#include <fstream>
#include <vector>
#include <opencv2/opencv.hpp>

namespace fs = std::filesystem;

int main()
{
    try {
        // ========== 这里改你的输入视频、输出视频路径 ==========
        fs::path vidPath = fs::u8path(u8R"(input.mp4)");
        fs::path outVidPath = fs::u8path(u8R"(output.mp4)");

        cv::VideoCapture cap(vidPath.string());
        if (!cap.isOpened())
        {
            std::cerr << "Cannot open input video: " << vidPath << '\n';
            return -1;
        }

        // 获取原视频参数
        double fps = cap.get(cv::CAP_PROP_FPS);
        int width = static_cast<int>(cap.get(cv::CAP_PROP_FRAME_WIDTH));
        int height = static_cast<int>(cap.get(cv::CAP_PROP_FRAME_HEIGHT));
        int totalFrames = static_cast<int>(cap.get(cv::CAP_PROP_FRAME_COUNT));

        // 缩放后尺寸（你原来的0.5倍）
        cv::Size outSize(cvRound(width * 1), cvRound(height * 1));

        // 编码器：mp4用mp4v，稳妥
        cv::VideoWriter writer(
            outVidPath.string(),
            cv::VideoWriter::fourcc('m', 'p', '4', 'v'),
            fps,
            outSize,
            true    // true=彩色图
        );
        if (!writer.isOpened())
        {
            std::cerr << "Cannot open VideoWriter for output\n";
            return -1;
        }

        cv::Mat frame;
        int idx = 0;
        while (cap.read(frame))
        {
            idx++;
            if (frame.empty()) break;

            // 和原图逻辑一致：缩放
            cv::resize(frame, frame, outSize, 0, 0, cv::INTER_AREA);

            cv::Mat result = dehazeFrame(frame);
            cv::Mat enhanced;
            // 调用你修复后的percentileStretch，参数按你习惯：1,99，保护高光暗部
            percentileStretch(result, enhanced, 1.0, 99.0, true, true);

            writer.write(result);

            // 可选：实时看画面，不需要就注释掉
            cv::imshow("Dehazed", result);
            cv::imshow("percentileStretch", enhanced);
            if (cv::waitKey(1) == 27) // ESC退出
                break;

            std::cout << "Processing frame: " << idx << "/" << totalFrames << "\r";
        }
        std::cout << "\nDone\n";

        cap.release();
        writer.release();
        cv::destroyAllWindows();
        return 0;
    }
    catch (const std::exception& e) {
        cv::destroyAllWindows();
        std::cerr << "\nException: " << e.what() << '\n';
        return 1;
    }
}
