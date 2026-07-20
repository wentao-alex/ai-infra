#pragma once

#include <opencv2/opencv.hpp>
#include <vector>

class Preprocessor
{
public:

    explicit Preprocessor(
        int inputWidth = 640,
        int inputHeight = 640);

    bool Run(
        const cv::Mat& image,
        std::vector<float>& tensor);

private:

    int width_;
    int height_;
};