#include "szpt.h"
#include <iostream>
int main(int argc, char** argv) {
    try {
        CV_Assert(argc == 2);
        cv::VideoCapture video(u8R"(input.mp4)", cv::CAP_FFMPEG);
        cv::Mat frame;
        CV_Assert(video.isOpened() && video.read(frame));
        const cv::Mat before = frame.clone();
        cv::Mat result = dehazeFrame(frame);
        CV_Assert(result.size() == frame.size() && result.type() == frame.type());
        CV_Assert(cv::norm(frame, before, cv::NORM_INF) == 0);
        CV_Assert(cv::imwrite(argv[1], result));
        cv::Mat sharedStretch, perChannelStretch;
        percentileStretch(frame, sharedStretch);
        percentileStretchPerChannel(frame, perChannelStretch);
        CV_Assert(sharedStretch.size() == frame.size() && sharedStretch.type() == frame.type());
        CV_Assert(perChannelStretch.size() == frame.size() && perChannelStretch.type() == frame.type());
        CV_Assert(cv::norm(frame, before, cv::NORM_INF) == 0);
        SmoothCLAHE clahe;
        cv::Mat gray, separate;
        cv::cvtColor(frame, gray, cv::COLOR_BGR2GRAY);
        clahe.apply(gray, separate);
        clahe.apply(gray, gray);
        CV_Assert(cv::norm(gray, separate, cv::NORM_INF) == 0);
        cv::Mat black = cv::Mat::zeros(17, 23, CV_8UC3);
        CV_Assert(cv::norm(dehazeFrame(black), cv::NORM_INF) == 0);
        bool rejected = false;
        try { dehazeFrame(cv::Mat()); } catch (const cv::Exception&) { rejected = true; }
        CV_Assert(rejected);
        std::cout << "Consumer test passed: dehazeFrame, SmoothCLAHE and both stretch APIs, OpenCV " << CV_VERSION << '\n';
        return 0;
    } catch (const std::exception& e) { std::cerr << e.what() << '\n'; return 1; }
}

