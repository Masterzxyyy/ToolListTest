#include "IThreshold.h"

void IThreshold::apply(cv::Mat& src, cv::Mat& dst)
{
	if (!config)
	{
		throw "missing config error in " __FUNCTION__;
		return;
	}
	cv::Mat image_roi = src(config->rect);
	src.copyTo(dst);
	cv::Mat dst_roi;
	cv::threshold(image_roi, dst_roi, config->thres, config->maxvalue, config->type);
	dst_roi.copyTo(dst(config->rect));
}