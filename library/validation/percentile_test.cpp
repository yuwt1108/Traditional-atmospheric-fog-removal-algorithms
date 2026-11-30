#include "../../Demo/szpt.h"
#include <iostream>
int main() {
    cv::Mat storage(6, 258, CV_8UC3);
    cv::randu(storage, 0, 256);
    cv::Mat roi = storage(cv::Rect(1, 1, 256, 4));
    const cv::Mat before = roi.clone();
    for (bool protect : {false, true}) {
        cv::Mat output, copied;
        percentileStretchPerChannel(roi, output, 1, 99, protect, protect);
        percentileStretchPerChannel(roi.clone(), copied, 1, 99, protect, protect);
        CV_Assert(output.size() == roi.size() && output.type() == roi.type());
        CV_Assert(cv::norm(output, copied, cv::NORM_INF) == 0);
        CV_Assert(cv::norm(roi, before, cv::NORM_INF) == 0);
        cv::Mat inplace = roi.clone();
        percentileStretchPerChannel(inplace, inplace, 1, 99, protect, protect);
        CV_Assert(cv::norm(output, inplace, cv::NORM_INF) == 0);
    }
    cv::Mat ramp(1, 256, CV_8UC3), output;
    for (int v = 0; v < 256; ++v) ramp.at<cv::Vec3b>(0, v) = cv::Vec3b(v, v, v);
    percentileStretchPerChannel(ramp, output);
    CV_Assert(output.at<cv::Vec3b>(0, 1)[0] == 1);
    CV_Assert(output.at<cv::Vec3b>(0, 252)[0] == 250);
    CV_Assert(output.at<cv::Vec3b>(0, 255)[0] == 255);
    for (int v = 1; v < 256; ++v)
        CV_Assert(output.at<cv::Vec3b>(0, v)[0] >= output.at<cv::Vec3b>(0, v-1)[0]);
    percentileStretchPerChannel(cv::Mat::zeros(3, 3, CV_8UC3), output);
    CV_Assert(cv::norm(output, cv::NORM_INF) == 0);
    bool rejected = false;
    try { percentileStretchPerChannel(roi, output, 99, 1); }
    catch (const cv::Exception&) { rejected = true; }
    CV_Assert(rejected);
    // Shared histogram: identical scalar values must use the same LUT across channels.
    for (bool protect : {false, true}) {
        cv::Mat shared, copied;
        percentileStretch(roi, shared, 1, 99, protect, protect);
        percentileStretch(roi.clone(), copied, 1, 99, protect, protect);
        CV_Assert(shared.size() == roi.size() && shared.type() == roi.type());
        CV_Assert(cv::norm(shared, copied, cv::NORM_INF) == 0);
        CV_Assert(cv::norm(roi, before, cv::NORM_INF) == 0);
        cv::Mat inplace = roi.clone();
        percentileStretch(inplace, inplace, 1, 99, protect, protect);
        CV_Assert(cv::norm(shared, inplace, cv::NORM_INF) == 0);
    }
    percentileStretch(ramp, output);
    CV_Assert(output.at<cv::Vec3b>(0, 1)[0] == 15);
    CV_Assert(output.at<cv::Vec3b>(0, 253)[0] == 250);
    CV_Assert(output.at<cv::Vec3b>(0, 255)[0] == 255);
    for (int v = 1; v < 256; ++v)
        CV_Assert(output.at<cv::Vec3b>(0, v)[0] >= output.at<cv::Vec3b>(0, v-1)[0]);
    cv::Mat colors(1, 256, CV_8UC3);
    for (int v = 0; v < 256; ++v) colors.at<cv::Vec3b>(0, v) = cv::Vec3b(v, 255-v, (v+128)%256);
    percentileStretch(colors, output);
    const cv::Mat colorOutput = output.clone();
    cv::Mat grayRamp;
    percentileStretch(ramp, grayRamp);
    for (int x = 0; x < 256; ++x)
        for (int c = 0; c < 3; ++c)
            CV_Assert(colorOutput.at<cv::Vec3b>(0, x)[c] == grayRamp.at<cv::Vec3b>(0, colors.at<cv::Vec3b>(0, x)[c])[0]);
    percentileStretch(cv::Mat::zeros(3, 3, CV_8UC3), output);
    CV_Assert(cv::norm(output, cv::NORM_INF) == 0);
    rejected = false;
    try { percentileStretch(roi, output, 99, 1); }
    catch (const cv::Exception&) { rejected = true; }
    CV_Assert(rejected);
    std::cout << "Percentile stretch tests passed.\n";
}



