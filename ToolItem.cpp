#include "ToolItem.h"


ToolItem::ToolItem(QWidget *parent, IItem* item)
	: QWidget(parent),_name(item->name)
{
	ui.setupUi(this);
	updateUi(item->name,item->state); 
	connect(ui.checkbox, &QCheckBox::stateChanged, this, &ToolItem::onStateChanged);
}

std::string ToolItem::Getname() {

	return _name;
}

ToolItem::~ToolItem()
{

}

void ToolItem::onStateChanged()
{
	emit stateChanged(ui.m_name->text(),ui.checkbox->isChecked());  // 发射信号
}
//void ToolItem::updateUi(IItem* item) {
//	ui.m_index->setText(std::to_string(item->id).c_str());
//	ui.m_name->setText(item->name.c_str());
//	
//}

void ToolItem::updateUi(std::string name, bool state) {
	ui.m_name->setText(name.c_str());
	ui.checkbox->setChecked(state);
}

void ToolItem::mousePressEvent(QMouseEvent* event) {
	emit selectSignal(this);
}

void ToolItem::clearSelectSlot() {
	ui.widget->setStyleSheet("background-color:white");
}

void ToolItem::selectSlot() {
	ui.widget->setStyleSheet("background-color:lightblue");
}