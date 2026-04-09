#pragma once
#include "IFilter.h"


struct IThresConfig : public IConfig {
public:
	int thres = 45;
	int maxvalue = 255;
	cv::ThresholdTypes type = cv::ThresholdTypes::THRESH_BINARY;
};

class IThreshold : public IFilter {
public:
	IThreshold() {
		config.reset(new IThresConfig);
	}
	IThreshold(const IThreshold& T) : config(T.config) {};

	~IThreshold() {}

	void apply(cv::Mat& src, cv::Mat& dst) override;

public:
	std::shared_ptr<IThresConfig> config = nullptr;
};