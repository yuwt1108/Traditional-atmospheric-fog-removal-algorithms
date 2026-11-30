#include "szpt.h"
#include <iostream>

int main()
{
    try {
        cv::VideoCapture video(u8R"(input.mp4)", cv::CAP_FFMPEG);
        if (!video.isOpened()) {
            std::cerr << "Cannot open video.\n";
            return 1;
        }
        cv::Mat frame;
        while (video.read(frame)) {
            cv::Mat output = dehazeFrame(frame);
            cv::Mat preview;
            cv::resize(output, preview, cv::Size(), 0.5, 0.5, cv::INTER_AREA);
            cv::imshow("Dehazed", preview);
            if (cv::waitKey(1) == 27) break;
        }
        cv::destroyAllWindows();
        return 0;
    } catch (const cv::Exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
