#include "ToolListTest.h"
#include "IThread.h"     // 自定义螺纹检测类
#include <QListWidget>
#include <QDebug>
#include <QDateTime>
#include <QInputDialog>
#include <QLineEdit>
#include <QFile>
#include <QTextStream>
#include <QFileDialog>

// 设置字符集为utf-8
#pragma execution_character_set("utf-8")
const QString ToolListTest::correctUsername = "1";
const QString ToolListTest::correctPassword = "1";
// 构造函数，初始化ToolListTest类
ToolListTest::ToolListTest(QWidget *parent)
    : QWidget(parent)
{
    ui.setupUi(this);  // 设置UI

    // 设置窗口标题和图标
    this->setWindowTitle("图像测量工具");
    this->setWindowIcon(QIcon(":/ToolListTest/icon.png"));  // 如果有图标的话

    // 设置整体样式
    this->setStyleSheet(R"(
        QWidget {
            font-family: "Microsoft YaHei";
            font-size: 13px;
            background: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #f8fafc, stop:1 #e8ecf3);
        }
        QPushButton {
            background-color: #2196F3;
            color: white;
            border: none;
            border-radius: 8px;
            padding: 7px 18px;
            min-height: 28px;
            font-size: 14px;
        }
        QPushButton:hover {
            background-color: #1976D2;
        }
        QPushButton:pressed {
            background-color: #1565C0;
        }
        QLineEdit, QTextEdit {
            border: 1px solid #BDBDBD;
            border-radius: 6px;
            background: #fff;
            padding: 6px;
        }
        QTabWidget::pane {
            border: 1px solid #BDBDBD;
            border-radius: 8px;
            background: #f5f7fa;
        }
        QTabBar::tab {
            background: #e3eaf2;
            padding: 8px 20px;
            border-top-left-radius: 8px;
            border-top-right-radius: 8px;
            margin-right: 2px;
            font-size: 14px;
        }
        QTabBar::tab:selected {
            background: #2196F3;
            color: white;
        }
        QListWidget, QTableWidget, QGroupBox {
            border: 1px solid #BDBDBD;
            border-radius: 8px;
            background: #fff;
        }
        QCheckBox, QRadioButton {
    spacing: 8px;
    font-size: 13px;
}
QCheckBox::indicator, QRadioButton::indicator {
    width: 20px;
    height: 20px;
    border-radius: 10px;
    border: 2px solid #BDBDBD;
    background: #f5f7fa;
    margin: 0 4px 0 4px;
}
QCheckBox::indicator:checked, QRadioButton::indicator:checked {
    background: #2196F3;
    border: 2px solid #2196F3;
}
QCheckBox::indicator:unchecked:hover, QRadioButton::indicator:unchecked:hover {
    border: 2px solid #2196F3;
    background: #e3eaf2;
}
        QProgressBar {
            border: 1px solid #BDBDBD;
            border-radius: 8px;
            background: #e3eaf2;
            height: 16px;
            text-align: center;
        }
        QProgressBar::chunk {
            background: qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #42a5f5, stop:1 #1976D2);
            border-radius: 8px;
        }
        QLabel#label_loadpicture {
            border: 2px solid #BDBDBD;
            border-radius: 8px;
            background: #f5f7fa;
        }
    )");

    ui.stackedWidget_2->setCurrentIndex(1);
     // 默认图片
    ui.label_12->setPixmap(QPixmap("C:\\Users\\masterzxyyy\\Desktop\\ToolListTest_pictures\\lingjian.png"));
    ui.label_12->setScaledContents(true); // 自动缩放以适应 QLabel

    // 设置图片显示区域的样式
    ui.label_loadpicture->setStyleSheet(R"(
        QLabel {
            background-color: #F5F5F5;
            border: 1px solid #BDBDBD;
            border-radius: 4px;
        }
    )");

    // 设置工具列表的样式
    ui.list_tool->setStyleSheet(R"(
        QListWidget {
            background-color: white;
            border: 1px solid #BDBDBD;
            border-radius: 4px;
        }
        QListWidget::item {
            padding: 8px;
            border-bottom: 1px solid #E0E0E0;
        }
        QListWidget::item:selected {
            background-color: #2196F3;
            color: white;
        }
    )");

    // 设置文本编辑框的样式
    ui.textEdit->setStyleSheet(R"(
        QTextEdit {
            background-color: white;
            border: 1px solid #BDBDBD;
            border-radius: 4px;
            padding: 5px;
        }
    )");

    ui.textEdit_2->setStyleSheet(R"(
        QTextEdit {
            background-color: white;
            border: 1px solid #BDBDBD;
            border-radius: 4px;
            padding: 5px;
        }
    )");

    connect(ui.pushButton_6, &QPushButton::clicked, this, &ToolListTest::Login);
    connect(ui.pushButton_10, &QPushButton::clicked, this, [=]() {
        ui.stackedWidget_2->setCurrentIndex(1);
        ui.lineEdit->clear();
        ui.lineEdit_2->clear();
        });
    connect(ui.tabWidget_2, &QTabWidget::currentChanged, this, &ToolListTest::onTabChanged);

    // 新增：连接上一张/下一张图片按钮的信号和槽
    connect(ui.pushButton_8, &QPushButton::clicked, this, &ToolListTest::onPreviousImage);
    connect(ui.pushButton_9, &QPushButton::clicked, this, &ToolListTest::onNextImage);

    // 新增：连接一键运行按钮的信号和槽
    connect(ui.pushButton_28, &QPushButton::clicked, this, &ToolListTest::onRunAllTools);

    // 新增：连接部署新模型按钮的信号和槽
    connect(ui.pushButton_205, &QPushButton::clicked, this, &ToolListTest::deployNewModel);

    // 新增：连接删除模型按钮的信号和槽
    connect(ui.pushButton_206, &QPushButton::clicked, this, &ToolListTest::deleteModel);

    // 新增：连接模型运行按钮的信号和槽
    connect(ui.pushButton_201, &QPushButton::clicked, this, &ToolListTest::runModel_201);
    connect(ui.pushButton_202, &QPushButton::clicked, this, &ToolListTest::runModel_202);
    connect(ui.pushButton_203, &QPushButton::clicked, this, &ToolListTest::runModel_203);
    connect(ui.pushButton_204, &QPushButton::clicked, this, &ToolListTest::runModel_204);

    // 初始化模型UI
    initializeModelUI();

    // 设置list_tool的显示模式为自动调整大小
    ui.list_tool->setResizeMode(QListView::Adjust);
    // 设置list_tool的视图模式为图标模式
    ui.list_tool->setViewMode(QListView::IconMode);

    ui.textEdit->setStyleSheet("background: transparent; border: none;");  // 设置背景为透明且无边框
    ui.textEdit->setFrameStyle(QFrame::NoFrame);
    ui.stackedWidget->setCurrentIndex(0);

    ui.textEdit_2->setReadOnly(true);
    ui.textEdit_2->setStyleSheet("background: transparent;");  // 设置背景为透明
    ui.textEdit_2->setFrameStyle(QFrame::NoFrame);
    // 在构造函数中替换 QLabel
    //ui.label_loadpicture = new ImageLabel(this);

    connect(ui.openpicture, &QPushButton::clicked, this, &ToolListTest::openpictureslot);//加载图片
    connect(ui.pushButton_11, &QPushButton::clicked, this, &ToolListTest::savepictureslot);
    connect(ui.clearbutton, &QPushButton::clicked, this, &ToolListTest::clearsolt);//清除items

    //图像处理
    connect(ui.pushButton, &QPushButton::clicked, this, &ToolListTest::picturehuanyuan);
    connect(ui.pushButton_2, &QPushButton::clicked, this, &ToolListTest::picturehuidu);
    connect(ui.pushButton_3, &QPushButton::clicked, this, &ToolListTest::picturemid);
    connect(ui.pushButton_4, &QPushButton::clicked, this, &ToolListTest::picturetwo);
    connect(ui.pushButton_5, &QPushButton::clicked, this, &ToolListTest::picturebian);
    connect(ui.pushButton_14, &QPushButton::clicked, this, &ToolListTest::picturejun);
    connect(ui.pushButton_36, &QPushButton::clicked, this, &ToolListTest::pictureGaussianBlur);
    connect(ui.pushButton_37, &QPushButton::clicked, this, &ToolListTest::pictureSharpen);
    connect(ui.pushButton_38, &QPushButton::clicked, this, &ToolListTest::pictureHistogramEqual);
    connect(ui.pushButton_43, &QPushButton::clicked, this, &ToolListTest::pictureAdaptiveThreshold);
    connect(ui.pushButton_44, &QPushButton::clicked, this, &ToolListTest::pictureMorphology);

    //规格测量
    connect(ui.pushButton_23, &QPushButton::clicked, this, &ToolListTest::picturehuanyuan);
    connect(ui.pushButton_21, &QPushButton::clicked, this, &ToolListTest::testDistanceSlot);
    connect(ui.pushButton_22, &QPushButton::clicked, this, &ToolListTest::testCircleSlot);
    connect(ui.pushButton_31, &QPushButton::clicked, this, &ToolListTest::testThreadSlot);
    connect(ui.pushButton_32, &QPushButton::clicked, this, &ToolListTest::testsibianxingSlot);
    connect(ui.pushButton_33, &QPushButton::clicked, this, &ToolListTest::testliubianxingSlot);
    connect(ui.pushButton_34, &QPushButton::clicked, this, &ToolListTest::testbaizhengSlot);
    
    // 新增测量功能按钮连接
    connect(ui.pushButton_46, &QPushButton::clicked, this, &ToolListTest::testAngleSlot);
    connect(ui.pushButton_49, &QPushButton::clicked, this, &ToolListTest::testAreaSlot);
    connect(ui.pushButton_50, &QPushButton::clicked, this, &ToolListTest::testPerimeterSlot);
    connect(ui.pushButton_51, &QPushButton::clicked, this, &ToolListTest::testParallelSlot);
    connect(ui.pushButton_53, &QPushButton::clicked, this, &ToolListTest::testConcentricitySlot);

    //ROI区域框选
    connect(ui.pushButton_24, &QPushButton::clicked, this, &ToolListTest::picturehuanyuan);
    connect(ui.pushButton_29, &QPushButton::clicked, this, &ToolListTest::testROISlot);
   
    //模型预测
    connect(ui.pushButton_25, &QPushButton::clicked, this, &ToolListTest::picturehuanyuan);
    connect(ui.pushButton_26, &QPushButton::clicked, this, &ToolListTest::Yolo);
    connect(ui.pushButton_27, &QPushButton::clicked, this, &ToolListTest::Unet);

    connect(ui.pushButton_52, &QPushButton::clicked, this, &ToolListTest::picturehuanyuan);

    // 初始化自定义按钮
    initializeCustomButtons();
    
    // 连接自定义配置按钮的信号
    connect(ui.pushButton_35, &QPushButton::clicked, this, [this]() {
        // 获取当前选中的工具
        QStringList selectedTools;
        if (ui.checkBox->isChecked()) selectedTools.push_back("获取灰度图");
        if (ui.checkBox_5->isChecked()) selectedTools.push_back("中值滤波");
        if (ui.checkBox_2->isChecked()) selectedTools.push_back("二值化");
        if (ui.checkBox_3->isChecked()) selectedTools.push_back("边缘检测");
        if (ui.checkBox_4->isChecked()) selectedTools.push_back("距离测量");
        if (ui.checkBox_6->isChecked()) selectedTools.push_back("圆形检测");
        if (ui.checkBox_7->isChecked()) selectedTools.push_back("螺纹检测");
        if (ui.checkBox_8->isChecked()) selectedTools.push_back("四边形检测");
        if (ui.checkBox_13->isChecked()) selectedTools.push_back("六边形检测");
        if (ui.checkBox_14->isChecked()) selectedTools.push_back("摆正图像");
        if (ui.radioButton->isChecked()) selectedTools.push_back("缺陷检测");
        if (ui.radioButton_2->isChecked()) selectedTools.push_back("裂纹检测");
        if (ui.radioButton_3->isChecked()) selectedTools.push_back("划痕检测");
        if (ui.radioButton_4->isChecked()) selectedTools.push_back("气泡检测");

        if (selectedTools.isEmpty()) {
            QMessageBox::warning(this, "警告", "请先选择要执行的功能！");
            return;
        }

        // 弹出对话框让用户输入配置名称
        bool ok;
        QString configName = QInputDialog::getText(this, "自定义配置",
            "请输入配置名称：", QLineEdit::Normal, "", &ok);
        
        if (ok && !configName.isEmpty()) {
            saveCustomConfig(configName, selectedTools);
        }
    });

    // 图像处理按钮提示
    ui.pushButton->setToolTip("还原为原始图片");
    ui.pushButton_2->setToolTip("将图片转换为灰度图");
    ui.pushButton_3->setToolTip("对图片进行中值滤波降噪");
    ui.pushButton_4->setToolTip("将图片转换为黑白二值图");
    ui.pushButton_5->setToolTip("检测图片边缘");
    ui.pushButton_36->setToolTip("对图片进行高斯模糊处理");
    ui.pushButton_37->setToolTip("增强图片边缘和细节");
    ui.pushButton_38->setToolTip("增强图片对比度");
    ui.pushButton_43->setToolTip("自适应方式进行二值化");
    ui.pushButton_44->setToolTip("进行腐蚀、膨胀等形态学操作");

    // 规格测量按钮提示
    ui.pushButton_21->setToolTip("测量图片中两点间距离");
    ui.pushButton_22->setToolTip("检测图片中的圆形");
    ui.pushButton_31->setToolTip("检测图片中的螺纹");
    ui.pushButton_32->setToolTip("检测图片中的四边形");
    ui.pushButton_33->setToolTip("检测图片中的六边形");
    ui.pushButton_34->setToolTip("将图片自动摆正");

    // 新增测量功能按钮提示
    ui.pushButton_46->setToolTip("测量图片中两线夹角");
    ui.pushButton_49->setToolTip("测量选定区域的面积");
    ui.pushButton_50->setToolTip("测量选定区域的周长");
    ui.pushButton_51->setToolTip("测量两线段的平行度");
    ui.pushButton_53->setToolTip("测量两个圆的同心度");

    // ROI区域框选按钮提示
    ui.pushButton_29->setToolTip("框选图片中的感兴趣区域");

    // 模型预测按钮提示
    ui.pushButton_26->setToolTip("使用模型检测图片中的缺陷");
    ui.pushButton_27->setToolTip("使用模型检测图片中的裂纹");
}

void ToolListTest::initializeCustomButtons()
{
    // 初始化可用的自定义按钮列表
    availableCustomButtons = {
        ui.pushButton_20,
        ui.pushButton_7,
        ui.pushButton_12,
        ui.pushButton_13,
        ui.pushButton_19
    };

    // 为每个按钮连接点击事件
    for (QPushButton* button : availableCustomButtons) {
        connect(button, &QPushButton::clicked, this, [this, button]() {
            loadCustomConfig(button);
        });
    }
}

void ToolListTest::saveCustomConfig(const QString& name, const QStringList& tools)
{
    QPushButton* button = getNextAvailableButton();
    if (!button) {
        QMessageBox::warning(this, "警告", "所有自定义按钮都已被使用！");
        return;
    }

    // 创建新的配置
    CustomConfig config;
    config.name = name;
    config.selectedTools = tools;
    config.createTime = QDateTime::currentDateTime();

    // 保存配置
    customConfigs[button] = config;

    // 更新按钮显示
    updateCustomButton(button, name);

    QMessageBox::information(this, "成功", "自定义配置已保存！");
}

void ToolListTest::loadCustomConfig(QPushButton* button)
{
    auto it = customConfigs.find(button);
    if (it != customConfigs.end()) {
        executeCustomConfig(it->second.selectedTools);
    }
}

void ToolListTest::updateCustomButton(QPushButton* button, const QString& name)
{
    button->setText(name);
    button->setStyleSheet(R"(
        QPushButton {
            background-color: #2196F3;
            color: white;
            border: none;
            padding: 5px 15px;
            border-radius: 4px;
            min-height: 25px;
        }
        QPushButton:hover {
            background-color: #1976D2;
        }
        QPushButton:pressed {
            background-color: #0D47A1;
        }
    )");
}

QPushButton* ToolListTest::getNextAvailableButton()
{
    // 首先检查是否有未使用的按钮
    for (QPushButton* button : availableCustomButtons) {
        if (customConfigs.find(button) == customConfigs.end()) {
            return button;
        }
    }

    // 如果所有按钮都被使用，找到最早创建的配置
    QPushButton* oldestButton = nullptr;
    QDateTime oldestTime; // 默认无效

    for (const auto& pair : customConfigs) {
        if (!oldestTime.isValid() || pair.second.createTime < oldestTime) {
            oldestTime = pair.second.createTime;
            oldestButton = pair.first;
        }
    }

    return oldestButton;
}

void ToolListTest::executeCustomConfig(const QStringList& tools)
{
    if (image.empty()) {
        QMessageBox::warning(this, "警告", "请先加载图片！");
        return;
    }

    if (isRunning) {
        QMessageBox::warning(this, "警告", "正在执行中，请等待当前操作完成！");
        return;
    }

    isRunning = true;
    std::string results;
    
    for (const auto& toolName : tools) {
        try {
            executeTool(toolName.toStdString());
            results += "功能 " + toolName.toStdString() + " 执行完成\n";
        } catch (const std::exception& e) {
            results += "功能 " + toolName.toStdString() + " 执行异常\n";
        } catch (...) {
            results += "功能 " + toolName.toStdString() + " 执行发生未知异常\n";
        }
    }

    display_MatInQT(ui.label_loadpicture, image);
    updateResults(results);
    isRunning = false;
}

void ToolListTest::onTabChanged(int index) {
    if (index == 1) {
        ui.stackedWidget->setCurrentIndex(9);
    }
    else if (index == 0) {
        ui.stackedWidget->setCurrentIndex(0);
        ui.textEdit_2->clear();
    }
}

void ToolListTest::Login()
{
    QString username = ui.lineEdit->text();
    QString password = ui.lineEdit_2->text();

    if (username == correctUsername && password == correctPassword) {
        currentUsername = username;
        ui.stackedWidget_2->setCurrentIndex(0);
        ui.tabWidget_2->setCurrentIndex(0);
        ui.stackedWidget->setCurrentIndex(0);
        writeLog("登录", true, currentUsername, "");
    }
    else {
        writeLog("登录", false, username, "用户名或密码错误");
        QMessageBox::warning(this, "登录失败", "用户名或密码错误！");
    }
}

void ToolListTest::clearsolt()
{
    ui.stackedWidget->setCurrentIndex(0);
    ui.list_tool->clear();
    toolitemmap.clear();
    writeLog("清除工具列表", true, currentUsername, "");
}

void ToolListTest::onItemStateChanged(QString name, bool state)//槽函数更新stack的索引
{

    if (name == "图像处理" && state) {
        chuli(name);
        ui.stackedWidget->setCurrentIndex(1);
    }
    else if (name == "图像规格测量" && state) {
        chuli(name);
        ui.stackedWidget->setCurrentIndex(2);
    }
    else if (name == "ROI区域" && state) {
        chuli(name);
        ui.stackedWidget->setCurrentIndex(3);
    }
    else if (name == "使用模型预测" && state) {
        chuli(name);
        ui.stackedWidget->setCurrentIndex(4);
    }
    else if (name == "齿轮" && state) {
        chuli(name);
        ui.stackedWidget->setCurrentIndex(5);
    }
    else if (name == "定位夹具" && state) {
        chuli(name);
        ui.stackedWidget->setCurrentIndex(6);
    }
    else if (name == "堵孔" && state) {
        chuli(name);
        ui.stackedWidget->setCurrentIndex(7);
    }
    else if (name == "角度" && state) {
        chuli(name);
        ui.stackedWidget->setCurrentIndex(8);
    }
    else {
        // 处理未匹配的情况
        ui.stackedWidget->setCurrentIndex(0);
    }
}

void ToolListTest::chuli(QString name) {
    ui.list_tool->clear();
    for (auto i : toolitemmap) {
        if (i.first != name.toStdString()) {
            i.second->state = false;
        }
        else {
            i.second->state = true;
        }
    }
    for (auto i : toolitemmap) {
        IItem* item = new IItem(i.first, i.second->state);
        ToolItem* toolitem = new ToolItem(this, item);  // 创建ToolItem
        addToolItem(toolitem);  // 添加ToolItem到列表
        // 连接 toolitem 的 stateChanged 信号到主窗口的槽函数
        connect(toolitem, &ToolItem::stateChanged, this, &ToolListTest::onItemStateChanged);
        // 连接信号和槽，处理ToolItem选择信号
        connect(toolitem, &ToolItem::selectSignal, this, &ToolListTest::selectToolItemSolt);
        // 连接信号和槽，清除选择信号
        connect(this, &ToolListTest::clearSelectSignal, toolitem, &ToolItem::clearSelectSlot);
    }
}


void ToolListTest::openpictureslot() //打开图片
{
    ui.label_loadpicture->clear();
    ui.stackedWidget->setCurrentIndex(0);
    chuli("无");
    
    // 创建文件对话框
    QFileDialog dialog(this);
    dialog.setFileMode(QFileDialog::ExistingFile);
    dialog.setNameFilter(tr("Image Files (*.png *.jpg *.bmp)"));
    
    if (dialog.exec()) {
        QStringList selectedFiles = dialog.selectedFiles();
        if (!selectedFiles.isEmpty()) {
            filename = selectedFiles.first();
            currentFolderPath = QFileInfo(filename).path();
            
            // 获取当前文件夹中的所有图片文件
            QDir dir(currentFolderPath);
            QStringList filters;
            filters << "*.png" << "*.jpg" << "*.bmp";
            imageFileList = dir.entryList(filters, QDir::Files, QDir::Name);
            
            // 设置当前图片索引
            currentImageIndex = imageFileList.indexOf(QFileInfo(filename).fileName());
            
            // 加载图片
            loadImage(filename);
            writeLog("打开图片", true, currentUsername, filename);
        }
    } else {
        writeLog("打开图片", false, currentUsername, "用户取消选择");
    }
}

void ToolListTest::loadImage(const QString& imagePath)
{
    image = cv::imread(imagePath.toLocal8Bit().data());
    if (image.data) {
        // 通过 label 方式显示图片
        display_MatInQT(ui.label_loadpicture, image);
        filename = imagePath;  // 更新当前文件名
    }
    else
    {
        QMessageBox::information(this, tr("提示"), tr("未成功载入图片！"), QMessageBox::Ok);
    }
}

void ToolListTest::onPreviousImage()
{
    if (imageFileList.isEmpty()) {
        QMessageBox::information(this, tr("提示"), tr("请先打开图片！"), QMessageBox::Ok);
        writeLog("上一张图片", false, currentUsername, "请先打开图片");
        return;
    }
    
    // 计算上一张图片的索引
    currentImageIndex = (currentImageIndex - 1 + imageFileList.size()) % imageFileList.size();
    QString previousImagePath = currentFolderPath + "/" + imageFileList[currentImageIndex];
    loadImage(previousImagePath);
    writeLog("上一张图片", true, currentUsername, imageFileList[currentImageIndex]);
}

void ToolListTest::onNextImage()
{
    if (imageFileList.isEmpty()) {
        QMessageBox::information(this, tr("提示"), tr("请先打开图片！"), QMessageBox::Ok);
        return;
    }
    
    // 计算下一张图片的索引
    currentImageIndex = (currentImageIndex + 1) % imageFileList.size();
    QString nextImagePath = currentFolderPath + "/" + imageFileList[currentImageIndex];
    loadImage(nextImagePath);
}

void ToolListTest::savepictureslot() // 保存图片
{
    // 弹出保存对话框，让用户选择保存路径
    QString savePath = QFileDialog::getSaveFileName(this, tr("保存图片"), ".", tr("Image file(*.png *.jpg *.bmp)"));

    // 判断用户是否输入了保存路径
    if (!savePath.isEmpty()) {
        // 检查是否有加载的图片数据
        if (!image.empty()) {
            // 将 cv::Mat 转换为 QImage
            QImage img = MatToQImage(image);

            // 将 QImage 保存为文件
            if (img.save(savePath)) {
                QMessageBox::information(this, tr("提示"), tr("图片保存成功！"), QMessageBox::Ok);
                writeLog("保存图片", true, currentUsername, savePath);
            }
            else {
                QMessageBox::warning(this, tr("错误"), tr("图片保存失败！"), QMessageBox::Ok);
                writeLog("保存图片", false, currentUsername, "保存文件失败");
            }
        }
        else {
            QMessageBox::warning(this, tr("错误"), tr("未找到可保存的图片！"), QMessageBox::Ok);
            writeLog("保存图片", false, currentUsername, "未找到可保存的图片");
        }
    } else {
        writeLog("保存图片", false, currentUsername, "用户取消保存");
    }
}

void ToolListTest::showMessageInTextEdit(const std::string& message)
{
    ui.textEdit_2->clear();
    // 将 std::string 转换为 QString
    QString qMessage = QString::fromStdString(message);

    // 在 textEdit_2 上显示信息
    ui.textEdit_2->setPlainText(qMessage);
}



void ToolListTest::display_MatInQT(QLabel* label, cv::Mat mat)
{
    // 获取 QLabel 的大小
    QSize labelSize = label->size();

    // 将 Mat 转换为 QImage
    QImage img = MatToQImage(mat);

    // 将 QImage 转换为 QPixmap 并按比例缩放，保持图片比例，且平滑转换
    QPixmap pixmap = QPixmap::fromImage(img).scaled(labelSize, Qt::KeepAspectRatio, Qt::SmoothTransformation);

    // 设置 QLabel 显示缩放后的图片
    label->setPixmap(pixmap);

    // 图片居中
    label->setAlignment(Qt::AlignCenter);
}

QImage ToolListTest::MatToQImage(const cv::Mat& mat)
{
    // 如果是单通道图像（8位无符号），则创建一个 8 位索引图像
    if (mat.type() == CV_8UC1)
    {
        QImage image(mat.cols, mat.rows, QImage::Format_Indexed8);
        // 设置颜色表（用于将颜色索引转换为 qRgb 值）
        image.setColorCount(256);
        for (int i = 0; i < 256; i++)
        {
            image.setColor(i, qRgb(i, i, i));
        }
        // 复制输入的 Mat
        uchar* pSrc = mat.data;
        for (int row = 0; row < mat.rows; row++)
        {
            uchar* pDest = image.scanLine(row);
            memcpy(pDest, pSrc, mat.cols);
            pSrc += mat.step;
        }
        return image;
    }
    // 如果是三通道图像（8位无符号），则直接使用 Format_RGB888 格式创建 QImage
    else if (mat.type() == CV_8UC3)
    {
        const uchar* pSrc = (const uchar*)mat.data;
        QImage image(pSrc, mat.cols, mat.rows, (int)mat.step, QImage::Format_RGB888);
        return image.rgbSwapped(); // OpenCV 默认为 BGR，需要交换通道顺序
    }
    // 如果是四通道图像（8位无符号），则直接使用 Format_ARGB32 格式创建 QImage
    else if (mat.type() == CV_8UC4)
    {
        const uchar* pSrc = (const uchar*)mat.data;
        QImage image(pSrc, mat.cols, mat.rows, (int)mat.step, QImage::Format_ARGB32);
        return image.copy();
    }
    else
    {
        // 错误情况，返回一个空 QImage
        return QImage();
    }
}


// 析构函数
ToolListTest::~ToolListTest()
{}

// 添加工具项的方法
void ToolListTest::addToolItem(ToolItem* toolitem) {
    QListWidgetItem* pItem = new QListWidgetItem();  // 创建新的QListWidgetItem
    pItem->setFlags(Qt::ItemIsSelectable);  // 设置项的标志为可选择
    pItem->setSizeHint(QSize(400, 55));  // 设置项的大小提示
    ui.list_tool->addItem(pItem);  // 将项添加到list_tool中
    ui.list_tool->setItemWidget(pItem, toolitem);  // 将toolitem设置为pItem的子部件
    tool_list_map[toolitem] = pItem;  // 将toolitem和pItem的映射存入map
}

// 删除工具项的方法
void ToolListTest::deleteToolItem(ToolItem* toolitem) {
    // 从list_tool中移除与toolitem关联的项
    ui.list_tool->removeItemWidget(tool_list_map[toolitem]);
    delete tool_list_map[toolitem];  // 删除QListWidgetItem，否则会有占位不释放
    tool_list_map.erase(toolitem);  // 从map中移除toolitem
    delete toolitem;  // 删除toolitem
}

// 槽函数：添加项按钮被点击时的处理
void ToolListTest::on_pb_additem_clicked() {//将选择的工具添加到主页面
    if (ui.label_loadpicture->pixmap() == nullptr || ui.label_loadpicture->pixmap()->isNull())
    {
        QMessageBox::information(this, tr("提示"), tr("请先加载图片！"), QMessageBox::Ok);
        writeLog("添加工具项", false, currentUsername, "请先加载图片");
        return;
    }

    ui.list_tool->clear();
    toolitemmap.clear();
    SelectToolWidget* select_widget = new SelectToolWidget();
    connect(select_widget, &SelectToolWidget::selectedItemsChanged, this, [this](const QStringList& items) {
        // 将选中的项添加到 QListWidget 中
        for (const QString& name : items) {
            // 创建一个IItem，设置显示内容
            IItem* item = new IItem( name.toStdString(), false);
            toolitemmap.emplace_back(name.toStdString(), item); // 使用 emplace_back 添加新元素
            ToolItem* toolitem = new ToolItem(this, item);  // 创建ToolItem
            addToolItem(toolitem);  // 添加ToolItem到列表
            // 连接 toolitem 的 stateChanged 信号到主窗口的槽函数
            connect(toolitem, &ToolItem::stateChanged, this, &ToolListTest::onItemStateChanged);
            // 连接信号和槽，处理ToolItem选择信号
            connect(toolitem, &ToolItem::selectSignal, this, &ToolListTest::selectToolItemSolt);
            // 连接信号和槽，清除选择信号
            connect(this, &ToolListTest::clearSelectSignal, toolitem, &ToolItem::clearSelectSlot);
        }
        QString toolsList = items.join(", ");
        writeLog("添加工具项", true, currentUsername, "添加的工具: " + toolsList);
        });
        
    // 显示子窗口
    select_widget->show();
}



// 槽函数：删除项按钮被点击时的处理
void ToolListTest::on_pb_deleteitem_clicked() {
    try {
        // 如果当前工具项为空，则返回
        if (!p_curTool) {
            writeLog("删除工具项", false, currentUsername, "没有选中的工具项");
            return;
        }
        else {
            // 删除工具项
            std::string nameToRemove = p_curTool->Getname(); // 获取要删除的工具项名称
            // 使用 std::remove_if 和 erase 移除指定名称的项
            toolitemmap.erase(
                std::remove_if(toolitemmap.begin(), toolitemmap.end(),
                    [&nameToRemove](const std::pair<std::string, IItem*>& pair) {
                        return pair.first == nameToRemove; // 匹配名称
                    }),
                toolitemmap.end()
                        );
            deleteToolItem(p_curTool);  // 删除当前工具项
            p_curTool = nullptr;  // 重置当前工具项指针
            ui.stackedWidget->setCurrentIndex(0);
        }
    }
    catch (const std::exception& e) {
        // 处理异常
        std::cerr << "捕获到异常: " << e.what() << '\n';
    }
}

// 槽函数：选择工具项
void ToolListTest::selectToolItemSolt(ToolItem* p_toolitem) {
    if (p_curTool != nullptr) {
        emit clearSelectSignal();  // 发射清除选择信号
        p_curTool = nullptr;
    }
    p_toolitem->selectSlot();  // 调用工具项的选择槽函数
    p_curTool = p_toolitem;  // 设置当前工具项指针
}

void ToolListTest::picturehuidu()
{
    try {
        if (ui.label_loadpicture->pixmap() == nullptr || ui.label_loadpicture->pixmap()->isNull())
        {
            QMessageBox::information(this, tr("提示"), tr("未成功载入图片！"), QMessageBox::Ok);
            writeLog("灰度处理", false, currentUsername, "未成功载入图片");
            return;
        }
        else {
            if (image.channels() > 1)
            {
                cvtColor(image, gray, cv::COLOR_RGB2GRAY);
                display_MatInQT(ui.label_loadpicture, gray);
                image = gray.clone();
                disableButton(ui.pushButton_2);  // 禁用灰度处理按钮
            }
        }
        String note = "对检测的图片进行了灰度操作。";
        showMessageInTextEdit(note);
        writeLog("灰度处理", true, currentUsername, "");
    }
    catch (const std::exception& e) {
        QMessageBox::warning(this, "错误", QString("灰度处理失败: %1").arg(e.what()));
        showMessageInTextEdit("灰度处理失败: " + std::string(e.what()));
        writeLog("灰度处理", false, currentUsername, QString::fromLocal8Bit(e.what()));
    }
    catch (...) {
        QMessageBox::warning(this, "错误", "灰度处理发生未知错误");
        showMessageInTextEdit("灰度处理发生未知错误");
        writeLog("灰度处理", false, currentUsername, "未知错误");
    }
}

void ToolListTest::picturehuanyuan()
{
    try {
        if (ui.label_loadpicture->pixmap() == nullptr || ui.label_loadpicture->pixmap()->isNull())
        {
            QMessageBox::information(this, tr("提示"), tr("未成功载入图片！"), QMessageBox::Ok);
            writeLog("图片还原", false, currentUsername, "未成功载入图片");
            return;
        }
        else {
            image = cv::imread(filename.toLocal8Bit().data());
            if (image.data) {
                display_MatInQT(ui.label_loadpicture, image);
                resetAllButtons();
                writeLog("图片还原", true, currentUsername, "");
            }
            else
            {
                QMessageBox::information(this, tr("提示"), tr("无法还原图片！"), QMessageBox::Ok);
                writeLog("图片还原", false, currentUsername, "无法还原图片");
            }
        }
        String note = "已还原待检测图片。";
        showMessageInTextEdit(note);
    }
    catch (const std::exception& e) {
        QMessageBox::warning(this, "错误", QString("图片还原失败: %1").arg(e.what()));
        showMessageInTextEdit("图片还原失败: " + std::string(e.what()));
        writeLog("图片还原", false, currentUsername, QString("还原失败: %1").arg(e.what()));
    }
    catch (...) {
        QMessageBox::warning(this, "错误", "图片还原发生未知错误");
        showMessageInTextEdit("图片还原发生未知错误");
        writeLog("图片还原", false, currentUsername, "发生未知错误");
    }
}

void ToolListTest::picturemid()
{
    try {
        if (ui.label_loadpicture->pixmap() == nullptr || ui.label_loadpicture->pixmap()->isNull())
        {
            QMessageBox::information(this, tr("提示"), tr("未成功载入图片！"), QMessageBox::Ok);
            writeLog("中值滤波", false, currentUsername, "未成功载入图片");
            return;
        }
        else {
            medianBlur(image, mid, 5);
            display_MatInQT(ui.label_loadpicture, mid);
            image = mid.clone();
            disableButton(ui.pushButton_3);  // 禁用中值滤波按钮
        }
        String note = "对检测的图片进行了中值滤波操作。";
        showMessageInTextEdit(note);
        writeLog("中值滤波", true, currentUsername, "");
    }
    catch (const std::exception& e) {
        QMessageBox::warning(this, "错误", QString("中值滤波处理失败: %1").arg(e.what()));
        showMessageInTextEdit("中值滤波处理失败: " + std::string(e.what()));
        writeLog("中值滤波", false, currentUsername, QString::fromLocal8Bit(e.what()));
    }
    catch (...) {
        QMessageBox::warning(this, "错误", "中值滤波处理发生未知错误");
        showMessageInTextEdit("中值滤波处理发生未知错误");
        writeLog("中值滤波", false, currentUsername, "未知错误");
    }
}

void ToolListTest::picturejun()
{
    try {
        if (ui.label_loadpicture->pixmap() == nullptr || ui.label_loadpicture->pixmap()->isNull())
        {
            QMessageBox::information(this, tr("提示"), tr("未成功载入图片！"), QMessageBox::Ok);
            writeLog("均值滤波", false, currentUsername, "未成功载入图片");
            return;
        }
        else {
            medianBlur(image, mid, 5);
            display_MatInQT(ui.label_loadpicture, mid);
            image = mid.clone();
            disableButton(ui.pushButton_14);  // 禁用均值滤波按钮
        }
        String note = "对检测的图片进行了均值滤波操作。";
        showMessageInTextEdit(note);
        writeLog("均值滤波", true, currentUsername, "");
    }
    catch (const std::exception& e) {
        QMessageBox::warning(this, "错误", QString("均值滤波处理失败: %1").arg(e.what()));
        showMessageInTextEdit("均值滤波处理失败: " + std::string(e.what()));
        writeLog("均值滤波", false, currentUsername, QString::fromLocal8Bit(e.what()));
    }
    catch (...) {
        QMessageBox::warning(this, "错误", "均值滤波处理发生未知错误");
        showMessageInTextEdit("均值滤波处理发生未知错误");
        writeLog("均值滤波", false, currentUsername, "未知错误");
    }
}

void ToolListTest::picturetwo()
{
    try {
        if (ui.label_loadpicture->pixmap() == nullptr || ui.label_loadpicture->pixmap()->isNull())
        {
            QMessageBox::information(this, tr("提示"), tr("未成功载入图片！"), QMessageBox::Ok);
            writeLog("二值化处理", false, currentUsername, "未成功载入图片");
            return;
        }
        else
        {
            threshold(image, two, 125, 255, cv::THRESH_BINARY_INV);
            display_MatInQT(ui.label_loadpicture, two);
            image = two.clone();
            disableButton(ui.pushButton_4);  // 禁用二值化按钮
            writeLog("二值化处理", true, currentUsername, "");
        }
        String note = "对检测的图片进行了二值化操作。";
        showMessageInTextEdit(note);
    }
    catch (const std::exception& e) {
        QMessageBox::warning(this, "错误", QString("二值化处理失败: %1").arg(e.what()));
        showMessageInTextEdit("二值化处理失败: " + std::string(e.what()));
        writeLog("二值化处理", false, currentUsername, QString("处理失败: %1").arg(e.what()));
    }
    catch (...) {
        QMessageBox::warning(this, "错误", "二值化处理发生未知错误");
        showMessageInTextEdit("二值化处理发生未知错误");
        writeLog("二值化处理", false, currentUsername, "发生未知错误");
    }
}

void ToolListTest::picturebian()
{
    try {
        if (ui.label_loadpicture->pixmap() == nullptr || ui.label_loadpicture->pixmap()->isNull())
        {
            QMessageBox::information(this, tr("提示"), tr("未成功载入图片！"), QMessageBox::Ok);
            writeLog("边缘检测", false, currentUsername, "未成功载入图片");
            return;
        }
        else
        {
            Canny(image, bianyuan, 150, 100, 3);
            display_MatInQT(ui.label_loadpicture, bianyuan);
            image = bianyuan.clone();
            disableButton(ui.pushButton_5);  // 禁用边缘检测按钮
            writeLog("边缘检测", true, currentUsername, "");
        }
        String note = "对检测的图片进行了边缘检测操作。";
        showMessageInTextEdit(note);
    }
    catch (const std::exception& e) {
        QMessageBox::warning(this, "错误", QString("边缘检测失败: %1").arg(e.what()));
        showMessageInTextEdit("边缘检测失败: " + std::string(e.what()));
        writeLog("边缘检测", false, currentUsername, QString("检测失败: %1").arg(e.what()));
    }
    catch (...) {
        QMessageBox::warning(this, "错误", "边缘检测发生未知错误");
        showMessageInTextEdit("边缘检测发生未知错误");
        writeLog("边缘检测", false, currentUsername, "发生未知错误");
    }
}

void ToolListTest::testDistanceSlot()
{
    // 检查 QLabel 中是否已经加载了图片
    if (ui.label_loadpicture->pixmap() == nullptr || ui.label_loadpicture->pixmap()->isNull())
    {
        QMessageBox::information(this, tr("提示"), tr("未成功载入图片！"), QMessageBox::Ok);
        writeLog("距离测量", false, currentUsername, "未成功载入图片");
        return;
    }

    // 处理 QLabel 中的图像
    if (image.empty())
    {
        QMessageBox::information(this, tr("提示"), tr("图像数据为空！"), QMessageBox::Ok);
        writeLog("距离测量", false, currentUsername, "图像数据为空");
        return;
    }
    try {
        cv::Mat dst;

        // 创建阈值处理对象
        IThreshold filter;
        filter.config->rect = cv::Rect(0, 0, image.cols, image.rows);  // 设置处理区域为整张图
        filter.apply(image, dst);  // 对图像进行阈值处理

        // 创建距离测量对象
        IDistanceConfig dconfig;
        IDistance dis;
        dis.config->rect = cv::Rect(400, 500, 500, 100);  // 设置测量区域

        dis.apply(dst, dst);  // 进行距离测量

        // 在图像上绘制测量结果
        dis.paint(dst);

        // 通过 QLabel 显示处理后的图片
        display_MatInQT(ui.label_loadpicture, dst);

        // 更新图像数据
        image = dst.clone();

        String note = "对检测的图片进行了距离测量的操作。已将直线距离绘制为红线标注在了待测图片上，其中距离为：" + std::to_string(dis.report->value) + "。";
        showMessageInTextEdit(note);
        writeLog("距离测量", true, currentUsername, QString("测量距离: %1").arg(dis.report->value));
    }
    catch (const std::exception& e) {
        // 处理异常
        std::cerr << "捕获到异常: " << e.what() << '\n';
        writeLog("距离测量", false, currentUsername, QString("测量失败: %1").arg(e.what()));
    }
    disableButton(ui.pushButton_21);  // 禁用距离测量按钮
}

void ToolListTest::testCircleSlot()
{
    try {
        if (ui.label_loadpicture->pixmap() == nullptr || ui.label_loadpicture->pixmap()->isNull())
        {
            QMessageBox::information(this, tr("提示"), tr("未成功载入图片！"), QMessageBox::Ok);
            writeLog("圆形检测", false, currentUsername, "未成功载入图片");
            return;
        }

        if (image.empty())
        {
            QMessageBox::information(this, tr("提示"), tr("无法加载图像！"), QMessageBox::Ok);
            writeLog("圆形检测", false, currentUsername, "无法加载图像");
            return;
        }

        cv::Mat dst;
        IThreshold thres;  // 创建阈值处理对象
        thres.config->rect = cv::Rect(0, 0, image.cols, image.rows);  // 设置处理区域为整张图
        thres.apply(image, dst);  // 对图像进行阈值处理

        ICircle* filter = new ICircle;  // 创建圆检测对象
        filter->config->rect = cv::Rect(0, 0, image.cols, image.rows);  // 设置检测区域

        filter->apply(dst, dst);  // 进行圆检测
        filter->paint(dst);  // 在图像上绘制检测结果

        display_MatInQT(ui.label_loadpicture, dst);
        image = dst.clone();

        String note = "对检测的图片进行了圆形检测的操作，已在图像上绘制出了检测结果。";
        showMessageInTextEdit(note);
        writeLog("圆形检测", true, currentUsername, "");
        disableButton(ui.pushButton_22);  // 禁用圆形检测按钮
    }
    catch (const std::exception& e) {
        QMessageBox::warning(this, "错误", QString("圆形检测失败: %1").arg(e.what()));
        showMessageInTextEdit("圆形检测失败: " + std::string(e.what()));
        writeLog("圆形检测", false, currentUsername, QString("检测失败: %1").arg(e.what()));
    }
    catch (...) {
        QMessageBox::warning(this, "错误", "圆形检测发生未知错误");
        showMessageInTextEdit("圆形检测发生未知错误");
        writeLog("圆形检测", false, currentUsername, "发生未知错误");
    }
}

void ToolListTest::testThreadSlot()
{
    try {
        if (ui.label_loadpicture->pixmap() == nullptr || ui.label_loadpicture->pixmap()->isNull())
        {
            QMessageBox::information(this, tr("提示"), tr("未成功载入图片！"), QMessageBox::Ok);
            writeLog("螺纹检测", false, currentUsername, "未成功载入图片");
            return;
        }

        if (image.empty())
        {
            QMessageBox::information(this, tr("提示"), tr("无法加载图像！"), QMessageBox::Ok);
            writeLog("螺纹检测", false, currentUsername, "无法加载图像");
            return;
        }

        cv::Mat dst;
        IThreshold thres;  // 创建阈值处理对象
        thres.config->rect = cv::Rect(480, 50, 300, 600);  // 设置处理区域
        thres.apply(image, dst);  // 对图像进行阈值处理
        thread = new IThread;  // 创建螺纹检测对象
        thread->config->rect = cv::Rect(480, 50, 300, 600);  // 设置检测区域
        thread->apply(dst, dst);  // 进行螺纹检测
        thread->paint(dst);  // 在图像上绘制检测结果

        display_MatInQT(ui.label_loadpicture, dst);
        image = dst.clone();

        String note = "对检测的图片进行了螺纹检测的操作，已在图像上绘制出了检测结果。其中" + thread->text;
        showMessageInTextEdit(note);
        writeLog("螺纹检测", true, currentUsername, QString::fromStdString(thread->text));
        disableButton(ui.pushButton_31);  // 禁用螺纹检测按钮
    }
    catch (const std::exception& e) {
        QMessageBox::warning(this, "错误", QString("螺纹检测失败: %1").arg(e.what()));
        showMessageInTextEdit("螺纹检测失败: " + std::string(e.what()));
        writeLog("螺纹检测", false, currentUsername, QString("检测失败: %1").arg(e.what()));
    }
    catch (...) {
        QMessageBox::warning(this, "错误", "螺纹检测发生未知错误");
        showMessageInTextEdit("螺纹检测发生未知错误");
        writeLog("螺纹检测", false, currentUsername, "发生未知错误");
    }
}

// 使用该类时，可以像这样设置图像
void ToolListTest::testROISlot()
{
    if (ui.label_loadpicture->pixmap() == nullptr || ui.label_loadpicture->pixmap()->isNull())
    {
        QMessageBox::information(this, tr("提示"), tr("未成功载入图片！"), QMessageBox::Ok);
        writeLog("ROI区域选择", false, currentUsername, "未成功载入图片");
        return;
    }

    if (image.empty())
    {
        QMessageBox::information(this, tr("提示"), tr("图像数据为空！"), QMessageBox::Ok);
        writeLog("ROI区域选择", false, currentUsername, "图像数据为空");
        return;
    }

    // 连接信号和槽，确保 ui.label_loadpicture 是 ClickableLabel 类型
    connect(ui.label_loadpicture, &ImageLabel::mousePressed, this, &ToolListTest::onMouseClick);

    QMessageBox::information(this, tr("提示"), tr("请点击两个点选择ROI区域！"), QMessageBox::Ok);
    writeLog("ROI区域选择", true, currentUsername, "开始选择ROI区域");
    disableButton(ui.pushButton_29);  // 禁用ROI区域按钮
}
void ToolListTest::Yolo()
{
    try {
        if (ui.label_loadpicture->pixmap() == nullptr || ui.label_loadpicture->pixmap()->isNull())
        {
            QMessageBox::information(this, tr("提示"), tr("未成功载入图片！"), QMessageBox::Ok);
            writeLog("Yolo缺陷检测", false, currentUsername, "未成功载入图片");
            return;
        }
        else
        {
            yolopicture = yolov5_test.detect(image);
            display_MatInQT(ui.label_loadpicture, yolopicture);
            image = yolopicture.clone();
        }
        String note = "使用Yolo进行缺陷检测。";
        showMessageInTextEdit(note);
        disableButton(ui.pushButton_26);  // 禁用缺陷检测按钮
        writeLog("Yolo缺陷检测", true, currentUsername, "");
    }
    catch (const std::exception& e) {
        QMessageBox::warning(this, "错误", QString("Yolo检测失败: %1").arg(e.what()));
        showMessageInTextEdit("Yolo检测失败: " + std::string(e.what()));
        writeLog("Yolo缺陷检测", false, currentUsername, QString::fromLocal8Bit(e.what()));
    }
    catch (...) {
        QMessageBox::warning(this, "错误", "Yolo检测发生未知错误");
        showMessageInTextEdit("Yolo检测发生未知错误");
        writeLog("Yolo缺陷检测", false, currentUsername, "未知错误");
    }
}
void ToolListTest::Unet()
{
    try {
        if (ui.label_loadpicture->pixmap() == nullptr || ui.label_loadpicture->pixmap()->isNull())
        {
            QMessageBox::information(this, tr("提示"), tr("未成功载入图片！"), QMessageBox::Ok);
            writeLog("Unet裂纹检测", false, currentUsername, "未成功载入图片");
            return;
        }
        else
        {
            unetpicture = unet_test.detect(image);
            display_MatInQT(ui.label_loadpicture, unetpicture);
            image = unetpicture.clone();
        }
        String note = "使用Unet进行缺陷检测。";
        showMessageInTextEdit(note);
        disableButton(ui.pushButton_27);  // 禁用裂纹检测按钮
        writeLog("Unet裂纹检测", true, currentUsername, "");
    }
    catch (const std::exception& e) {
        QMessageBox::warning(this, "错误", QString("Unet检测失败: %1").arg(e.what()));
        showMessageInTextEdit("Unet检测失败: " + std::string(e.what()));
        writeLog("Unet裂纹检测", false, currentUsername, QString::fromLocal8Bit(e.what()));
    }
    catch (...) {
        QMessageBox::warning(this, "错误", "Unet检测发生未知错误");
        showMessageInTextEdit("Unet检测发生未知错误");
        writeLog("Unet裂纹检测", false, currentUsername, "未知错误");
    }
}
void ToolListTest::onMouseClick(QPoint point)
{
    if (!isMeasuring) {
        // 如果不是测量模式，执行原有的ROI选择逻辑
        QSize labelSize = ui.label_loadpicture->size();
        QSize imageSize = QSize(image.cols, image.rows);
        double scaleX = static_cast<double>(imageSize.width()) / labelSize.width();
        double scaleY = static_cast<double>(imageSize.height()) / labelSize.height();
        int imageX = static_cast<int>(point.x() * scaleX);
        int imageY = static_cast<int>(point.y() * scaleY);

        if (!selectingROI) {
            roiStart = QPoint(imageX, imageY);
            selectingROI = true;
            QMessageBox::information(this, tr("提示"), tr("已选择左上角，请点击右下角！"), QMessageBox::Ok);
        }
        else {
            roiEnd = QPoint(imageX, imageY);
            selectingROI = false;

            int x = std::min(roiStart.x(), roiEnd.x());
            int y = std::min(roiStart.y(), roiEnd.y());
            int width = std::abs(roiStart.x() - roiEnd.x());
            int height = std::abs(roiStart.y() - roiEnd.y());

            if (x + width > image.cols) width = image.cols - x;
            if (y + height > image.rows) height = image.rows - y;

            if (width > 0 && height > 0) {
                cv::Rect roi(x, y, width, height);
                croppedImage = image(roi).clone();
                display_MatInQT(ui.label_loadpicture, croppedImage);
                image = croppedImage.clone();
                disconnect(ui.label_loadpicture, &ImageLabel::mousePressed, this, &ToolListTest::onMouseClick);
            }
            else {
                QMessageBox::warning(this, tr("警告"), tr("选择的区域无效！"), QMessageBox::Ok);
            }
        }
        return;
    }

    // 获取图像坐标
    QSize labelSize = ui.label_loadpicture->size();
    QSize imageSize = QSize(image.cols, image.rows);
    double scaleX = static_cast<double>(imageSize.width()) / labelSize.width();
    double scaleY = static_cast<double>(imageSize.height()) / labelSize.height();
    int imageX = static_cast<int>(point.x() * scaleX);
    int imageY = static_cast<int>(point.y() * scaleY);
    cv::Point clickPoint(imageX, imageY);

    // 确保displayImage是有效的
    if (displayImage.empty()) {
        if (image.channels() == 1) {
            cv::cvtColor(image, displayImage, cv::COLOR_GRAY2BGR);
        } else {
            displayImage = image.clone();
        }
    }

    if (currentMeasureType == "angle") {
        measurePoints.push_back(clickPoint);
        measureStep++;
        
        // 在图像上绘制点和线
        cv::circle(displayImage, clickPoint, 3, cv::Scalar(0, 255, 0), -1);
        if (measurePoints.size() > 1) {
            cv::line(displayImage, measurePoints[measurePoints.size()-2], clickPoint, cv::Scalar(0, 255, 0), 2);
        }
        
        if (measureStep == 3) {
            // 计算角度（修改计算顺序）
            cv::Point v1 = measurePoints[0] - measurePoints[1];  // 第一条边向量
            cv::Point v2 = measurePoints[2] - measurePoints[1];  // 第二条边向量
            double angle = std::acos((v1.x * v2.x + v1.y * v2.y) / 
                                   (std::sqrt(v1.x * v1.x + v1.y * v1.y) * 
                                    std::sqrt(v2.x * v2.x + v2.y * v2.y)));
            angle = angle * 180 / CV_PI;
            
            // 显示结果
            std::string result = "测量角度为: " + std::to_string(angle) + "度";
            showMessageInTextEdit(result);
            
            // 重置测量状态
            isMeasuring = false;
            measureStep = 0;
            measurePoints.clear();
            disconnect(ui.label_loadpicture, &ImageLabel::mousePressed, this, &ToolListTest::onMouseClick);
        }
    }
    else if (currentMeasureType == "area" || currentMeasureType == "perimeter") {
        measurePoints.push_back(clickPoint);
        
        // 在图像上绘制点和线
        cv::circle(displayImage, clickPoint, 3, cv::Scalar(0, 255, 0), -1);
        if (measurePoints.size() > 1) {
            cv::line(displayImage, measurePoints[measurePoints.size()-2], clickPoint, cv::Scalar(0, 255, 0), 2);
        }
        
        // 如果点击了至少3个点，显示当前面积或周长
        if (measurePoints.size() >= 3) {
            std::vector<std::vector<cv::Point>> contours;
            contours.push_back(measurePoints);
            
            if (currentMeasureType == "area") {
                double area = cv::contourArea(contours[0]);
                std::string result = "当前面积为: " + std::to_string(area) + "像素\n继续点击添加点，或按ESC键完成测量";
                showMessageInTextEdit(result);
            }
            else {
                double perimeter = cv::arcLength(contours[0], true);
                std::string result = "当前周长为: " + std::to_string(perimeter) + "像素\n继续点击添加点，或按ESC键完成测量";
                showMessageInTextEdit(result);
            }
        }
    }
    else if (currentMeasureType == "parallel") {
        linePoints.push_back(clickPoint);
        measureStep++;
        
        // 在图像上绘制点和线
        cv::circle(displayImage, clickPoint, 3, cv::Scalar(0, 255, 0), -1);
        if (linePoints.size() > 1 && linePoints.size() % 2 == 0) {
            cv::line(displayImage, linePoints[linePoints.size()-2], clickPoint, cv::Scalar(0, 255, 0), 2);
        }
        
        if (measureStep == 4) {
            // 计算两条线段的向量
            cv::Point v1 = linePoints[1] - linePoints[0];
            cv::Point v2 = linePoints[3] - linePoints[2];
            
            // 计算平行度（向量夹角）
            double angle = std::acos((v1.x * v2.x + v1.y * v2.y) / 
                                   (std::sqrt(v1.x * v1.x + v1.y * v1.y) * 
                                    std::sqrt(v2.x * v2.x + v2.y * v2.y)));
            angle = angle * 180 / CV_PI;
            
            // 显示结果
            std::string result = "两条线段的夹角为: " + std::to_string(angle) + "度";
            showMessageInTextEdit(result);
            
            // 重置测量状态
            isMeasuring = false;
            measureStep = 0;
            linePoints.clear();
            disconnect(ui.label_loadpicture, &ImageLabel::mousePressed, this, &ToolListTest::onMouseClick);
        }
    }
    else if (currentMeasureType == "concentricity") {
        measurePoints.push_back(clickPoint);
        measureStep++;
        
        // 在图像上绘制点
        cv::circle(displayImage, clickPoint, 3, cv::Scalar(0, 255, 0), -1);
        
        if (measureStep == 2) {
            // 计算两个圆心之间的距离
            double distance = std::sqrt(std::pow(measurePoints[1].x - measurePoints[0].x, 2) + 
                                      std::pow(measurePoints[1].y - measurePoints[0].y, 2));
            
            // 显示结果
            std::string result = "同心度测量结果：\n";
            result += "圆心1坐标: (" + std::to_string(measurePoints[0].x) + ", " + std::to_string(measurePoints[0].y) + ")\n";
            result += "圆心2坐标: (" + std::to_string(measurePoints[1].x) + ", " + std::to_string(measurePoints[1].y) + ")\n";
            result += "同心偏离量: " + std::to_string(distance) + "像素";
            showMessageInTextEdit(result);
            
            // 在图像上绘制连接线
            cv::line(displayImage, measurePoints[0], measurePoints[1], cv::Scalar(0, 0, 255), 2);
            
            // 重置测量状态
            isMeasuring = false;
            measureStep = 0;
            measurePoints.clear();
            disconnect(ui.label_loadpicture, &ImageLabel::mousePressed, this, &ToolListTest::onMouseClick);
        }
    }
    
    // 更新显示
    display_MatInQT(ui.label_loadpicture, displayImage);
}

void ToolListTest::detectContours()
{
    if (image.empty())
    {
        std::cout << "Error: Image not found!" << std::endl;
        return;
    }

    // 创建一个副本图像用于绘制轮廓
    cv::Mat imgContour = image.clone();

    // 高斯模糊
    cv::Mat imgBlur;
    cv::GaussianBlur(image, imgBlur, cv::Size(7, 7), 1);

    // 转换为灰度图
    cv::Mat imgGray;
    cv::cvtColor(imgBlur, imgGray, cv::COLOR_BGR2GRAY);

    // 获取滑动条的阈值
    int threshold1 = 50; // 可以根据需要调整
    int threshold2 = 150; // 可以根据需要调整

    // 使用Canny边缘检测
    cv::Mat imgCanny;
    cv::Canny(imgGray, imgCanny, threshold1, threshold2);

    // 膨胀操作
    cv::Mat imgDil;
    cv::Mat kernel = cv::Mat::ones(5, 5, CV_8U); // 定义一个5x5的内核
    cv::dilate(imgCanny, imgDil, kernel, cv::Point(-1, -1), 1);

    // 获取并绘制轮廓
    int areaMin = 5000;  // 设定最小区域大小，可以根据需要调整
    std::vector<std::vector<cv::Point>> contours;
    std::vector<cv::Vec4i> hierarchy;

    // 查找轮廓，使用RETR_EXTERNAL确保只获取外轮廓
    cv::findContours(imgDil, contours, hierarchy, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);

    // 遍历每一个轮廓
    for (size_t i = 0; i < contours.size(); i++)
    {
        double area = cv::contourArea(contours[i]);  // 计算轮廓的面积

        if (area > areaMin)  // 如果面积大于最小值
        {
            // 计算轮廓的周长
            double peri = cv::arcLength(contours[i], true);
            // 对轮廓进行多边形拟合
            std::vector<cv::Point> approx;
            cv::approxPolyDP(contours[i], approx, 0.02 * peri, true);

            // 输出多边形的点数（角点数）
            std::cout << "Number of points: " << approx.size() << std::endl;

            // 获取包围盒的坐标和宽高
            cv::Rect boundingBox = cv::boundingRect(approx);

            //// 在图像上标注点数和面积
            //cv::putText(imgContour, "Points: " + std::to_string(approx.size()), cv::Point(boundingBox.x + boundingBox.width + 20, boundingBox.y + 20),
            //    cv::FONT_HERSHEY_COMPLEX, 0.7, cv::Scalar(0, 255, 0), 2);
            //cv::putText(imgContour, "Area: " + std::to_string((int)area), cv::Point(boundingBox.x + boundingBox.width + 20, boundingBox.y + 45),
            //    cv::FONT_HERSHEY_COMPLEX, 0.7, cv::Scalar(0, 255, 0), 2);

            text1 = std::to_string(approx.size());
            text2 = std::to_string((int)area);

            // 仅绘制外轮廓的外边界（轮廓外侧一条线）
            cv::drawContours(imgContour, contours, (int)i, cv::Scalar(255, 0, 255), 2);  // 用紫色绘制外轮廓的外边界
        }
    }

    // 通过 QLabel 显示处理后的图片
    display_MatInQT(ui.label_loadpicture, imgContour);
    // 更新图像数据
    image = imgContour.clone();

}
void ToolListTest::testsibianxingSlot()
{
    // 检查 QLabel 中是否已经加载了图片
    if (ui.label_loadpicture->pixmap() == nullptr || ui.label_loadpicture->pixmap()->isNull())
    {
        QMessageBox::information(this, tr("提示"), tr("未成功载入图片！"), QMessageBox::Ok);
        writeLog("四边形检测", false, currentUsername, "未成功载入图片");
        return;
    }

    if (image.empty())
    {
        QMessageBox::information(this, tr("提示"), tr("无法加载图像！"), QMessageBox::Ok);
        writeLog("四边形检测", false, currentUsername, "无法加载图像");
        return;  // 如果图像为空，退出函数
    }

    detectContours();
    
    String note = "对检测的图片进行了螺纹检测的操作，已在图像上绘制出了检测结果。其四边形的面积为: " + text2;
    showMessageInTextEdit(note);
    writeLog("四边形检测", true, currentUsername, "面积: " + QString::fromStdString(text2));
    disableButton(ui.pushButton_32);  // 禁用四边形检测按钮
}

void ToolListTest::testliubianxingSlot()
{
    // 检查 QLabel 中是否已经加载了图片
    if (ui.label_loadpicture->pixmap() == nullptr || ui.label_loadpicture->pixmap()->isNull())
    {
        QMessageBox::information(this, tr("提示"), tr("未成功载入图片！"), QMessageBox::Ok);
        return;
    }

    if (image.empty())
    {
        QMessageBox::information(this, tr("提示"), tr("无法加载图像！"), QMessageBox::Ok);
        return;  // 如果图像为空，退出函数
    }

    detectContours();


    String note = "对检测的图片进行了螺纹检测的操作，已在图像上绘制出了检测结果。其六边形的面积为: "+ text2;
    showMessageInTextEdit(note);
    disableButton(ui.pushButton_33);  // 禁用六边形检测按钮
}


// 定义函数：处理图像并绘制最小外接矩形
void ToolListTest::processImage() {
    // 读取图片
    cv::Mat img = image.clone();
    cv::Mat img1 = image.clone();

    if (img.empty()) {
        std::cout << "Error: Image could not be loaded!" << std::endl;
        return;
    }

    // 获取图像的宽和高
    int img_h = img.rows, img_w = img.cols;

    // 将图像转换为灰度图
    cv::Mat gray_img;
    cv::cvtColor(img, gray_img, cv::COLOR_BGR2GRAY);

    // 二值化反转阈值处理
    cv::Mat bi_img;
    cv::threshold(gray_img, bi_img, 127, 255, cv::THRESH_BINARY_INV);

    // 查找轮廓
    std::vector<std::vector<cv::Point>> contours;
    cv::findContours(bi_img, contours, cv::RETR_TREE, cv::CHAIN_APPROX_SIMPLE);

    if (contours.empty()) {
        std::cout << "No contours found!" << std::endl;
        return;
    }

    // 只处理面积大于 10000 的轮廓
    if (cv::contourArea(contours[0]) > 10000) {
        // 绘制轮廓
        cv::drawContours(img, contours, 0, cv::Scalar(0, 0, 255), 1);

        // 获取最小外接矩形
        cv::RotatedRect box = cv::minAreaRect(contours[0]);
        std::cout << "Center: " << box.center << " Size: " << box.size << " Angle: " << box.angle << std::endl;

        // 获取矩形的四个角点
        cv::Point2f box_points[4];
        box.points(box_points);

        // 绘制矩形的四个角点
        for (int j = 0; j < 4; j++) {
            cv::line(img, box_points[j], box_points[(j + 1) % 4], cv::Scalar(255, 125, 125), 1);
        }

        // 获取矩形的中心和边长
        cv::Point center = box.center;
        float lenth1 = box.size.width, lenth2 = box.size.height;
        std::cout << "Length1: " << lenth1 << " Length2: " << lenth2 << std::endl;

        // 获取旋转角度
        float angle = box.angle;
        std::cout << "Angle: " << angle << std::endl;

        // 根据宽高比较旋转角度
        if (lenth1 > lenth2) {
            angle = angle;
        }
        else {
            angle = -(90 - angle);
        }

        // 获取旋转矩阵
        cv::Mat rotate_matrix = cv::getRotationMatrix2D(center, angle, 1);

        // 旋转图像
        cv::Mat rotated_image;
        cv::warpAffine(img1, rotated_image, rotate_matrix, cv::Size(img_w, img_h));

        // 通过 QLabel 显示处理后的图片
        display_MatInQT(ui.label_loadpicture, rotated_image);
        // 更新图像数据
        image = rotated_image.clone();
    }
}


void ToolListTest::testbaizhengSlot()
{
    // 检查 QLabel 中是否已经加载了图片
    if (ui.label_loadpicture->pixmap() == nullptr || ui.label_loadpicture->pixmap()->isNull())
    {
        QMessageBox::information(this, tr("提示"), tr("未成功载入图片！"), QMessageBox::Ok);
        writeLog("图像摆正", false, currentUsername, "未成功载入图片");
        return;
    }

    if (image.empty())
    {
        QMessageBox::information(this, tr("提示"), tr("无法加载图像！"), QMessageBox::Ok);
        writeLog("图像摆正", false, currentUsername, "无法加载图像");
        return;  // 如果图像为空，退出函数
    }

    processImage();

    String note = "已对检测的图片进行了图像摆正操作。";
    showMessageInTextEdit(note);
    writeLog("图像摆正", true, currentUsername, "");
    disableButton(ui.pushButton_34);  // 禁用摆正图像按钮
}

// 新增图像处理功能实现
void ToolListTest::pictureGaussianBlur()
{
    if (image.empty()) {
        QMessageBox::warning(this, "警告", "请先打开图片！");
        writeLog("高斯模糊", false, currentUsername, "请先打开图片");
        return;
    }
    
    cv::Mat blurred;
    // 使用5x5的高斯核进行模糊处理
    cv::GaussianBlur(image, blurred, cv::Size(5, 5), 0);
    display_MatInQT(ui.label_loadpicture, blurred);
    showMessageInTextEdit("已完成高斯模糊处理");
    image = blurred.clone();
    writeLog("高斯模糊", true, currentUsername, "");
    disableButton(ui.pushButton_36);  // 禁用高斯模糊按钮
}

void ToolListTest::pictureSharpen()
{
    if (image.empty()) {
        QMessageBox::warning(this, "警告", "请先打开图片！");
        writeLog("图像锐化", false, currentUsername, "请先打开图片");
        return;
    }
    
    cv::Mat sharpened;
    // 定义锐化核
    cv::Mat kernel = (cv::Mat_<float>(3,3) <<
        0, -1, 0,
        -1, 5, -1,
        0, -1, 0);
    
    cv::filter2D(image, sharpened, -1, kernel);
    display_MatInQT(ui.label_loadpicture, sharpened);
    showMessageInTextEdit("已完成图像锐化处理");
    image = sharpened.clone();
    writeLog("图像锐化", true, currentUsername, "");
    disableButton(ui.pushButton_37);  // 禁用图像锐化按钮
}

void ToolListTest::pictureHistogramEqual()
{
    if (image.empty()) {
        QMessageBox::warning(this, "警告", "请先打开图片！");
        return;
    }
    
    cv::Mat equalized;
    // 检查图像通道数
    if (image.channels() == 3) {
        // 转换为YUV色彩空间
        cv::Mat yuv;
        cv::cvtColor(image, yuv, cv::COLOR_BGR2YUV);
        std::vector<cv::Mat> channels;
        cv::split(yuv, channels);
        
        // 对Y通道进行直方图均衡化
        cv::equalizeHist(channels[0], channels[0]);
        
        // 合并通道
        cv::merge(channels, yuv);
        cv::cvtColor(yuv, equalized, cv::COLOR_YUV2BGR);
    } else {
        // 如果是灰度图，直接进行直方图均衡化
        cv::equalizeHist(image, equalized);
    }
    
    display_MatInQT(ui.label_loadpicture, equalized);
    showMessageInTextEdit("已完成直方图均衡化处理");
    image = equalized.clone();
    disableButton(ui.pushButton_38);  // 禁用直方图均衡化按钮
}

void ToolListTest::pictureAdaptiveThreshold()
{
    if (image.empty()) {
        QMessageBox::warning(this, "警告", "请先打开图片！");
        return;
    }
    
    cv::Mat gray, binary;
    // 检查图像通道数
    if (image.channels() == 3) {
        // 如果是彩色图像，转换为灰度图
        cv::cvtColor(image, gray, cv::COLOR_BGR2GRAY);
    } else {
        // 如果已经是灰度图，直接使用
        gray = image.clone();
    }
    
    // 使用自适应阈值处理
    cv::adaptiveThreshold(gray, binary, 255,
                         cv::ADAPTIVE_THRESH_GAUSSIAN_C,
                         cv::THRESH_BINARY, 11, 2);
    
    display_MatInQT(ui.label_loadpicture, binary);
    showMessageInTextEdit("已完成自适应阈值处理");
    image = binary.clone();
    disableButton(ui.pushButton_43);  // 禁用自适应阈值处理按钮
}

void ToolListTest::pictureMorphology()
{
    if (image.empty()) {
        QMessageBox::warning(this, "警告", "请先打开图片！");
        return;
    }
    
    cv::Mat gray, binary, morph;
    // 检查图像通道数
    if (image.channels() == 3) {
        // 如果是彩色图像，转换为灰度图
        cv::cvtColor(image, gray, cv::COLOR_BGR2GRAY);
    } else {
        // 如果已经是灰度图，直接使用
        gray = image.clone();
    }
    
    // 使用OTSU自动阈值进行二值化
    cv::threshold(gray, binary, 0, 255, cv::THRESH_BINARY | cv::THRESH_OTSU);
    
    // 定义结构元素
    cv::Mat kernel = cv::getStructuringElement(cv::MORPH_RECT, cv::Size(3, 3));
    // 进行开运算（先腐蚀后膨胀）
    cv::morphologyEx(binary, morph, cv::MORPH_OPEN, kernel);
    
    display_MatInQT(ui.label_loadpicture, morph);
    showMessageInTextEdit("已完成形态学处理");
    image = morph.clone();
    disableButton(ui.pushButton_44);  // 禁用形态学处理按钮
}

// 新增规格测量功能实现
void ToolListTest::testAngleSlot()
{
    if (image.empty()) {
        QMessageBox::warning(this, "警告", "请先打开图片！");
        writeLog("角度测量", false, currentUsername, "请先打开图片");
        return;
    }
    
    // 初始化测量状态
    isMeasuring = true;
    measureStep = 0;
    measurePoints.clear();
    currentMeasureType = "angle";
    
    // 准备显示图像
    if (image.channels() == 1) {
        cv::cvtColor(image, displayImage, cv::COLOR_GRAY2BGR);
    } else {
        displayImage = image.clone();
    }
    
    // 连接鼠标事件
    connect(ui.label_loadpicture, &ImageLabel::mousePressed, this, &ToolListTest::onMouseClick);
    
    // 显示当前图像
    display_MatInQT(ui.label_loadpicture, displayImage);
    showMessageInTextEdit("请点击三个点来测量角度：\n1. 第一个点：第一条边的终点\n2. 第二个点：角度的顶点\n3. 第三个点：第二条边的终点");
    writeLog("角度测量", true, currentUsername, "开始角度测量");
    disableButton(ui.pushButton_46);  // 禁用角度测量按钮
}

void ToolListTest::testAreaSlot()
{
    if (image.empty()) {
        QMessageBox::warning(this, "警告", "请先打开图片！");
        return;
    }
    
    // 初始化测量状态
    isMeasuring = true;
    measureStep = 0;
    measurePoints.clear();
    currentMeasureType = "area";
    
    // 准备显示图像
    if (image.channels() == 1) {
        cv::cvtColor(image, displayImage, cv::COLOR_GRAY2BGR);
    } else {
        displayImage = image.clone();
    }
    
    // 连接鼠标事件
    connect(ui.label_loadpicture, &ImageLabel::mousePressed, this, &ToolListTest::onMouseClick);
    
    // 显示当前图像
    display_MatInQT(ui.label_loadpicture, displayImage);
    showMessageInTextEdit("请选择要测量面积的区域（点击多个点形成闭合区域，至少3个点）");
    disableButton(ui.pushButton_49);  // 禁用面积测量按钮
}

void ToolListTest::testPerimeterSlot()
{
    if (image.empty()) {
        QMessageBox::warning(this, "警告", "请先打开图片！");
        return;
    }
    
    // 初始化测量状态
    isMeasuring = true;
    measureStep = 0;
    measurePoints.clear();
    currentMeasureType = "perimeter";
    
    // 准备显示图像
    if (image.channels() == 1) {
        cv::cvtColor(image, displayImage, cv::COLOR_GRAY2BGR);
    } else {
        displayImage = image.clone();
    }
    
    // 连接鼠标事件
    connect(ui.label_loadpicture, &ImageLabel::mousePressed, this, &ToolListTest::onMouseClick);
    
    // 显示当前图像
    display_MatInQT(ui.label_loadpicture, displayImage);
    showMessageInTextEdit("请选择要测量周长的区域（点击多个点形成闭合区域，至少3个点）");
    disableButton(ui.pushButton_50);  // 禁用周长测量按钮
}

void ToolListTest::testParallelSlot()
{
    if (image.empty()) {
        QMessageBox::warning(this, "警告", "请先打开图片！");
        return;
    }
    
    // 初始化测量状态
    isMeasuring = true;
    measureStep = 0;
    linePoints.clear();
    currentMeasureType = "parallel";
    
    // 准备显示图像
    if (image.channels() == 1) {
        cv::cvtColor(image, displayImage, cv::COLOR_GRAY2BGR);
    } else {
        displayImage = image.clone();
    }
    
    // 连接鼠标事件
    connect(ui.label_loadpicture, &ImageLabel::mousePressed, this, &ToolListTest::onMouseClick);
    
    // 显示当前图像
    display_MatInQT(ui.label_loadpicture, displayImage);
    showMessageInTextEdit("请选择两条线段来测量平行度：\n1. 第一条线段的起点和终点\n2. 第二条线段的起点和终点");
    disableButton(ui.pushButton_51);  // 禁用平行度测量按钮
}

void ToolListTest::testConcentricitySlot()
{
    if (image.empty()) {
        QMessageBox::warning(this, "警告", "请先打开图片！");
        return;
    }
    
    // 初始化测量状态
    isMeasuring = true;
    measureStep = 0;
    circles.clear();
    currentMeasureType = "concentricity";
    
    // 准备显示图像
    if (image.channels() == 1) {
        cv::cvtColor(image, displayImage, cv::COLOR_GRAY2BGR);
    } else {
        displayImage = image.clone();
    }
    
    // 连接鼠标事件
    connect(ui.label_loadpicture, &ImageLabel::mousePressed, this, &ToolListTest::onMouseClick);
    
    // 显示当前图像
    display_MatInQT(ui.label_loadpicture, displayImage);
    showMessageInTextEdit("请选择两个圆来测量同心度：\n1. 第一个圆的中心点和半径点\n2. 第二个圆的中心点和半径点");
    disableButton(ui.pushButton_53);  // 禁用同心度测量按钮
}

// 添加键盘事件处理
void ToolListTest::keyPressEvent(QKeyEvent *event)
{
    if (event->key() == Qt::Key_Escape && isMeasuring && 
        (currentMeasureType == "area" || currentMeasureType == "perimeter")) {
        if (measurePoints.size() >= 3) {
            std::vector<std::vector<cv::Point>> contours;
            contours.push_back(measurePoints);
            
            if (currentMeasureType == "area") {
                double area = cv::contourArea(contours[0]);
                std::string result = "最终测量面积为: " + std::to_string(area) + "像素";
                showMessageInTextEdit(result);
            }
            else {
                double perimeter = cv::arcLength(contours[0], true);
                std::string result = "最终测量周长为: " + std::to_string(perimeter) + "像素";
                showMessageInTextEdit(result);
            }
            
            // 重置测量状态
            isMeasuring = false;
            measureStep = 0;
            measurePoints.clear();
            disconnect(ui.label_loadpicture, &ImageLabel::mousePressed, this, &ToolListTest::onMouseClick);
        }
    }
    QWidget::keyPressEvent(event);
}

// 新增：一键运行所有工具的实现
void ToolListTest::onRunAllTools()
{
    if (image.empty()) {
        QMessageBox::warning(this, "警告", "请先加载图片！");
        writeLog("一键运行", false, currentUsername, "请先加载图片");
        return;
    }
    if (isRunning) {
        QMessageBox::warning(this, "警告", "正在执行中，请等待当前操作完成！");
        writeLog("一键运行", false, currentUsername, "正在执行中");
        return;
    }
    selectedTools.clear();
    // 图像预处理
    if (ui.checkBox->isChecked()) selectedTools.push_back("获取灰度图");
    if (ui.checkBox_5->isChecked()) selectedTools.push_back("中值滤波");
    if (ui.checkBox_2->isChecked()) selectedTools.push_back("二值化");
    if (ui.checkBox_3->isChecked()) selectedTools.push_back("边缘检测");
    // 图像规格测量
    if (ui.checkBox_4->isChecked()) selectedTools.push_back("距离测量");
    if (ui.checkBox_6->isChecked()) selectedTools.push_back("圆形检测");
    if (ui.checkBox_7->isChecked()) selectedTools.push_back("螺纹检测");
    if (ui.checkBox_8->isChecked()) selectedTools.push_back("四边形检测");
    if (ui.checkBox_13->isChecked()) selectedTools.push_back("六边形检测");
    if (ui.checkBox_14->isChecked()) selectedTools.push_back("摆正图像");
    // 模型预测（单选）
    if (ui.radioButton->isChecked()) selectedTools.push_back("缺陷检测");
    if (ui.radioButton_2->isChecked()) selectedTools.push_back("裂纹检测");
    if (ui.radioButton_3->isChecked()) selectedTools.push_back("划痕检测");
    if (ui.radioButton_4->isChecked()) selectedTools.push_back("气泡检测");
    if (selectedTools.empty()) {
        QMessageBox::warning(this, "警告", "请先选择要执行的功能！");
        writeLog("一键运行", false, currentUsername, "请先选择要执行的功能");
        return;
    }
    isRunning = true;
    QString toolsList;
    for (size_t i = 0; i < selectedTools.size(); ++i) {
        if (i > 0) toolsList += ", ";
        toolsList += QString::fromStdString(selectedTools[i]);
    }
    writeLog("一键运行", true, currentUsername, "开始执行: " + toolsList);
    
    std::string results;
    for (const auto& toolName : selectedTools) {
        try {
            executeTool(toolName);
            results += "功能 " + toolName + " 执行完成\n";
        } catch (const std::exception& e) {
            results += "功能 " + toolName + " 执行异常\n";
        } catch (...) {
            results += "功能 " + toolName + " 执行发生未知异常\n";
        }
    }
    display_MatInQT(ui.label_loadpicture, image); // 直接显示最终处理结果
    updateResults(results);
    writeLog("一键运行", true, currentUsername, "执行完成");
    isRunning = false;
}

void ToolListTest::executeTool(const std::string& toolName)
{
    if (toolName == "获取灰度图") {
        picturehuidu();
    } else if (toolName == "中值滤波") {
        picturemid();
    } else if (toolName == "二值化") {
        picturetwo();
    } else if (toolName == "边缘检测") {
        picturebian();
    } else if (toolName == "距离测量") {
        testDistanceSlot();
    } else if (toolName == "圆形检测") {
        testCircleSlot();
    } else if (toolName == "螺纹检测") {
        testThreadSlot();
    } else if (toolName == "四边形检测") {
        testsibianxingSlot();
    } else if (toolName == "六边形检测") {
        testliubianxingSlot();
    } else if (toolName == "摆正图像") {
        testbaizhengSlot();
    } else if (toolName == "缺陷检测") {
        Yolo();
    } else if (toolName == "裂纹检测") {
        Unet();
    } else if (toolName == "划痕检测") {
        // 这里可根据实际添加划痕检测的实现
    } else if (toolName == "气泡检测") {
        // 这里可根据实际添加气泡检测的实现
    }
}

void ToolListTest::updateResults(const std::string& result)
{
    // 在文本编辑框中显示结果
    showMessageInTextEdit(result);
    
    // 可以在这里添加其他结果更新逻辑
    // 例如更新状态栏、进度条等
}

// 添加按钮状态管理函数
void ToolListTest::disableButton(QPushButton* button) {
    button->setEnabled(false);
    button->setStyleSheet(R"(
        QPushButton {
            background-color: #9E9E9E;
            color: #FFFFFF;
            border: none;
            padding: 5px 15px;
            border-radius: 4px;
            min-height: 25px;
        }
    )");
    button->setText("已完成");
}

void ToolListTest::enableButton(QPushButton* button) {
    button->setEnabled(true);
    button->setStyleSheet(R"(
        QPushButton {
            background-color: #2196F3;
            color: white;
            border: none;
            padding: 5px 15px;
            border-radius: 4px;
            min-height: 25px;
        }
        QPushButton:hover {
            background-color: #1976D2;
        }
        QPushButton:pressed {
            background-color: #0D47A1;
        }
    )");
    // 恢复按钮原始文本
    if (button == ui.pushButton) button->setText("确定");
    else if (button == ui.pushButton_2) button->setText("确定");
    else if (button == ui.pushButton_3) button->setText("确定");
    else if (button == ui.pushButton_4) button->setText("确定");
    else if (button == ui.pushButton_5) button->setText("确定");
    else if (button == ui.pushButton_14) button->setText("确定");
    else if (button == ui.pushButton_21) button->setText("确定");
    else if (button == ui.pushButton_22) button->setText("确定");
    else if (button == ui.pushButton_31) button->setText("确定");
    else if (button == ui.pushButton_32) button->setText("确定");
    else if (button == ui.pushButton_33) button->setText("确定");
    else if (button == ui.pushButton_34) button->setText("确定");
    else if (button == ui.pushButton_29) button->setText("确定");
    else if (button == ui.pushButton_26) button->setText("确定");
    else if (button == ui.pushButton_27) button->setText("确定");
    else if (button == ui.pushButton_46) button->setText("确定");
    else if (button == ui.pushButton_49) button->setText("确定");
    else if (button == ui.pushButton_50) button->setText("确定");
    else if (button == ui.pushButton_51) button->setText("确定");
    else if (button == ui.pushButton_53) button->setText("确定");
    else if (button == ui.pushButton_36) button->setText("确定");
    else if (button == ui.pushButton_37) button->setText("确定");
    else if (button == ui.pushButton_38) button->setText("确定");
    else if (button == ui.pushButton_43) button->setText("确定");
    else if (button == ui.pushButton_44) button->setText("确定");
}

void ToolListTest::resetAllButtons() {
    // 图像处理按钮
    enableButton(ui.pushButton);
    enableButton(ui.pushButton_2);
    enableButton(ui.pushButton_3);
    enableButton(ui.pushButton_4);
    enableButton(ui.pushButton_5);
    enableButton(ui.pushButton_14);
    enableButton(ui.pushButton_36);  // 高斯模糊
    enableButton(ui.pushButton_37);  // 图像锐化
    enableButton(ui.pushButton_38);  // 直方图均衡化
    enableButton(ui.pushButton_43);  // 自适应阈值处理
    enableButton(ui.pushButton_44);  // 形态学处理
    
    // 规格测量按钮
    enableButton(ui.pushButton_21);
    enableButton(ui.pushButton_22);
    enableButton(ui.pushButton_31);
    enableButton(ui.pushButton_32);
    enableButton(ui.pushButton_33);
    enableButton(ui.pushButton_34);
    
    // ROI区域按钮
    enableButton(ui.pushButton_29);
    
    // 模型预测按钮
    enableButton(ui.pushButton_26);
    enableButton(ui.pushButton_27);
    
    // 新增测量功能按钮
    enableButton(ui.pushButton_46);
    enableButton(ui.pushButton_49);
    enableButton(ui.pushButton_50);
    enableButton(ui.pushButton_51);
    enableButton(ui.pushButton_53);
}

void ToolListTest::writeLog(const QString& operation, bool success, const QString& username, const QString& extra)
{
    QFile file("C:/Users/masterzxyyy/Desktop/rizhi.txt");
    if (file.open(QIODevice::Append | QIODevice::Text)) {
        QTextStream out(&file);
        QString time = QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss");
        QString userLabel = "用户";
        QString operationLabel = "操作";
        QString resultLabel = "结果";
        QString successText = "成功";
        QString failText = "失败";
        QString remarkLabel = "备注";
        
        out << time << " | " << userLabel << ": " << username
            << " | " << operationLabel << ": " << operation
            << " | " << resultLabel << ": " << (success ? successText : failText);
        if (!extra.isEmpty()) out << " | " << remarkLabel << ": " << extra;
        out << "\n";
        file.close();
    }
}

// 新增：初始化模型UI的函数
void ToolListTest::initializeModelUI()
{
    // 隐藏label_201到label_204
    ui.label_201->setVisible(false);
    ui.label_202->setVisible(false);
    ui.label_203->setVisible(false);
    ui.label_204->setVisible(false);
    
    // 隐藏pushButton_201到pushButton_204
    ui.pushButton_201->setVisible(false);
    ui.pushButton_202->setVisible(false);
    ui.pushButton_203->setVisible(false);
    ui.pushButton_204->setVisible(false);
    
    // 禁用pushButton_201到pushButton_204
    ui.pushButton_201->setEnabled(false);
    ui.pushButton_202->setEnabled(false);
    ui.pushButton_203->setEnabled(false);
    ui.pushButton_204->setEnabled(false);
}

// 新增：部署新模型的函数
void ToolListTest::deployNewModel()
{
    // 弹出对话框让用户输入模型名称
    bool ok;
    QString modelName = QInputDialog::getText(this, "部署新模型",
        "请输入新模型的名称：", QLineEdit::Normal, "", &ok);
    
    if (!ok || modelName.isEmpty()) {
        writeLog("部署新模型", false, currentUsername, "用户取消输入模型名称");
        return;
    }
    
    // 检查模型名称是否已存在
    if (isModelNameExists(modelName)) {
        QMessageBox::warning(this, "警告", "该模型名称已存在！");
        writeLog("部署新模型", false, currentUsername, "模型名称已存在: " + modelName);
        return;
    }
    
    // 弹出文件对话框选择onnx模型文件
    QFileDialog dialog(this);
    dialog.setFileMode(QFileDialog::ExistingFile);
    dialog.setNameFilter(tr("ONNX Model Files (*.onnx)"));
    dialog.setWindowTitle("选择ONNX模型文件");
    
    if (dialog.exec()) {
        QStringList selectedFiles = dialog.selectedFiles();
        if (!selectedFiles.isEmpty()) {
            QString modelPath = selectedFiles.first();
            
            // 验证文件是否为onnx格式
            if (!modelPath.toLower().endsWith(".onnx")) {
                QMessageBox::warning(this, "错误", "请选择ONNX格式的模型文件！");
                writeLog("部署新模型", false, currentUsername, "选择的文件不是ONNX格式");
                return;
            }
            
            // 查找空的label索引
            int emptyIndex = findEmptyLabelIndex();
            if (emptyIndex == -1) {
                QMessageBox::warning(this, "警告", "所有模型槽位都已满！");
                writeLog("部署新模型", false, currentUsername, "所有模型槽位都已满");
                return;
            }
            
            // 根据索引设置对应的label和路径
            switch (emptyIndex) {
                case 1:
                    ui.label_201->setText(modelName);
                    ui.label_201->setVisible(true);
                    modelPath_201 = modelPath;
                    enableModelButton(1);
                    break;
                case 2:
                    ui.label_202->setText(modelName);
                    ui.label_202->setVisible(true);
                    modelPath_202 = modelPath;
                    enableModelButton(2);
                    break;
                case 3:
                    ui.label_203->setText(modelName);
                    ui.label_203->setVisible(true);
                    modelPath_203 = modelPath;
                    enableModelButton(3);
                    break;
                case 4:
                    ui.label_204->setText(modelName);
                    ui.label_204->setVisible(true);
                    modelPath_204 = modelPath;
                    enableModelButton(4);
                    break;
            }
            
            QMessageBox::information(this, "成功", "模型部署成功！");
            writeLog("部署新模型", true, currentUsername, "模型名称: " + modelName + ", 路径: " + modelPath);
        } else {
            writeLog("部署新模型", false, currentUsername, "用户取消选择模型文件");
        }
    } else {
        writeLog("部署新模型", false, currentUsername, "用户取消选择模型文件");
    }
}

// 新增：检查模型名称是否已存在的函数
bool ToolListTest::isModelNameExists(const QString& modelName)
{
    return ((ui.label_201->isVisible() && ui.label_201->text() == modelName) ||
            (ui.label_202->isVisible() && ui.label_202->text() == modelName) ||
            (ui.label_203->isVisible() && ui.label_203->text() == modelName) ||
            (ui.label_204->isVisible() && ui.label_204->text() == modelName));
}

// 新增：查找空的label索引的函数
int ToolListTest::findEmptyLabelIndex()
{
    if (!ui.label_201->isVisible()) return 1;
    if (!ui.label_202->isVisible()) return 2;
    if (!ui.label_203->isVisible()) return 3;
    if (!ui.label_204->isVisible()) return 4;
    return -1;  // 没有空的label
}

// 新增：启用对应的模型按钮的函数
void ToolListTest::enableModelButton(int index)
{
    switch (index) {
        case 1:
            ui.pushButton_201->setVisible(true);
            ui.pushButton_201->setEnabled(true);
            ui.pushButton_201->setText("运行模型");
            break;
        case 2:
            ui.pushButton_202->setVisible(true);
            ui.pushButton_202->setEnabled(true);
            ui.pushButton_202->setText("运行模型");
            break;
        case 3:
            ui.pushButton_203->setVisible(true);
            ui.pushButton_203->setEnabled(true);
            ui.pushButton_203->setText("运行模型");
            break;
        case 4:
            ui.pushButton_204->setVisible(true);
            ui.pushButton_204->setEnabled(true);
            ui.pushButton_204->setText("运行模型");
            break;
    }
}

// 新增：模型运行函数实现
void ToolListTest::runModel_201()
{
    if (image.empty()) {
        QMessageBox::warning(this, "警告", "请先加载图片！");
        writeLog("运行模型201", false, currentUsername, "请先加载图片");
        return;
    }
    
    if (modelPath_201.isEmpty()) {
        QMessageBox::warning(this, "错误", "模型路径为空！");
        writeLog("运行模型201", false, currentUsername, "模型路径为空");
        return;
    }
    
    try {
        QString modelName = ui.label_201->text();
        showMessageInTextEdit("正在运行模型: " + modelName.toStdString());
        
        // 设置模型路径并运行检测
        dynamicModel.setModelPath(modelPath_201.toStdString());
        cv::Mat result = dynamicModel.detect(image);
        
        // 显示检测结果
        display_MatInQT(ui.label_loadpicture, result);
        image = result.clone();
        
        writeLog("运行模型201", true, currentUsername, "模型名称: " + modelName);
    }
    catch (const std::exception& e) {
        QMessageBox::warning(this, "错误", QString("模型运行失败: %1").arg(e.what()));
        writeLog("运行模型201", false, currentUsername, QString("运行失败: %1").arg(e.what()));
    }
}

void ToolListTest::runModel_202()
{
    if (image.empty()) {
        QMessageBox::warning(this, "警告", "请先加载图片！");
        writeLog("运行模型202", false, currentUsername, "请先加载图片");
        return;
    }
    
    if (modelPath_202.isEmpty()) {
        QMessageBox::warning(this, "错误", "模型路径为空！");
        writeLog("运行模型202", false, currentUsername, "模型路径为空");
        return;
    }
    
    try {
        QString modelName = ui.label_202->text();
        showMessageInTextEdit("正在运行模型: " + modelName.toStdString());
        
        // 设置模型路径并运行检测
        dynamicModel.setModelPath(modelPath_202.toStdString());
        cv::Mat result = dynamicModel.detect(image);
        
        // 显示检测结果
        display_MatInQT(ui.label_loadpicture, result);
        image = result.clone();
        
        writeLog("运行模型202", true, currentUsername, "模型名称: " + modelName);
    }
    catch (const std::exception& e) {
        QMessageBox::warning(this, "错误", QString("模型运行失败: %1").arg(e.what()));
        writeLog("运行模型202", false, currentUsername, QString("运行失败: %1").arg(e.what()));
    }
}

void ToolListTest::runModel_203()
{
    if (image.empty()) {
        QMessageBox::warning(this, "警告", "请先加载图片！");
        writeLog("运行模型203", false, currentUsername, "请先加载图片");
        return;
    }
    
    if (modelPath_203.isEmpty()) {
        QMessageBox::warning(this, "错误", "模型路径为空！");
        writeLog("运行模型203", false, currentUsername, "模型路径为空");
        return;
    }
    
    try {
        QString modelName = ui.label_203->text();
        showMessageInTextEdit("正在运行模型: " + modelName.toStdString());
        
        // 设置模型路径并运行检测
        dynamicModel.setModelPath(modelPath_203.toStdString());
        cv::Mat result = dynamicModel.detect(image);
        
        // 显示检测结果
        display_MatInQT(ui.label_loadpicture, result);
        image = result.clone();
        
        writeLog("运行模型203", true, currentUsername, "模型名称: " + modelName);
    }
    catch (const std::exception& e) {
        QMessageBox::warning(this, "错误", QString("模型运行失败: %1").arg(e.what()));
        writeLog("运行模型203", false, currentUsername, QString("运行失败: %1").arg(e.what()));
    }
}

void ToolListTest::runModel_204()
{
    if (image.empty()) {
        QMessageBox::warning(this, "警告", "请先加载图片！");
        writeLog("运行模型204", false, currentUsername, "请先加载图片");
        return;
    }
    
    if (modelPath_204.isEmpty()) {
        QMessageBox::warning(this, "错误", "模型路径为空！");
        writeLog("运行模型204", false, currentUsername, "模型路径为空");
        return;
    }
    
    try {
        QString modelName = ui.label_204->text();
        showMessageInTextEdit("正在运行模型: " + modelName.toStdString());
        
        // 设置模型路径并运行检测
        dynamicModel.setModelPath(modelPath_204.toStdString());
        cv::Mat result = dynamicModel.detect(image);
        
        // 显示检测结果
        display_MatInQT(ui.label_loadpicture, result);
        image = result.clone();
        
        writeLog("运行模型204", true, currentUsername, "模型名称: " + modelName);
    }
    catch (const std::exception& e) {
        QMessageBox::warning(this, "错误", QString("模型运行失败: %1").arg(e.what()));
        writeLog("运行模型204", false, currentUsername, QString("运行失败: %1").arg(e.what()));
    }
}

// 新增：删除模型函数
void ToolListTest::deleteModel()
{
    // 检查是否有已部署的模型
    bool hasModels = false;
    QStringList modelNames;
    
    if (ui.label_201->isVisible()) {
        hasModels = true;
        modelNames << ui.label_201->text();
    }
    if (ui.label_202->isVisible()) {
        hasModels = true;
        modelNames << ui.label_202->text();
    }
    if (ui.label_203->isVisible()) {
        hasModels = true;
        modelNames << ui.label_203->text();
    }
    if (ui.label_204->isVisible()) {
        hasModels = true;
        modelNames << ui.label_204->text();
    }
    
    if (!hasModels) {
        QMessageBox::information(this, "提示", "当前没有已部署的模型！");
        writeLog("删除模型", false, currentUsername, "当前没有已部署的模型");
        return;
    }
    
    // 弹出选择对话框
    bool ok;
    QString selectedModel = QInputDialog::getItem(this, "删除模型",
        "请选择要删除的模型：", modelNames, 0, false, &ok);
    
    if (!ok || selectedModel.isEmpty()) {
        writeLog("删除模型", false, currentUsername, "用户取消选择");
        return;
    }
    
    // 根据选择的模型名称删除对应的模型
    if (ui.label_201->isVisible() && ui.label_201->text() == selectedModel) {
        ui.label_201->setVisible(false);
        ui.label_201->clear();
        ui.pushButton_201->setVisible(false);
        ui.pushButton_201->setEnabled(false);
        modelPath_201.clear();
    }
    else if (ui.label_202->isVisible() && ui.label_202->text() == selectedModel) {
        ui.label_202->setVisible(false);
        ui.label_202->clear();
        ui.pushButton_202->setVisible(false);
        ui.pushButton_202->setEnabled(false);
        modelPath_202.clear();
    }
    else if (ui.label_203->isVisible() && ui.label_203->text() == selectedModel) {
        ui.label_203->setVisible(false);
        ui.label_203->clear();
        ui.pushButton_203->setVisible(false);
        ui.pushButton_203->setEnabled(false);
        modelPath_203.clear();
    }
    else if (ui.label_204->isVisible() && ui.label_204->text() == selectedModel) {
        ui.label_204->setVisible(false);
        ui.label_204->clear();
        ui.pushButton_204->setVisible(false);
        ui.pushButton_204->setEnabled(false);
        modelPath_204.clear();
    }
    
    QMessageBox::information(this, "成功", "模型删除成功！");
    writeLog("删除模型", true, currentUsername, "删除模型: " + selectedModel);
}