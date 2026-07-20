#include "YoloDetector.h"

#include <iostream>
#include <stdexcept>


YoloDetector::YoloDetector(
    const char* modelPath)
    :
    env_(
        ORT_LOGGING_LEVEL_WARNING,
        "AIInference")
{
    /*
        创建 Session
        env_:
            ONNX Runtime 环境
        options_:
            Session 配置
        modelPath:
            ONNX 模型路径
    */

    session_ =
        std::make_unique<Ort::Session>(
            env_,
            modelPath,
            options_);

    /*
        获取输入输出名称
        ONNX Runtime 不知道：
            images
            output0
        这些名字来自模型本身
    */


    Ort::AllocatorWithDefaultOptions allocator;

    //----------------------------
    // 获取输入名称
    //----------------------------
    size_t inputCount =
        session_->GetInputCount();

    for (size_t i = 0;
         i < inputCount;
         ++i)
    {
        auto name =
            session_->GetInputNameAllocated(
                i,
                allocator);

        inputNames_.push_back(
            name.get());
    }

    //----------------------------
    // 获取输出名称
    //----------------------------
    size_t outputCount =
        session_->GetOutputCount();

    for (size_t i = 0;
         i < outputCount;
         ++i)
    {
        auto name =
            session_->GetOutputNameAllocated(
                i,
                allocator);

        outputNames_.push_back(
            name.get());
    }

    std::cout
        << "Model loaded successfully."
        << std::endl;

    std::cout
        << "Input count: "
        << inputNames_.size()
        << std::endl;

    for(auto& name : inputNames_)
    {
        std::cout
            << "Input: "
            << name
            << std::endl;
    }

    std::cout
        << "Output count: "
        << outputNames_.size()
        << std::endl;

    for(auto& name : outputNames_)
    {
        std::cout
            << "Output: "
            << name
            << std::endl;
    }
}

bool YoloDetector::Infer(
    const std::vector<float>& input)
{
    if(!session_)
    {
        throw std::runtime_error(
            "Session is invalid.");
    }

    //--------------------------------
    // YOLOv8 输入 Shape
    // NCHW
    // 1 x 3 x 640 x 640
    //--------------------------------

    std::vector<int64_t> inputShape =
    {
        1,
        3,
        640,
        640
    };

    //--------------------------------
    // 创建 CPU MemoryInfo
    //--------------------------------
    Ort::MemoryInfo memoryInfo =
        Ort::MemoryInfo::CreateCpu(
            OrtArenaAllocator,
            OrtMemTypeDefault);

    //--------------------------------
    // 创建 Tensor
    //--------------------------------
    Ort::Value inputTensor =
        Ort::Value::CreateTensor<float>(
            memoryInfo,
            const_cast<float*>(input.data()),
            input.size(),
            inputShape.data(),
            inputShape.size()
        );

    //--------------------------------
    // Run 推理
    //--------------------------------
    std::vector<const char*> inputNames;
    for(auto& name : inputNames_)
    {
        inputNames.push_back(name.c_str());
    }

    std::vector<const char*> outputNames;
    for(auto& name : outputNames_)
    {
        outputNames.push_back(name.c_str());
    }

    auto outputs =
        session_->Run(
            Ort::RunOptions{nullptr},
            inputNames.data(),
            &inputTensor,
            inputNames.size(),
            outputNames.data(),
            outputNames.size()
        );

    //--------------------------------
    // 输出信息
    //--------------------------------

    std::cout
        << "Inference finished."
        << std::endl;

    for(size_t i = 0;
        i < outputs.size();
        ++i)
    {

        auto tensorInfo =
            outputs[i]
            .GetTensorTypeAndShapeInfo();

        auto shape = tensorInfo.GetShape();

        std::cout
            << "Output "
            << i
            << " shape: ";

        for(auto dim : shape)
        {
            std::cout
                << dim
                << " ";
        }

        std::cout << std::endl;
    }

    return true;
}