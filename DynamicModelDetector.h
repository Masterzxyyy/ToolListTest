#pragma once
#include <opencv2/opencv.hpp>
#include <onnxruntime_cxx_api.h>
#include <string>
#include <vector>
#include <fstream>
#include <iostream>

class DynamicModelDetector {
public:
    DynamicModelDetector();
    ~DynamicModelDetector();
    
    // 设置模型路径
    void setModelPath(const std::string& modelPath);
    
    // 检测函数
    cv::Mat detect(const cv::Mat& inputImage);
    
private:
    std::string modelPath;
    std::string labels_txt_file;
    
    // 读取类别名称
    std::vector<std::string> readClassNames();
}; 