#pragma once

#include <QWidget>
#include <QString>
#include "ui_ToolItem.h"
#include "IFilter.h"

class ToolItem : public QWidget
{
	Q_OBJECT
public:
signals:
	void selectSignal(ToolItem* p);
	void stateChanged(QString name, bool state);  // 自定义信号，用于状态变化

public:
	ToolItem(QWidget *parent, IItem *item);
	~ToolItem();

	//void updateUi(IItem* item);
	void updateUi(std::string name, bool state);
	std::string Getname();
	void mousePressEvent(QMouseEvent* event);

public slots:
	void clearSelectSlot();
	void selectSlot();
	void onStateChanged();

private:
	Ui::ToolItem ui;
	std::string _name;
};
