#include "yolov5_screw.h"
#include <string>
#include <iostream>

using namespace std;
YOLOv5ORTDetector::~YOLOv5ORTDetector() {

}

std::string labels_txt_file = "predefined_classes.txt";
std::vector<std::string> readClassNames();
std::vector<std::string> readClassNames()
{
	std::vector<std::string> classNames;

	std::ifstream fp(labels_txt_file);
	if (!fp.is_open())
	{
		printf("could not open file...\n");
		exit(-1);
	}
	std::string name;
	while (!fp.eof())
	{
		std::getline(fp, name);
		if (name.length())
			classNames.push_back(name);
	}
	fp.close();
	return classNames;
}

Mat YOLOv5ORTDetector::detect(const cv::Mat& inputImage) {
	// 定义缩放因子
	float x_factor = 0.0;
	float y_factor = 0.0;

	// 读取类别名称
	std::vector<std::string> labels = readClassNames();

	// 复制输入图像
	cv::Mat frame = inputImage.clone();

	// 定义ONNX模型文件路径
	std::string onnxpath = "best.onnx";
	std::wstring modelPath = std::wstring(onnxpath.begin(), onnxpath.end());

	// 创建ONNX会话选项
	Ort::SessionOptions session_options;

	// 创建ORT环境对象，并设置日志级别和日志名称
	Ort::Env env = Ort::Env(ORT_LOGGING_LEVEL_ERROR, "yolov5s-onnx");

	// 设置图优化级别为基本优化
	session_options.SetGraphOptimizationLevel(ORT_ENABLE_BASIC);
	// 输出信息，尝试使用GPU设备
	std::cout << "onnxruntime inference try to use GPU Device" << std::endl;
	// 添加CUDA执行提供程序
	OrtSessionOptionsAppendExecutionProvider_CUDA(session_options, 0);
	// 创建ONNX会话
	Ort::Session session_(env, modelPath.c_str(), session_options);

	// 获取输入和输出节点信息
	int input_nodes_num = session_.GetInputCount();
	int output_nodes_num = session_.GetOutputCount();
	std::vector<std::string> input_node_names;
	std::vector<std::string> output_node_names;
	Ort::AllocatorWithDefaultOptions allocator;
	int input_h = 0;
	int input_w = 0;

	// 查询输入数据格式
	for (int i = 0; i < input_nodes_num; i++) {
		// 获取输入节点名称
		auto input_name = session_.GetInputNameAllocated(i, allocator);
		input_node_names.push_back(input_name.get());
		// 获取输入节点形状信息
		auto inputShapeInfo = session_.GetInputTypeInfo(i).GetTensorTypeAndShapeInfo().GetShape();
		int ch = inputShapeInfo[1];
		input_h = inputShapeInfo[2];
		input_w = inputShapeInfo[3];
		// 输出输入格式信息
		std::cout << "input format: " << ch << "x" << input_h << "x" << input_w << std::endl;
	}

	// 查询输出数据格式
	int num = 0;
	int nc = 0;
	for (int i = 0; i < output_nodes_num; i++) {
		// 获取输出节点名称
		auto output_name = session_.GetOutputNameAllocated(i, allocator);
		output_node_names.push_back(output_name.get());
		// 获取输出节点形状信息
		auto outShapeInfo = session_.GetOutputTypeInfo(i).GetTensorTypeAndShapeInfo().GetShape();
		num = outShapeInfo[1];
		nc = outShapeInfo[2];
		// 输出输出格式信息
		std::cout << "output format: " << num << "x" << nc << std::endl;
	}

	// 获取当前时间，用于计算图像预处理耗时
	int64 start = cv::getTickCount();

	// 获取图像的宽度和高度
	int w = frame.cols;
	int h = frame.rows;

	// 计算图像的最大边长
	int _max = std::max(h, w);

	// 创建一个与最大边长相同的空白图像，并将原图像复制到该图像的中心位置
	cv::Mat image = cv::Mat::zeros(cv::Size(_max, _max), CV_8UC3);
	cv::Rect roi(0, 0, w, h);
	frame.copyTo(image(roi));

	// 计算图像缩放因子
	x_factor = image.cols / static_cast<float>(640);
	y_factor = image.rows / static_cast<float>(640);

	// 将图像转换为模型期望的输入格式，并归一化像素值到[0,1]范围
	cv::Mat blob = cv::dnn::blobFromImage(image, 1.0 / 255.0, cv::Size(input_w, input_h), cv::Scalar(0, 0, 0), true, false);

	// 计算输入数据的像素数量
	size_t tpixels = input_h * input_w * 3;

	// 创建输入数据的形状信息
	std::array<int64_t, 4> input_shape_info{ 1, 3, input_h, input_w };

	// 设置输入数据并进行推理
	// 创建内存信息，用于分配CPU内存
	auto allocator_info = Ort::MemoryInfo::CreateCpu(OrtDeviceAllocator, OrtMemTypeCPU);

	// 创建输入张量，使用前面生成的blob作为数据，指定形状信息
	Ort::Value input_tensor_ = Ort::Value::CreateTensor<float>(allocator_info, blob.ptr<float>(), tpixels, input_shape_info.data(), input_shape_info.size());

	// 设置输入节点名称
	const std::array<const char*, 1> inputNames = { input_node_names[0].c_str() };

	// 设置输出节点名称
	const std::array<const char*, 1> outNames = { output_node_names[0].c_str() };

	// 创建一个向量，用于存储推理结果
	std::vector<Ort::Value> ort_outputs;

	try {
		// 运行ONNX会话，进行模型推理
		ort_outputs = session_.Run(Ort::RunOptions{ nullptr }, inputNames.data(), &input_tensor_, 1, outNames.data(), outNames.size());
	}
	catch (std::exception e) {
		// 捕获可能抛出的异常，并输出异常信息
		std::cout << e.what() << std::endl;
	}

	// 获取推理结果的指针
	const float* pdata = ort_outputs[0].GetTensorMutableData<float>();

	// 后处理, 1xconcat_output_dim_1x85, 85 = 4(box) + 1(conf) + 80(classes)
	// 定义存储检测结果的向量
	std::vector<cv::Rect> boxes;        // 存储检测框
	std::vector<int> classIds;          // 存储类别标签
	std::vector<float> confidences;     // 存储置信度

	// 从检测输出中提取检测结果
	cv::Mat det_output(num, nc, CV_32F, (float*)pdata);

	for (int i = 0; i < det_output.rows; i++) {
		// 获取检测结果的置信度
		float confidence = det_output.at<float>(i, 4);
		// 如果置信度低于阈值，跳过此次循环
		if (confidence < 0.35) {  // 使用新的置信度阈值
			continue;
		}

		// 获取检测结果的类别得分
		cv::Mat classes_scores = det_output.row(i).colRange(5, nc);
		cv::Point classIdPoint;
		double score;
		// 获取最高得分的类别索引
		minMaxLoc(classes_scores, 0, &score, 0, &classIdPoint);

		// 计算最终得分
		float final_score = confidence * score;

		// 如果最终得分大于阈值
		if (final_score > 0.25)
		{
			// 获取检测框的位置和尺寸
			float cx = det_output.at<float>(i, 0);
			float cy = det_output.at<float>(i, 1);
			float ow = det_output.at<float>(i, 2);
			float oh = det_output.at<float>(i, 3);
			int x = static_cast<int>((cx - 0.5 * ow) * x_factor);
			int y = static_cast<int>((cy - 0.5 * oh) * y_factor);
			int width = static_cast<int>(ow * x_factor);
			int height = static_cast<int>(oh * y_factor);

			// 创建矩形框对象并添加到相应的向量中
			cv::Rect box;
			box.x = x;
			box.y = y;
			box.width = width;
			box.height = height;
			boxes.push_back(box);
			classIds.push_back(classIdPoint.x);
			confidences.push_back(final_score);  // 使用最终得分
		}
	}

	// NMS
	// 定义一个向量，用于存储经过非极大值抑制（NMS）后保留的检测框的索引
	std::vector<int> indexes;
	// 应用非极大值抑制算法，筛选出一组保留的检测框的索引
	cv::dnn::NMSBoxes(boxes, confidences, 0.25, 0.65, indexes);  // 使用新的IOU阈值

	// 遍历保留的检测框索引
	for (size_t i = 0; i < indexes.size(); i++) {
		// 获取当前索引对应的检测框索引和类别ID
		int idx = indexes[i];
		int cid = classIds[idx];
		// 在图像上绘制矩形框和类别名称
		cv::rectangle(frame, boxes[idx], cv::Scalar(0, 0, 255), 2, 8, 0);  // 绘制矩形框
		putText(frame, labels[cid].c_str(), boxes[idx].tl(), cv::FONT_HERSHEY_PLAIN, 1.0, cv::Scalar(255, 0, 0), 1, 8);  // 绘制类别名称
	}

	// 计算FPS并绘制在图像上
	float t = (cv::getTickCount() - start) / static_cast<float>(cv::getTickFrequency());
	putText(frame, cv::format("FPS: %.2f", 1.0 / t), cv::Point(20, 40), cv::FONT_HERSHEY_PLAIN, 2.0, cv::Scalar(255, 0, 0), 2, 8);

	// 释放资源
	session_options.release();
	session_.release();
	return frame;
}

Mat YOLOv5ORTDetector::detect(std::string matpath) {
	// 定义缩放因子
	float x_factor = 0.0;
	float y_factor = 0.0;

	// 读取类别名称
	std::vector<std::string> labels = readClassNames();

	// 从文件加载图像
	cv::Mat frame = cv::imread(matpath);

	// 定义ONNX模型文件路径
	std::string onnxpath = "best.onnx";
	std::wstring modelPath = std::wstring(onnxpath.begin(), onnxpath.end());

	// 创建ONNX会话选项
	Ort::SessionOptions session_options;

	// 创建ORT环境对象，并设置日志级别和日志名称
	Ort::Env env = Ort::Env(ORT_LOGGING_LEVEL_ERROR, "yolov5s-onnx");

	// 设置图优化级别为基本优化
	session_options.SetGraphOptimizationLevel(ORT_ENABLE_BASIC);
	// 输出信息，尝试使用GPU设备
	std::cout << "onnxruntime inference try to use GPU Device" << std::endl;
	// 添加CUDA执行提供程序
	OrtSessionOptionsAppendExecutionProvider_CUDA(session_options, 0);
	// 创建ONNX会话
	Ort::Session session_(env, modelPath.c_str(), session_options);

	// 获取输入和输出节点信息
	int input_nodes_num = session_.GetInputCount();
	int output_nodes_num = session_.GetOutputCount();
	std::vector<std::string> input_node_names;
	std::vector<std::string> output_node_names;
	Ort::AllocatorWithDefaultOptions allocator;
	int input_h = 0;
	int input_w = 0;


	// 查询输入数据格式
	for (int i = 0; i < input_nodes_num; i++) {
		// 获取输入节点名称
		auto input_name = session_.GetInputNameAllocated(i, allocator);
		input_node_names.push_back(input_name.get());
		// 获取输入节点形状信息
		auto inputShapeInfo = session_.GetInputTypeInfo(i).GetTensorTypeAndShapeInfo().GetShape();
		int ch = inputShapeInfo[1];
		input_h = inputShapeInfo[2];
		input_w = inputShapeInfo[3];
		// 输出输入格式信息
		std::cout << "input format: " << ch << "x" << input_h << "x" << input_w << std::endl;
	}

	// 查询输出数据格式
	int num = 0;
	int nc = 0;
	for (int i = 0; i < output_nodes_num; i++) {
		// 获取输出节点名称
		auto output_name = session_.GetOutputNameAllocated(i, allocator);
		output_node_names.push_back(output_name.get());
		// 获取输出节点形状信息
		auto outShapeInfo = session_.GetOutputTypeInfo(i).GetTensorTypeAndShapeInfo().GetShape();
		num = outShapeInfo[1];
		nc = outShapeInfo[2];
		// 输出输出格式信息
		std::cout << "output format: " << num << "x" << nc << std::endl;
	}


	// 获取当前时间，用于计算图像预处理耗时
	int64 start = cv::getTickCount();

	// 获取图像的宽度和高度
	int w = frame.cols;
	int h = frame.rows;

	// 计算图像的最大边长
	int _max = std::max(h, w);

	// 创建一个与最大边长相同的空白图像，并将原图像复制到该图像的中心位置
	cv::Mat image = cv::Mat::zeros(cv::Size(_max, _max), CV_8UC3);
	cv::Rect roi(0, 0, w, h);
	frame.copyTo(image(roi));

	// 计算图像缩放因子
	x_factor = image.cols / static_cast<float>(640);
	y_factor = image.rows / static_cast<float>(640);

	// 将图像转换为模型期望的输入格式，并归一化像素值到[0,1]范围
	cv::Mat blob = cv::dnn::blobFromImage(image, 1.0 / 255.0, cv::Size(input_w, input_h), cv::Scalar(0, 0, 0), true, false);

	// 计算输入数据的像素数量
	size_t tpixels = input_h * input_w * 3;

	// 创建输入数据的形状信息
	std::array<int64_t, 4> input_shape_info{ 1, 3, input_h, input_w };

	// 设置输入数据并进行推理
	// 创建内存信息，用于分配CPU内存
	auto allocator_info = Ort::MemoryInfo::CreateCpu(OrtDeviceAllocator, OrtMemTypeCPU);

	// 创建输入张量，使用前面生成的blob作为数据，指定形状信息
	Ort::Value input_tensor_ = Ort::Value::CreateTensor<float>(allocator_info, blob.ptr<float>(), tpixels, input_shape_info.data(), input_shape_info.size());

	// 设置输入节点名称
	const std::array<const char*, 1> inputNames = { input_node_names[0].c_str() };

	// 设置输出节点名称
	const std::array<const char*, 1> outNames = { output_node_names[0].c_str() };


	// 创建一个向量，用于存储推理结果
	std::vector<Ort::Value> ort_outputs;

	try {
		// 运行ONNX会话，进行模型推理
		ort_outputs = session_.Run(Ort::RunOptions{ nullptr }, inputNames.data(), &input_tensor_, 1, outNames.data(), outNames.size());
	}
	catch (std::exception e) {
		// 捕获可能抛出的异常，并输出异常信息
		std::cout << e.what() << std::endl;
	}


	// 获取推理结果的指针
	const float* pdata = ort_outputs[0].GetTensorMutableData<float>();


	// 后处理, 1xconcat_output_dim_1x85, 85 = 4(box) + 1(conf) + 80(classes)
	// 定义存储检测结果的向量
	std::vector<cv::Rect> boxes;        // 存储检测框
	std::vector<int> classIds;          // 存储类别标签
	std::vector<float> confidences;     // 存储置信度

	// 从检测输出中提取检测结果
	cv::Mat det_output(num, nc, CV_32F, (float*)pdata);

	for (int i = 0; i < det_output.rows; i++) {
		// 获取检测结果的置信度
		float confidence = det_output.at<float>(i, 4);
		// 如果置信度低于阈值，跳过此次循环
		if (confidence < 0.35) {  // 使用新的置信度阈值
			continue;
		}

		// 获取检测结果的类别得分
		cv::Mat classes_scores = det_output.row(i).colRange(5, nc);
		cv::Point classIdPoint;
		double score;
		// 获取最高得分的类别索引
		minMaxLoc(classes_scores, 0, &score, 0, &classIdPoint);

		// 计算最终得分
		float final_score = confidence * score;

		// 如果最终得分大于阈值
		if (final_score > 0.25)
		{
			// 获取检测框的位置和尺寸
			float cx = det_output.at<float>(i, 0);
			float cy = det_output.at<float>(i, 1);
			float ow = det_output.at<float>(i, 2);
			float oh = det_output.at<float>(i, 3);
			int x = static_cast<int>((cx - 0.5 * ow) * x_factor);
			int y = static_cast<int>((cy - 0.5 * oh) * y_factor);
			int width = static_cast<int>(ow * x_factor);
			int height = static_cast<int>(oh * y_factor);

			// 创建矩形框对象并添加到相应的向量中
			cv::Rect box;
			box.x = x;
			box.y = y;
			box.width = width;
			box.height = height;
			boxes.push_back(box);
			classIds.push_back(classIdPoint.x);
			confidences.push_back(final_score);  // 使用最终得分
		}
	}


	// NMS
	// 定义一个向量，用于存储经过非极大值抑制（NMS）后保留的检测框的索引
	std::vector<int> indexes;
	// 应用非极大值抑制算法，筛选出一组保留的检测框的索引
	cv::dnn::NMSBoxes(boxes, confidences, 0.25, 0.65, indexes);  // 使用新的IOU阈值

	// 遍历保留的检测框索引
	for (size_t i = 0; i < indexes.size(); i++) {
		// 获取当前索引对应的检测框索引和类别ID
		int idx = indexes[i];
		int cid = classIds[idx];
		// 在图像上绘制矩形框和类别名称
		cv::rectangle(frame, boxes[idx], cv::Scalar(0, 0, 255), 2, 8, 0);  // 绘制矩形框
		putText(frame, labels[cid].c_str(), boxes[idx].tl(), cv::FONT_HERSHEY_PLAIN, 1.0, cv::Scalar(255, 0, 0), 1, 8);  // 绘制类别名称
	}

	// 计算FPS并绘制在图像上
	float t = (cv::getTickCount() - start) / static_cast<float>(cv::getTickFrequency());
	putText(frame, cv::format("FPS: %.2f", 1.0 / t), cv::Point(20, 40), cv::FONT_HERSHEY_PLAIN, 2.0, cv::Scalar(255, 0, 0), 2, 8);

	// 显示图像
	/*cv::imshow("ONNXRUNTIME1.13 + YOLOv5 7.0推理演示", frame);
	cv::waitKey(0);*/
	session_options.release();
	session_.release();
	return frame;

	/*string imgname = "C:/Users/masterzxyyy/Pictures/detect_yolo.jpg";
	imwrite(imgname, frame);*/

	

}
