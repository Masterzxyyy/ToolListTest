#include "IRectangle.h"
#include "utils.h"

void IRectangle::apply(cv::Mat& src, cv::Mat& dst) {
    if (!config) {
        throw "missing config error in " __FUNCTION__;
        return;
    }

    cv::Mat image_roi = src(config->rect);
    cv::cvtColor(image_roi, image_roi, cv::COLOR_BGR2GRAY);

    if (config->color == FindColor::BLACK) {
        cv::bitwise_not(image_roi, image_roi);
    }

    // 查找外轮廓
    std::vector<std::vector<cv::Point>> contours;
    std::vector<cv::Vec4i> hierarchy;
    cv::findContours(image_roi, contours, hierarchy, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);

    // 查找四边形
    for (const auto& contour : contours) {
        std::vector<cv::Point> approx;
        cv::approxPolyDP(contour, approx, cv::arcLength(contour, true) * 0.02, true);

        if (approx.size() == 4 && cv::isContourConvex(approx)) {  // 判断是否为四边形
            report->vertices = approx;
            report->bounding_box = cv::boundingRect(approx);  // 计算外接矩形
            break;  // 假设只检测一个四边形
        }
    }

    dst = src.clone();  // 将源图像拷贝到目标图像
}

void IRectangle::paint(cv::Mat& img) {
    if (!report) {
        throw "missing report error in " __FUNCTION__;
        return;
    }

    // 绘制四边形轮廓，使用红色
    const auto& vertices = report->vertices;
    if (vertices.size() == 4) {
        for (size_t i = 0; i < 4; i++) {
            cv::line(img, vertices[i], vertices[(i + 1) % 4], cv::Scalar(0, 0, 255), 2);  // 红色
        }
    }

    // 绘制外接矩形，使用蓝色
    cv::rectangle(img, report->bounding_box, cv::Scalar(255, 0, 0), 2);  // 蓝色
}



