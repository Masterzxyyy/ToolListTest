#include "ICircle.h"
#include "utils.h"

void ICircle::apply(cv::Mat& src, cv::Mat& dst) {
	if (!config)
	{
		throw "missing config error in " __FUNCTION__;
		return;
	}
	cv::Mat image_roi = src(config->rect);
	cv::cvtColor(image_roi, image_roi, cv::COLOR_BGR2GRAY);

	int left_x = 0, right_x = 0, top_y = 0, bottom_y = 0;
	bool isfind = false;
	for (int i = 0; i < image_roi.cols; i++)  // 从左上角  由上至下
	{
		for (int j = 0; j < image_roi.rows; j++)
		{
			if (image_roi.at<uchar>(j, i) == int(config->color))
			{
				left_x = i;
				isfind = true;
				break;
			}
		}
		if (isfind) break;
	}
	if (!isfind)  // 区域内无内容
	{
		return;
	}
	else isfind = false;

	for (int i = image_roi.cols - 1; i >= 0; i--)  // 从右上角  由上至下
	{
		for (int j = 0; j < image_roi.rows; j++)
		{
			if (image_roi.at<uchar>(j, i) == uchar(config->color))
			{
				right_x = i;
				isfind = true;
				break;
			}
		}
		if (isfind) break;
	}
	isfind = false;

	for (int i = 0; i < image_roi.rows; i++)  // 从左上角  由左至右
	{
		for (int j = 0; j < image_roi.cols; j++)
		{
			if (image_roi.at<uchar>(i, j) == uchar(config->color))
			{
				top_y = i;
				isfind = true;
				break;
			}
		}
		if (isfind) break;
	}
	isfind = false;

	for (int i = image_roi.rows - 1; i >= 0; i--)  // 从左下角  由左至右
	{
		for (int j = 0; j < image_roi.cols; j++)
		{
			if (image_roi.at<uchar>(i, j) == uchar(config->color))
			{
				bottom_y = i;
				isfind = true;
				break;
			}
		}
		if (isfind) break;
	}

	report->center = cv::Point((right_x + left_x) / 2, (bottom_y + top_y) / 2);
	if(config->color == FindColor::BLACK)
		cv::bitwise_not(image_roi, image_roi);
	//查找外轮廓
	std::vector< std::vector<cv::Point> > contours;
	std::vector<cv::Vec4i> hierarchy;
	findContours(image_roi, contours, hierarchy, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);
	double max_dis = 0.0, min_dis = 0x3f3f3f3f;
	for (size_t i = 0; i < contours.size(); i++) {
		for (size_t j = 0; j < contours[i].size(); j++) {
			cv::Point p = contours[i][j];
			double dis = getDistance(p, report->center);
			max_dis = std::max(max_dis, dis);
			min_dis = std::min(min_dis, dis);
		}
	}
	report->max_radius = max_dis;
	report->min_radius = min_dis;

}

void ICircle::paint(cv::Mat& img) {
	if (!report)
	{
		throw "missing report error in " __FUNCTION__;
		return;
	}
	cv::circle(img, report->center, report->min_radius, cv::Scalar(0, 0, 255), 2, 8, 0);
	cv::circle(img, report->center, report->max_radius, cv::Scalar(0, 255, 0), 2, 8, 0);

}

void ICircle::applycv1(cv::Mat& src) {
	if (!config)
	{
		throw "missing config error in " __FUNCTION__;
		return;
	}
	cv::Mat image_roi = src(config->rect);
	cv::cvtColor(image_roi, image_roi, cv::COLOR_BGR2GRAY);

	//查找外轮廓
	std::vector< std::vector<cv::Point> > contours;
	std::vector<cv::Vec4i> hierarchy;
	findContours(image_roi, contours, hierarchy, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);
	//画出找到的轮廓
	cv::Mat result_image = cv::Mat::zeros(image_roi.size(), CV_8UC3);

	drawContours(result_image, contours, -1, cv::Scalar(0, 0, 255), 1, 8, hierarchy);
	//在每个轮廓中查找内切圆并画出来
	for (size_t t = 0; t < contours.size(); t++)
	{
		//查找内切圆
		int dist = 0;
		int maxdist = 0;
		cv::Point center;
		for (int i = image_roi.cols * 2 / 5; i < image_roi.cols * 3 / 5; i++)
		{
			for (int j = image_roi.rows * 2 / 5; j < image_roi.rows * 3 / 5; j++)
			{
				dist = pointPolygonTest(contours[t], cv::Point(i, j), true);
				if (dist > maxdist)
				{
					maxdist = dist;
					center = cv::Point(i, j);
				}
			}
		}
		report->min_radius = maxdist;
		report->center = center;
		//画出内切圆
		//circle(image_roi, center, maxdist, cv::Scalar(0, 255, 255));

	}
}

void ICircle::applycv2(cv::Mat& src) {
	if (!config)
	{
		throw "missing config error in " __FUNCTION__;
		return;
	}
	cv::Mat image_roi = src(config->rect);
	cv::cvtColor(image_roi, image_roi, cv::COLOR_BGR2GRAY);
	if (config->color == FindColor::WHITE)
		cv::bitwise_not(image_roi, image_roi);
	// 查找霍夫圆拟合
	std::vector<cv::Vec3f> circles;
	HoughCircles(image_roi, circles, cv::HOUGH_GRADIENT,
		2, image_roi.rows / 4, 100, 100);
	int temp = 0;
	for (size_t i = 0; i < circles.size(); i++)
	{
		int radius = cvRound(circles[i][2]);
		if (radius > temp) {  // 选取结果中最大的圆
			cv::Point center(cvRound(circles[i][0]), cvRound(circles[i][1]));
			report->center = center;
		}
	}
	cv::bitwise_not(image_roi, image_roi);
	// 查找外轮廓
	std::vector< std::vector<cv::Point> > contours;
	std::vector<cv::Vec4i> hierarchy;
	findContours(image_roi, contours, hierarchy, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);
	double max_dis = 0.0, min_dis = 0x3f3f3f3f;
	for (size_t i = 0; i < contours.size(); i++) {
		for (size_t j = 0; j < contours[i].size(); j++) {
			cv::Point p = contours[i][j];
			double dis = getDistance(p, report->center);
			max_dis = std::max(max_dis, dis);
			min_dis = std::min(min_dis, dis);
		}
	}
	report->max_radius = max_dis;
	report->min_radius = min_dis;


}