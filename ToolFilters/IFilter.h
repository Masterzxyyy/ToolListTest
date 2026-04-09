#pragma once
#include <string>
#include <opencv2/imgcodecs.hpp>
#include <opencv2/imgproc.hpp>
#include <memory>
#include "Format.h"

enum class Direction {
	UP_TO_DOWN,
	LEFT_TO_RIGHT
};

enum class FindColor {
	BLACK,
	WHITE = 255
};

class IItem {
public:
	int id;
	std::string name;
	bool state;
	IItem(int id, std::string name, bool state) :id(id), name(name), state(state) {};
};

struct IConfig {
public:
	cv::Rect rect = cv::Rect(0, 0, 0, 0);
};

class IFilter {
public:
	IFilter() {
		config.reset(new IConfig);
	}
	virtual void apply(cv::Mat& src, cv::Mat& dst) = 0;
	virtual void paint(cv::Mat& img) {};
	virtual ~IFilter() {};
public:
	std::shared_ptr<IConfig> config = nullptr;
};
