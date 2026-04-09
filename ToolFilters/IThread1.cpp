#include "IThread.h"

void IThread::apply(cv::Mat& src, cv::Mat& dst) {
	if (!config)
	{
		throw "missing config error in " __FUNCTION__;
		return;
	}
	cv::Mat image_roi = src(config->rect);
	cv::cvtColor(image_roi, image_roi, cv::COLOR_BGR2GRAY);

	// 提取边缘
	cv::Canny(image_roi, image_roi, 100, 50);
	std::vector<cv::Point> Points;
	std::vector<std::vector<cv::Point>> Dpoints(2), D1points(2);  // 保存大径D上的点和小径D1上的点，顺序左右或下上（保证结果是下标1-下标0）
	int prev = 0x3f3f3f3f;  // 保存上一个遍历的值，用于寻找极值
	int d_count1 = 0, d_count2 = 0, d1_count1 = 0, d1_count2 = 0;  // 保存查找到的点个数
	float avg_d = 0.0, avg_d1 = 0.0, avg_p = 0.0;  // 平均值
	bool increase = false;
	if (config->direct == Direction::LEFT_TO_RIGHT) {
		for(int i = image_roi.rows - 1; i >= 0; i -- )  // 左侧牙
			for (int j = 0; j < image_roi.cols; j ++ ) {
				if (image_roi.at<uchar>(i, j)) {
					Points.push_back({ j, i });  // 点 x = 列值 y = 行值
					break;
				}
			}
		int i = 0;
		while (i < Points.size() - 1 && Points[i].x == Points[i + 1].x) {  // 跳过相等情况
			i ++ ;
		}
		increase = Points[i].x < Points[i + 1].x;  // 初始上升状态
		for (; i < Points.size() - 2; i++) {
			if (increase) {  // 当x上升状态且遇到下降则为极大值（小径）
				if (Points[i + 1].x < Points[i].x) {
					D1points[0].push_back(Points[i]);
					d1_count1 ++ ;
					avg_d1 += Points[i].x;  // 小径
					increase = !increase;
					continue;
				}
			}
			else {
				if (Points[i + 1].x > Points[i].x) {  // 当x下降状态且遇到上升则为极小值（大径）
					Dpoints[0].push_back(Points[i]);
					d_count1 ++ ;
					avg_d += Points[i].x;  // 大径
					if (d_count1 > 1) avg_p += Dpoints[0][d_count1 - 2].y - Dpoints[0][d_count1 - 1].y;  // 计算牙距
					increase = !increase;
					continue;
				}
			}
		}
		report->d = avg_d / d_count1;  // 左平均
		report->d1 = avg_d1 / d_count1;
		avg_d = 0, avg_d1 = 0;

		Points.clear();
		for (int i = image_roi.rows - 1; i >= 0; i--)  // 右侧牙
			for (int j = image_roi.cols - 1; j >= 0; j --) {
				if (image_roi.at<uchar>(i, j)) {
					Points.push_back({ j, i });  // 点 x = 列值 y = 行值
					break;
				}
			}
		i = 0;
		while (i < Points.size() - 1 && Points[i].x == Points[i + 1].x) {  // 跳过相等情况
			i++;
		}
		increase = Points[i].x < Points[i + 1].x;  // 初始上升状态
		for (; i < Points.size() - 2; i++) {
			if (increase) {  // 当x上升状态且遇到下降则为极大值（大径）
				if (Points[i + 1].x < Points[i].x) {
					Dpoints[1].push_back(Points[i]);
					d_count2++;
					avg_d += Points[i].x;  // 两边径的差
					if (d_count2 > 1) avg_p += Dpoints[1][d_count2 - 2].y - Dpoints[1][d_count2 - 1].y;  // 计算牙距

					increase = !increase;
					continue;
				}
			}
			else {
				if (Points[i + 1].x > Points[i].x) {  // 当x下降状态且遇到上升则为极小值（小径）
					D1points[1].push_back(Points[i]);
					d1_count2++;
					avg_d1 += Points[i].x;  // 两边径的差
					increase = !increase;
					continue;
				}
			}
		}

	}
	avg_p /= (d_count1 + d_count2 - 2);
	avg_d /= d_count2;
	avg_d1 /= d_count2;
	report->count = std::min(d_count1, d_count2);
	report->p = avg_p;
	report->d = avg_d - report->d;
	report->d1 = avg_d1 - report->d1;
	report->D = Dpoints;
	report->D1 = D1points;

}

void IThread::paint(cv::Mat& img) {
	if (!report)
	{
		throw "missing report error in " __FUNCTION__;
		return;
	}
	if (config->direct == Direction::LEFT_TO_RIGHT) {
		if (report->D[0].size() > 2 && report->D[1].size() > 2) {
			int x1 = report->D[0][1].x, x2 = report->D[0][report->D[0].size() - 2].x;
			int y1 = report->D[0][1].y, y2 = report->D[0][report->D[0].size() - 2].y;
			cv::line(img, cv::Point(config->rect.x + x1, config->rect.y + y1), cv::Point(config->rect.x + x2, config->rect.y + y2), cv::Scalar(0, 0, 255));
			x1 = report->D[1][1].x, x2 = report->D[1][report->D[1].size() - 2].x;
			y1 = report->D[1][1].y, y2 = report->D[1][report->D[1].size() - 2].y;
			cv::line(img, cv::Point(config->rect.x + x1, config->rect.y + y1), cv::Point(config->rect.x + x2, config->rect.y + y2), cv::Scalar(0, 0, 255));
		}
		if (report->D1[0].size() > 2 && report->D1[1].size() > 2) {
			int x1 = report->D1[0][1].x, x2 = report->D1[0][report->D1[0].size() - 2].x;
			int y1 = report->D1[0][1].y, y2 = report->D1[0][report->D1[0].size() - 2].y;
			cv::line(img, cv::Point(config->rect.x + x1, config->rect.y + y1), cv::Point(config->rect.x + x2, config->rect.y + y2), cv::Scalar(0, 255, 0));
			x1 = report->D1[1][1].x, x2 = report->D1[1][report->D1[1].size() - 2].x;
			y1 = report->D1[1][1].y, y2 = report->D1[1][report->D1[1].size() - 2].y;
			cv::line(img, cv::Point(config->rect.x + x1, config->rect.y + y1), cv::Point(config->rect.x + x2, config->rect.y + y2), cv::Scalar(0, 255, 0));
		}
		/*for (const auto& point : report->D[1]) {
			cv::Point p(point.x + config->rect.x, point.y + config->rect.y);
			cv::circle(img, p, 2, cv::Scalar(0, 0, 255), -1, 8, 0);
		}
		for (const auto& point : report->D1[1]) {
			cv::Point p(point.x + config->rect.x, point.y + config->rect.y);
			cv::circle(img, p, 2, cv::Scalar(0, 255, 137), -1, 8, 0);
		}*/
		std::string text = util::Format("d = {0} d1 = {1} p = {2} count = {3}", report->d, report->d1, report->p, report->count);
		cv::putText(img, text, cv::Point(0, 20), cv::FONT_HERSHEY_SIMPLEX, 0.6, cv::Scalar(0, 0, 255), 1, 8);
	}
	
}