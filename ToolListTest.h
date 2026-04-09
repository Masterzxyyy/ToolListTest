#pragma once
#include <QDateTime>
#include <QtWidgets/QWidget>
#include <unordered_map>
#include "ui_ToolListTest.h"
#include "ToolItem.h"
#include "SelectToolWidget.h"
#include <QFileDialog>
#include <opencv2/core/core.hpp>
#include <opencv2/highgui/highgui.hpp>
#include <opencv2/opencv.hpp>
#include <opencv2/imgproc/imgproc.hpp>
#include <QLabel>
#include <QMessageBox>
#include <iostream>                      // 标准输入输出流
#include <chrono>                        // 计时库
#include <opencv2/core/utils/logger.hpp> // OpenCV日志工具
#include "IThreshold.h"  // 自定义阈值处理类
#include "IDistance.h"   // 自定义距离测量类
#include "IDiameter.h"   // 自定义直径测量类
#include "ICircle.h"     // 自定义圆检测类
#include "IThread.h"     // 自定义螺纹检测类
#include "ImageLabel.h"
#include <QMouseEvent>
#include <QMessageBox>
#include "yolov5_screw.h"
#include"unet_screw.h"
#include "DynamicModelDetector.h"
#include <QKeyEvent>  // 添加键盘事件头文件

class ToolListTest : public QWidget
{
    Q_OBJECT
public:
signals:
    void clearSelectSignal();

public:
    ToolListTest(QWidget *parent = nullptr);
    ~ToolListTest();

    void addToolItem(ToolItem* toolitem);
    void deleteToolItem(ToolItem* toolitem);
    void chuli(QString name);
    void display_MatInQT(QLabel* label, cv::Mat mat);	// MAT对象 QT显示
    QImage MatToQImage(const cv::Mat& mat);				// MAT类型 转 QImage类型
    void showMessageInTextEdit(const std::string& message);
    
    // 新增：按钮状态管理函数
    void disableButton(QPushButton* button);
    void enableButton(QPushButton* button);
    void resetAllButtons();

    //图像处理
    void picturehuanyuan();
    void picturehuidu();
    void picturemid();
    void picturejun();
    void picturetwo();
    void picturebian();
    // 新增图像处理功能
    void pictureGaussianBlur();    // 高斯模糊
    void pictureSharpen();         // 图像锐化
    void pictureHistogramEqual();  // 直方图均衡化
    void pictureAdaptiveThreshold(); // 自适应阈值处理
    void pictureMorphology();      // 形态学操作

    //规格测量
    void testDistanceSlot();
    void testCircleSlot();
    void testThreadSlot();
    void testsibianxingSlot();
    void testliubianxingSlot();
    void testbaizhengSlot();
    // 新增规格测量功能
    void testAngleSlot();          // 角度测量
    void testAreaSlot();           // 面积测量
    void testPerimeterSlot();      // 周长测量
    void testParallelSlot();       // 平行度测量
    void testConcentricitySlot();  // 同心度测量
    void detectContours();
    void processImage();


    //ROI区域
    void testROISlot();
    
    //模型预测
    void Yolo();
    void Unet();

    void Login();

    void writeLog(const QString& operation, bool success, const QString& username, const QString& extra);

protected:
    void keyPressEvent(QKeyEvent *event) override;  // 添加键盘事件处理函数声明

public slots:
    void on_pb_additem_clicked();
    void on_pb_deleteitem_clicked();
    void selectToolItemSolt(ToolItem* p_toolitem);
    void openpictureslot();
    void savepictureslot();
    void clearsolt();
    void onItemStateChanged(QString name, bool state);  // 槽函数，用于处理状态变化
    void onMouseClick(QPoint point);
    void onTabChanged(int index);
    void onRunAllTools();  // 新增：一键运行所有工具的槽函数
    // 新增：上一张/下一张图片的槽函数
    void onPreviousImage();
    void onNextImage();
    // 新增：加载图片的辅助函数
    void loadImage(const QString& imagePath);

private:
    Ui::ToolListTestClass ui;
    ToolItem* p_curTool = nullptr;
    std::unordered_map<ToolItem*, QListWidgetItem*> tool_list_map;  // 映射ToolItem和QListWidgetItem的关系方便查找
    std::vector<std::pair<std::string, IItem*>> toolitemmap;
    SelectToolWidget* select_widget = nullptr;
    QString filename;
    cv::Mat image;
    cv::Mat image_1;
    cv::Mat gray;
    cv::Mat mid;
    cv::Mat two;
    cv::Mat bianyuan;
    cv::Mat croppedImage;
    cv::Mat yolopicture;
    cv::Mat unetpicture;
    // 新增：文件夹图片浏览相关变量
    QStringList imageFileList;  // 存储文件夹中所有图片文件的路径
    int currentImageIndex;      // 当前显示的图片索引
    QString currentFolderPath;  // 当前打开的文件夹路径

    // 成员变量
    bool selectingROI = false;
    QPoint roiStart;
    QPoint roiEnd;
    YOLOv5ORTDetector yolov5_test;
    UnetORTDetector unet_test;
    DynamicModelDetector dynamicModel;  // 新增：动态模型检测器
    IThread* thread;
    std::string text1;
    std::string text2;

    // 测量功能相关的成员变量
    bool isMeasuring = false;           // 是否正在测量
    int measureStep = 0;                // 测量步骤
    std::vector<cv::Point> measurePoints;  // 存储测量点
    std::vector<cv::Point> linePoints;     // 存储线段点
    std::vector<cv::Vec3f> circles;        // 存储圆的信息
    cv::Mat displayImage;                 // 用于显示的图像
    std::string currentMeasureType;       // 当前测量类型

    // 新增：一键运行相关的成员变量
    std::vector<std::string> selectedTools;  // 存储选中的工具
    bool isRunning = false;                 // 是否正在运行
    void executeTool(const std::string& toolName);  // 执行单个工具的函数
    void updateResults(const std::string& result);  // 更新结果显示的函数

    // 静态用户名密码
    static const QString correctUsername;
    static const QString correctPassword;
    
    // 当前登录用户名
    QString currentUsername;

    // 新增：自定义配置相关变量
    struct CustomConfig {
        QString name;                    // 配置名称
        QStringList selectedTools;       // 选中的工具列表
        QDateTime createTime;            // 创建时间
    };
    
    // 存储自定义配置的映射
    std::map<QPushButton*, CustomConfig> customConfigs;
    
    // 可用的自定义按钮列表
    QList<QPushButton*> availableCustomButtons;
    
    // 新增：自定义配置相关函数
    void initializeCustomButtons();
    void saveCustomConfig(const QString& name, const QStringList& tools);
    void loadCustomConfig(QPushButton* button);
    void updateCustomButton(QPushButton* button, const QString& name);
    QPushButton* getNextAvailableButton();
    void executeCustomConfig(const QStringList& tools);

    // 新增：模型部署相关变量和函数
    QString modelPath_201;  // 存储模型201的路径
    QString modelPath_202;  // 存储模型202的路径
    QString modelPath_203;  // 存储模型203的路径
    QString modelPath_204;  // 存储模型204的路径
    
    void deployNewModel();  // 部署新模型的函数
    void initializeModelUI();  // 初始化模型UI的函数
    bool isModelNameExists(const QString& modelName);  // 检查模型名称是否已存在
    int findEmptyLabelIndex();  // 查找空的label索引
    void enableModelButton(int index);  // 启用对应的模型按钮
    
    // 新增：模型运行槽函数
    void runModel_201();
    void runModel_202();
    void runModel_203();
    void runModel_204();
    
    // 新增：删除模型函数
    void deleteModel();

};
