#pragma once
#include "IFilter.h"

struct ICircleConfig : public IConfig {
	FindColor color = FindColor::BLACK;
};


struct ICircleReport {
	float min_radius = 0.0f;
	float max_radius = 0.0f;
	cv::Point center = { 0, 0 };

};


class ICircle : public IFilter {
public:
	ICircle() {
		config.reset(new ICircleConfig);
		report.reset(new ICircleReport);
	}

	ICircle(const ICircle& T) : config(T.config) {
		report.reset(new ICircleReport);
	}

	void apply(cv::Mat& src, cv::Mat& dst);

	void applycv1(cv::Mat& src);
	void applycv2(cv::Mat& src);

	void paint(cv::Mat& img);

public:
	std::shared_ptr<ICircleConfig> config = nullptr;
	std::shared_ptr<ICircleReport> report = nullptr;
};