#pragma once

#include <onnxruntime_cxx_api.h>

#include <memory>
#include <vector>
#include <string>


class YoloDetector
{

public:

    explicit YoloDetector(
        const char* modelPath);


    bool Infer(
        const std::vector<float>& input);


private:

    Ort::Env env_;

    Ort::SessionOptions options_;

    std::unique_ptr<Ort::Session>
        session_;


    std::vector<std::string>
        inputNames_;


    std::vector<std::string>
        outputNames_;

};