#pragma once
#include <QMouseEvent>
#include <QPainter>
#include <opencv2/opencv.hpp>
#include <QLabel>

class ImageLabel : public QLabel
{
    Q_OBJECT
public:
     ImageLabel(QWidget* parent = nullptr) : QLabel(parent) {}

signals:
    void mousePressed(QPoint);

protected:
    void mousePressEvent(QMouseEvent* event) override {
        if (event->button() == Qt::LeftButton) {
            emit mousePressed(event->pos());  // 发射信号，传递鼠标点击的坐标
        }
        QLabel::mousePressEvent(event);
    }
};


