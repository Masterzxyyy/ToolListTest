#include <opencv2/highgui.hpp>           // OpenCV高阶GUI模块
#include <iostream>                      // 标准输入输出流
#include <chrono>                        // 计时库
#include <opencv2/core/utils/logger.hpp> // OpenCV日志工具

#include "IThreshold.h"  // 自定义阈值处理类
#include "IDistance.h"   // 自定义距离测量类
#include "IDiameter.h"   // 自定义直径测量类
#include "ICircle.h"     // 自定义圆检测类
#include "IThread.h"     // 自定义螺纹检测类

// 测试距离测量功能
void test_distance() {
    cv::Mat img = cv::imread("D:\\项目资料\\项目资料\\项目资料\\数据\\规格测量\\样本原图\\sample_56.jpg");  // 读取图像
    if (img.empty())
    {
        return ;  // 如果图像为空，退出函数
    }
    cv::Mat dst;
    IThreshold filter;  // 创建阈值处理对象
    filter.config->rect = cv::Rect(0, 0, img.cols, img.rows);  // 设置处理区域为整张图
    filter.apply(img, dst);  // 对图像进行阈值处理
    IDistanceConfig dconfig;
    IDistance dis;  // 创建距离测量对象
    dis.config->rect = cv::Rect(400, 500, 500, 100);  // 设置测量区域

    auto start = std::chrono::system_clock::now();  // 开始计时
    dis.apply(dst, dst);  // 进行距离测量
    auto end = std::chrono::system_clock::now();    // 结束计时
    auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);  // 计算耗时
    std::cout << "花费了" << double(duration.count()) << "us" << std::endl;  // 输出耗时

    std::cout << dis.report->value << std::endl;  // 输出测量结果
    dis.paint(dst);  // 在图像上绘制测量结果
    cv::imshow("threshold", dst);  // 显示结果图像
}

// 测试圆形检测功能
void test_circle()
{
    cv::Mat img = cv::imread("D:\\项目资料\\项目资料\\项目资料\\数据\\规格测量\\样本原图\\sample_45.jpg");  // 读取图像
    if (img.empty())
    {
        return ;  // 如果图像为空，退出函数
    }
    cv::Mat dst;
    IThreshold thres;  // 创建阈值处理对象
    thres.config->rect = cv::Rect(0, 0, img.cols, img.rows);  // 设置处理区域为整张图
    //thres.config->type = cv::ThresholdTypes::THRESH_BINARY_INV;  // 反色处理（已注释）
    thres.apply(img, dst);  // 对图像进行阈值处理

    // 以下为直径测量的代码，已注释
    //IDiameter* dia = new IDiameter;
    //dia->config->rect = cv::Rect(0, 0, img.cols, img.rows);
    //dia->apply(dst, dst);
    //dia->paint(dst);

    ICircle* filter = new ICircle;  // 创建圆检测对象
    filter->config->rect = cv::Rect(0, 0, img.cols, img.rows);  // 设置检测区域

    auto start = std::chrono::system_clock::now();  // 开始计时
    //cv::cvtColor(dst, dst, cv::COLOR_BGR2GRAY);  // 转换为灰度图（已注释）
    filter->apply(dst, dst);  // 进行圆检测
    auto end = std::chrono::system_clock::now();    // 结束计时
    auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);  // 计算耗时
    std::cout << "花费了" << double(duration.count()) << "us" << std::endl;  // 输出耗时
    filter->paint(dst);  // 在图像上绘制检测结果
    cv::imshow("diameter", dst);  // 显示结果图像
}

// 测试螺纹检测功能
void test_thread() {
    cv::Mat img = cv::imread("D:\\项目资料\\项目资料\\项目资料\\数据\\规格测量\\样本原图\\sample_4.jpg");  // 读取图像
    if (img.empty())
    {
        return;  // 如果图像为空，退出函数
    }
    cv::Mat dst;
    IThreshold thres;  // 创建阈值处理对象
    thres.config->rect = cv::Rect(480, 50, 300, 600);  // 设置处理区域
    //thres.config->type = cv::ThresholdTypes::THRESH_BINARY_INV;  // 反色处理（已注释）
    thres.apply(img, dst);  // 对图像进行阈值处理
    IThread* thread = new IThread;  // 创建螺纹检测对象
    thread->config->rect = cv::Rect(480, 50, 300, 600);  // 设置检测区域
    auto start = std::chrono::system_clock::now();  // 开始计时
    thread->apply(dst, dst);  // 进行螺纹检测
    auto end = std::chrono::system_clock::now();    // 结束计时
    auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);  // 计算耗时
    std::cout << "花费了" << double(duration.count()) << "us" << std::endl;  // 输出耗时
    thread->paint(dst);  // 在图像上绘制检测结果
    delete thread;  // 释放内存

}

// 主函数入口
int main() {

    cv::utils::logging::setLogLevel(cv::utils::logging::LOG_LEVEL_SILENT);  // 设置日志级别为静默
    //test_circle();  // 调用圆检测测试函数（已注释）
    test_distance();   

    cv::waitKey();  // 等待键盘输入，防止窗口立即关闭
}
