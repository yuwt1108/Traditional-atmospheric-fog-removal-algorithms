#include "szpt.h"
#include <iostream>

int main()
{
    try {
        for (const auto size : {cv::Size(1, 1), cv::Size(37, 23), cv::Size(1920, 1080)}) {
            cv::Mat storage(size.height + 2, size.width + 2, CV_8UC3);
            cv::randu(storage, 0, 256);
            cv::Mat frame = storage(cv::Rect(1, 1, size.width, size.height));
            const cv::Mat before = frame.clone();
            const cv::Mat output = dehazeFrame(frame);
            CV_Assert(output.size() == frame.size() && output.type() == frame.type());
            cv::Mat stretched;
            percentileStretch(frame, stretched);
            CV_Assert(stretched.size() == frame.size() && stretched.type() == frame.type());
            percentileStretchPerChannel(frame, stretched);
            CV_Assert(stretched.size() == frame.size() && stretched.type() == frame.type());
            CV_Assert(cv::norm(frame, before, cv::NORM_INF) == 0);
            cv::Mat gray, separate;
            cv::cvtColor(frame, gray, cv::COLOR_BGR2GRAY);
            SmoothCLAHE clahe;
            clahe.apply(gray, separate);
            clahe.apply(gray, gray);
            CV_Assert(cv::norm(gray, separate, cv::NORM_INF) == 0);
        }
        const cv::Mat black = cv::Mat::zeros(17, 23, CV_8UC3);
        CV_Assert(cv::norm(dehazeFrame(black), cv::NORM_INF) == 0);
        bool rejected = false;
        try { dehazeFrame(cv::Mat()); } catch (const cv::Exception&) { rejected = true; }
        CV_Assert(rejected);
        std::cout << "Dehaze, percentile stretch and SmoothCLAHE passed, OpenCV " << CV_VERSION << '\n';
        return 0;
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
