#pragma once
#include "IFilter.h"

struct IDiameterReport {
	cv::Point center = { 0, 0 };
	int diameter = 0;
};

struct IDiameterConfig : public IConfig {
	FindColor color = FindColor::BLACK;
};

class IDiameter : public IFilter {
public:
	IDiameter() {
		config.reset(new IDiameterConfig);
		report.reset(new IDiameterReport);
	}

	IDiameter(const IDiameter &T) : config(T.config), report(new IDiameterReport){}

	void apply(cv::Mat& src, cv::Mat& dst);

	void paint(cv::Mat& img);

public:
	std::shared_ptr<IDiameterConfig> config = nullptr;
	std::shared_ptr<IDiameterReport> report = nullptr;
};