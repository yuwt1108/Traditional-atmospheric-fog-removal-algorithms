//#include "szpt.h"
//#include <iostream>
//#include <filesystem>
//#include <fstream>
//#include <vector>
//
//int main()
//{
//    try {
//        auto path = std::filesystem::u8path(u8R"(input.jpg)");
//        auto outPath = std::filesystem::u8path(u8R"(output.png)");
//
//        std::ifstream fin(path, std::ios::binary);
//        std::vector<uchar> data((std::istreambuf_iterator<char>(fin)), {});
//        cv::Mat frame = cv::imdecode(data, cv::IMREAD_COLOR);
//
//        cv::resize(frame, frame, {}, 1, 1, cv::INTER_AREA);
//
//
//        cv::Mat result = dehazeFrame(frame);            //输出1  result
//
//        cv::Mat  enhanced;
//
//        percentileStretch(result, enhanced);   //输出2   enhanced
//
//
//        //cv::Mat hsv;
//        //cv::cvtColor(shared, hsv, cv::COLOR_BGR2HSV);
//        //std::vector<cv::Mat> chs; cv::split(hsv, chs);
//        //chs[1].convertTo(chs[1], -1, 1.0);
//        //cv::merge(chs, hsv);
//        //cv::cvtColor(hsv, shared, cv::COLOR_HSV2BGR);  
//
//
//        std::vector<uchar> buf;
//        cv::imencode(".png", result, buf);
//        std::ofstream fout(outPath, std::ios::binary);
//        fout.write((char*)buf.data(), buf.size());
//        std::cout << "Saved: " << outPath.u8string() << '\n';
//
//        cv::imshow("Dehazed", result);
//        cv::imshow("percentileStretch", enhanced);
//        cv::waitKey(0);
//        cv::destroyAllWindows();
//        return 0;
//    }
//    catch (const std::exception& e) {
//        cv::destroyAllWindows();
//        std::cerr << e.what() << '\n';
//        return 1;
//    }
//}
