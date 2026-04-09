#include "SelectToolWidget.h"

SelectToolWidget::SelectToolWidget(QWidget *parent)
	: QWidget(parent)
	, ui(new Ui::SelectToolWidgetClass())
{
	ui->setupUi(this);
	connect(ui->buttonBox, &QDialogButtonBox::accepted, this, &SelectToolWidget::checkstatechange);
	connect(ui->buttonBox, &QDialogButtonBox::rejected, this, &SelectToolWidget::onRejected);


}

void SelectToolWidget::checkstatechange()
{
    selectedItems.clear();
    
    // 遍历复选框
    for (int i = 1; i <= 100; ++i)
    {
        // 动态获取 QCheckBox 对象
        QCheckBox* checkBox = findChild<QCheckBox*>(QString("checkBox_%1").arg(i));

        if (checkBox) {
            if (checkBox->isChecked()) {
                selectedItems.append(checkBox->text());  
            }
        }
    }

    emit selectedItemsChanged(selectedItems);
    // 关闭窗口
    close();
}

void SelectToolWidget::onRejected()
{
    // 关闭窗口
    close();
}





SelectToolWidget::~SelectToolWidget()
{
	delete ui;
}

void SelectToolWidget::SelectTool() {
	
}
