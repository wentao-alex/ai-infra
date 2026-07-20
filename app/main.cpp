#include "Preprocessor.h"
#include "YoloDetector.h"
#include <opencv2/opencv.hpp>


int main()
{
    cv::Mat image = cv::imread("/home/yizhun/Learning/yolo/test.jpg");
    Preprocessor preprocess;
    std::vector<float> input;
    preprocess.Run(image,input);
    YoloDetector detector("/home/yizhun/Learning/yolo/models/yolov8n.onnx");
    detector.Infer(input);
    return 0;
}