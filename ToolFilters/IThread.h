#pragma once
#include "IFilter.h"
#include <vector>

struct IThreadConfig : public IConfig {
	Direction direct = Direction::LEFT_TO_RIGHT;
};

struct IThreadReport {
	float d = 0.0f;  // 大径/顶径
	float d1 = 0.0f;  // 小径/底径
	float p = 0.0f;  // 螺距
	float angle = 0.0f;  // 倾斜角
	int count = 0;  // 牙数
	std::vector<std::vector<cv::Point>> D;
	std::vector<std::vector<cv::Point>> D1;
};

class IThread : public IFilter {
public:
	IThread() {
		config.reset(new IThreadConfig);
		report.reset(new IThreadReport);
		text = "";
	};

	IThread(const IThread& T) : config(T.config) {
		report.reset(new IThreadReport);
	};

	void apply(cv::Mat& src, cv::Mat& dst);

	void paint(cv::Mat& img);

public:
	std::shared_ptr<IThreadConfig> config = nullptr;
	std::shared_ptr<IThreadReport> report = nullptr;
	std::string text;
};