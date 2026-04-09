#pragma once

#include <QWidget>
#include "ui_SettingItem.h"

enum class ItemType
{
	Switch,
	ComboBox,
	ProcessBar,
	TextEdit
};

class SettingItem : public QWidget
{
	Q_OBJECT

public:
	SettingItem(QWidget *parent = nullptr);
	~SettingItem();
	SettingItem(QString strName, QWidget* parent = nullptr, ItemType itemtype = ItemType::Switch);
private:
	void InitUi();

private:
	Ui::SettingItemClass ui;
};
