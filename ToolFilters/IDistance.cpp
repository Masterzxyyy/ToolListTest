#include "IDistance.h"
#include <numeric>

void IDistance::apply(cv::Mat& src, cv::Mat& dst)
{
	if (!config)
	{
		throw "missing config error in " __FUNCTION__;
		return;
	}
	cv::Point start;
	cv::Mat image_roi = src(config->rect);
	cv::cvtColor(image_roi, image_roi, cv::COLOR_BGR2GRAY);

	std::vector<std::pair<int, int>> pos; // 存储每行（列）查找到的起点终点
	std::vector<int> distance;

	int first_search;
	int second_search; //遍历像素，first是外层，second是内层

	if (config->direction == Direction::LEFT_TO_RIGHT)
	{
		pos.resize(image_roi.rows);
		distance.resize(image_roi.rows);
		first_search = image_roi.rows; //从左至右的方法，按行遍历每个元素
		second_search = image_roi.cols;
		for (int i = 0; i < first_search; i++)
		{
			bool flag = false; //标记是否已经找到起点
			for (int j = 0; j < second_search; j++)
			{
				if (!flag && image_roi.at<uchar>(i, j) == (int)config->color)
				{
					pos[i] = std::make_pair(j, -1);  //记录起点
					flag = true;
					continue;
				}
				if ((flag && image_roi.at<uchar>(i, j) != (int)config->color))
				{
					pos[i].second = j;  // 记录终点
					distance[i] = pos[i].second - pos[i].first;
					break;
				}
				if (j == second_search - 1)  // 直到最后也没有结束时，长度为图像末尾-起点
				{
					pos[i].second = j;
					distance[i] = pos[i].second - pos[i].first;
				}
			}
		}
	}
	else
	{
		pos.resize(image_roi.cols);
		first_search = image_roi.cols; //从上至下的方法，按列遍历每个元素
		second_search = image_roi.rows;
		for (int i = 0; i < first_search; i++)
		{
			bool flag = false; //标记是否已经找到起点
			for (int j = 0; j < second_search; j++)
			{
				if (!flag && image_roi.at<uchar>(j, i) == (int)config->color)
				{
					pos[i] = std::make_pair(j, -1);  //记录起点
					flag = true;
					continue;
				}
				if ((flag && image_roi.at<uchar>(j, i) != (int)config->color) || j == second_search - 1)  //直到最后也没有结束时，长度为图像末尾-起点
				{
					pos[i].second = j;  // 记录终点
					break;
				}
			}
		}
	}
	double result = 0;
	long int count = 0;
	switch (config->strategy)
	{
	case Strategy::MAX:
	{
		auto it = std::max_element(distance.begin(), distance.end());
		count = it - distance.begin();
		result = *it;
		break;
	}
	case Strategy::MIN:
	{
		auto it = std::max_element(distance.begin(), distance.end());
		count = it - distance.begin();
		result = *it;
		break;
	}
	case Strategy::AVERAGE:
	{
		double sumValue = accumulate(begin(distance), end(distance), 0.0);   // 求vector和
		count = distance.size() / 2;
		result = sumValue / distance.size(); // 求均值
		break;
	}
	default:
		break;
	}
	if (config->direction == Direction::LEFT_TO_RIGHT)
	{
		report->pos_start = cv::Point(pos[count].first + config->rect.x, count + config->rect.y);
		report->pos_end = cv::Point(pos[count].second + config->rect.x, count + config->rect.y);
	}
	else
	{
		report->pos_start = cv::Point(pos[count].first + config->rect.x, count + config->rect.y);
		report->pos_end = cv::Point(pos[count].second + config->rect.x, count + +config->rect.y);
	}
	report->value = result;
}

void IDistance::paint(cv::Mat& img)
{
	if (!report)
	{
		throw "missing report error in " __FUNCTION__;
		return;
	}
	cv::line(img, report->pos_start, report->pos_end, cv::Scalar(0, 0, 255));
}