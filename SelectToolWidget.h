#pragma once

#include <QWidget>
#include "ui_SelectToolWidget.h"
#include <QCheckBox>
#include <QStringList>
QT_BEGIN_NAMESPACE
namespace Ui { class SelectToolWidgetClass; };
QT_END_NAMESPACE

class SelectToolWidget : public QWidget
{
	Q_OBJECT

public:
signals:
	void SelectToolSignal();
	// 自定义信号，传递选中的 QCheckBox 项
	void selectedItemsChanged(const QStringList& items);

public:
	SelectToolWidget(QWidget *parent = nullptr);
	~SelectToolWidget();
	void SelectTool();


public slots:
	void checkstatechange();
	void onRejected();

private:
	Ui::SelectToolWidgetClass *ui;
	QStringList selectedItems;  // 保存选中的 QCheckBox 的文本
};
