#include "IDiameter.h"

void IDiameter::apply(cv::Mat& src, cv::Mat& dst) {
	if (!config)
	{
		throw "missing config error in " __FUNCTION__;
		return;
	}
	src.copyTo(dst);
	cv::Mat image_roi = src(config->rect);
	cv::cvtColor(image_roi, image_roi, cv::COLOR_BGR2GRAY);
	// cv::GaussianBlur(image_roi, image_roi, cv::Size(9, 9), 2, 2);
	std::vector<cv::Vec3f> circles;
	HoughCircles(image_roi, circles, cv::HOUGH_GRADIENT,
		2, image_roi.rows / 4, 200, 100);

	for (size_t i = 0; i < circles.size(); i++)
	{
		int radius = cvRound(circles[i][2]);
		if (radius * 2 > report->diameter) {  // 选取结果中最大的圆
			cv::Point center(cvRound(circles[i][0]), cvRound(circles[i][1]));
			report->center = center;
			report->diameter = radius * 2;
		}
	}
}

void IDiameter::paint(cv::Mat& img) {
	if (!report)
	{
		throw "missing report error in " __FUNCTION__;
		return;
	}

	cv::circle(img, report->center, 2, cv::Scalar(0, 0, 255), -1, 8, 0);  // 圆心
	cv::circle(img, report->center, report->diameter / 2, cv::Scalar(0, 0, 255), 2, 8, 0);  // 外圆
}
