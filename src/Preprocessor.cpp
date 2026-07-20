#include "Preprocessor.h"

Preprocessor::Preprocessor(
    int inputWidth,
    int inputHeight)
    : width_(inputWidth),
      height_(inputHeight)
{
}

bool Preprocessor::Run(
    const cv::Mat& image,
    std::vector<float>& tensor)
{
    if (image.empty())
        return false;

    //----------------------------------
    // Resize（第5课先简单 Resize）
    //----------------------------------

    cv::Mat resized;

    cv::resize(
        image,
        resized,
        cv::Size(width_, height_));

    //----------------------------------
    // BGR -> RGB
    //----------------------------------

    cv::Mat rgb;

    cv::cvtColor(
        resized,
        rgb,
        cv::COLOR_BGR2RGB);

    //----------------------------------
    // uint8 -> float
    //----------------------------------

    cv::Mat floatImage;

    rgb.convertTo(
        floatImage,
        CV_32FC3,
        1.0f / 255.0f);

    //----------------------------------
    // HWC -> CHW
    //----------------------------------

    tensor.resize(3 * width_ * height_);

    std::vector<cv::Mat> channels(3);

    for (int i = 0; i < 3; ++i)
    {
        channels[i] = cv::Mat(
            height_,
            width_,
            CV_32FC1,
            tensor.data() + i * width_ * height_);
    }

    cv::split(floatImage, channels);

    return true;
}