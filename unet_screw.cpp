#include "unet_screw.h"
#include <string>
#include <iostream>

using namespace std;
UnetORTDetector::~UnetORTDetector() {

}

Mat UnetORTDetector::detect(const cv::Mat& inputImage) {
    cv::Mat frame = inputImage.clone();
    // 创建InferSession, 查询支持硬件设备
    // GPU Mode, 0 - gpu device id
    std::string onnxpath = "unet_dianpian.onnx";
    std::wstring modelPath = std::wstring(onnxpath.begin(), onnxpath.end());
    Ort::SessionOptions session_options;
    Ort::Env env = Ort::Env(ORT_LOGGING_LEVEL_ERROR, "unet-onnx");

    session_options.SetGraphOptimizationLevel(ORT_ENABLE_BASIC);
    std::cout << "onnxruntime inference try to use GPU Device" << std::endl;
    OrtSessionOptionsAppendExecutionProvider_CUDA(session_options, 0);
    // OrtSessionOptionsAppendExecutionProvider_CPU(session_options, 0);
    Ort::Session session_(env, modelPath.c_str(), session_options);

    // 获取输入和输出信息
    int input_nodes_num = session_.GetInputCount();  // 获取输入节点数量
    int output_nodes_num = session_.GetOutputCount();  // 获取输出节点数量
    std::vector<std::string> input_node_names;  // 存储输入节点名称的容器
    std::vector<std::string> output_node_names;  // 存储输出节点名称的容器
    Ort::AllocatorWithDefaultOptions allocator;  // 创建默认分配器

    // 查询输入数据格式
    int input_h = 0;  // 输入图像高度
    int input_w = 0;  // 输入图像宽度
    for (int i = 0; i < input_nodes_num; i++) {  // 遍历输入节点
        auto input_name = session_.GetInputNameAllocated(i, allocator);  // 获取输入节点名称
        input_node_names.push_back(input_name.get());  // 将输入节点名称添加到容器中
        auto inputShapeInfo = session_.GetInputTypeInfo(i).GetTensorTypeAndShapeInfo().GetShape();  // 获取输入节点的形状信息
        int ch = inputShapeInfo[1];  // 获取通道数
        input_h = inputShapeInfo[2];  // 获取输入图像高度
        input_w = inputShapeInfo[3];  // 获取输入图像宽度
        std::cout << "input format: " << ch << "x" << input_h << "x" << input_w << std::endl;  // 输出输入图像格式信息
    }

    // 查询输出数据格式，NCHW
    for (int i = 0; i < output_nodes_num; i++) {  // 遍历输出节点
        auto output_name = session_.GetOutputNameAllocated(i, allocator);  // 获取输出节点名称
        output_node_names.push_back(output_name.get());  // 将输出节点名称添加到容器中
        auto outShapeInfo = session_.GetOutputTypeInfo(i).GetTensorTypeAndShapeInfo().GetShape();  // 获取输出节点的形状信息
    }

    // 图象预处理 - 格式化操作
    int64 start = cv::getTickCount(); // 记录开始时间

    // 将输入图像转换为模型所需的格式
    cv::Mat blob = cv::dnn::blobFromImage(frame, 1.0 / 255.0, cv::Size(512, 512), cv::Scalar(0, 0, 0), true, false);
    // 计算图像的像素总数
    size_t tpixels = 512 * 512 * 3; // 512x512x3
    // 定义输入张量的形状信息
    std::array<int64_t, 4> input_shape_info{ 1, 3, 512, 512 }; // 输入张量的形状信息

    // 设置输入数据并进行推理
    auto allocator_info = Ort::MemoryInfo::CreateCpu(OrtDeviceAllocator, OrtMemTypeCPU);
    // 创建输入张量
    Ort::Value input_tensor_ = Ort::Value::CreateTensor<float>(allocator_info, blob.ptr<float>(), tpixels, input_shape_info.data(), input_shape_info.size());
    // 设置输入节点名称数组
    const std::array<const char*, 1> inputNames = { input_node_names[0].c_str() }; // 输入节点名称数组
    // 设置输出节点名称数组
    const std::array<const char*, 1> outNames = { output_node_names[0].c_str() }; // 输出节点名称数组

    std::vector<Ort::Value> ort_outputs;
    try {
        // 进行推理
        ort_outputs = session_.Run(Ort::RunOptions{ nullptr }, inputNames.data(), &input_tensor_, 1, outNames.data(), outNames.size());
    }
    catch (std::exception e) {
        // 捕获异常并输出错误信息
        std::cout << e.what() << std::endl;
    }

    // 处理模型输出，得到分割结果
    const float* mask_data = ort_outputs[0].GetTensorMutableData<float>(); // 获取输出张量数据指针

    // 获取模型输出的形状信息
    auto outShape = ort_outputs[0].GetTensorTypeAndShapeInfo().GetShape();
    int num_cn = outShape[1]; // 获取输出张量的通道数
    int out_h = outShape[2]; // 获取输出张量的高度
    int out_w = outShape[3]; // 获取输出张量的宽度
    std::cout << num_cn << "x" << out_h << "x" << out_w << std::endl;

    int step = out_h * out_w; // 计算每个通道的像素数
    // 创建用于展示结果的Mat对象
    cv::Mat result = cv::Mat::zeros(cv::Size(out_w, out_h), CV_8UC1);
    // 根据模型输出的数据填充结果Mat
    for (int row = 0; row < out_h; row++) {
        for (int col = 0; col < out_w; col++) {
            float c1 = mask_data[row * out_w + col]; // 获取第一个通道的像素值
            float c2 = mask_data[1 * step + row * out_w + col]; // 获取第二个通道的像素值
            // 根据像素值大小设置结果Mat的像素值
            if (c1 > c2) {
                result.at<uchar>(row, col) = 0; // 如果第一个通道的像素值大于第二个通道的像素值，则设置为0
            }
            else {
                result.at<uchar>(row, col) = 255; // 否则设置为255
            }
        }
    }

    // 将结果Mat展示出来
    //cv::imshow("result", result);
    // 对结果进行阈值处理，得到二值图像
    cv::Mat mask, binary;
    cv::resize(result, mask, cv::Size(frame.cols, frame.rows));
    cv::threshold(mask, binary, 0, 255, cv::THRESH_BINARY | cv::THRESH_OTSU);
    // 寻找轮廓
    std::vector<std::vector<cv::Point>> contours;
    cv::findContours(binary, contours, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);
    // 在原始图像上绘制轮廓
    cv::drawContours(frame, contours, -1, cv::Scalar(0, 0, 255), -1, 8);

    // 计算FPS并展示在图像上
    float t = (cv::getTickCount() - start) / static_cast<float>(cv::getTickFrequency());
    putText(frame, cv::format("FPS: %.2f", 1.0 / t), cv::Point(20, 40), cv::FONT_HERSHEY_PLAIN, 2.0, cv::Scalar(255, 0, 0), 2, 8);

    // 释放资源
    session_options.release();
    session_.release();

    return frame;
}