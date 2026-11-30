#include "../Demo/szpt.h"
#include <chrono>
#include <iostream>
#include <iomanip>
using Clock = std::chrono::steady_clock;
int main() {
 try {
  const auto path = u8R"(input.mp4)";
  cv::VideoCapture video(path, cv::CAP_FFMPEG);
  if (!video.isOpened()) throw std::runtime_error("Cannot open video");
  std::cout << "width=" << video.get(3) << " height=" << video.get(4)
   << " source_fps=" << video.get(5) << " expected_frames=" << video.get(7)
   << " threads=" << cv::getNumThreads() << std::endl;
  cv::Mat frame;
  if (!video.read(frame)) throw std::runtime_error("No frame");
  for (int i=0; i<5; ++i) dehazeFrame(frame);
  video.release();
  video.open(path, cv::CAP_FFMPEG);
  CV_Assert(video.isOpened());
  int count=0;
  double processing=0;
  const auto start=Clock::now();
  while (video.read(frame)) {
   const auto begin=Clock::now();
   cv::Mat result=dehazeFrame(frame);
   processing += std::chrono::duration<double>(Clock::now()-begin).count();
   CV_Assert(result.size()==frame.size() && result.type()==frame.type());
   ++count;
   if (count%300==0) std::cout << "processed=" << count << std::endl;
  }
  const double total=std::chrono::duration<double>(Clock::now()-start).count();
  CV_Assert(count>0 && processing>0);
  std::cout << std::fixed << std::setprecision(3) << "frames=" << count
   << " algorithm_seconds=" << processing << " total_seconds=" << total
   << " algorithm_fps=" << count/processing << " overall_fps=" << count/total
   << " algorithm_ms_per_frame=" << processing*1000/count << std::endl;
 } catch (const std::exception& e) { std::cerr << e.what(); return 1; }
}
