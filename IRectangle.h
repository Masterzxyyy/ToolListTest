#pragma once
#include "IFilter.h"

struct IRectangleConfig : public IConfig {
    FindColor color = FindColor::BLACK;
};

struct IRectangleReport {
    std::vector<cv::Point> vertices;  // 四边形的顶点
    cv::Rect bounding_box;            // 外接矩形
};

class IRectangle : public IFilter {
public:
    IRectangle() {
        config.reset(new IRectangleConfig);
        report.reset(new IRectangleReport);
    }

    IRectangle(const IRectangle& T) : config(T.config) {
        report.reset(new IRectangleReport);
    }

    void apply(cv::Mat& src, cv::Mat& dst);
    void paint(cv::Mat& img);

public:
    std::shared_ptr<IRectangleConfig> config = nullptr;
    std::shared_ptr<IRectangleReport> report = nullptr;
};

