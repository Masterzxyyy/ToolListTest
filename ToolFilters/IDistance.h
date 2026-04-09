#pragma once
#include "IFilter.h"


enum class Strategy {
	MAX,
	MIN,
	AVERAGE
};

struct IDistanceReport {
	int value = -1;
	cv::Point pos_start = { 0, 0 };
	cv::Point pos_end = { 0, 0 };
};

struct IDistanceConfig : public IConfig {
	Direction direction = Direction::LEFT_TO_RIGHT;
	FindColor color = FindColor::BLACK;
	Strategy strategy = Strategy::MAX;
};

class IDistance : public IFilter {
public:
	IDistance() {
		config.reset(new IDistanceConfig);
		report.reset(new IDistanceReport);
	}
	IDistance(const IDistance& T) : config(T.config) {
		report.reset(new IDistanceReport);
	};

	void apply(cv::Mat& src, cv::Mat& dst) override;

	void paint(cv::Mat& img) override;

public:
	std::shared_ptr<IDistanceConfig>  config = nullptr;
	std::shared_ptr<IDistanceReport> report = nullptr;

};