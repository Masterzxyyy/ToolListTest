#pragma once
#pragma once

#include "onnxruntime_cxx_api.h"
#include "cpu_provider_factory.h"
#include <opencv2/opencv.hpp>
#include <fstream>
using namespace cv;

class YOLOv5ORTDetector {
public:
	Mat detect(std::string matpath);
	Mat detect(const cv::Mat& inputImage);
	~YOLOv5ORTDetector();
private:
};
