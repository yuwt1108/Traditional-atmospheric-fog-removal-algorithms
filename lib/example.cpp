#include "szpt.h"
#include <iostream>

int main(int argc, char* argv[])
{
    if (argc != 2) { std::cerr << "Usage: dehaze_example <video-path>\n"; return 1; }
    try {
        cv::VideoCapture video(argv[1]);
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
