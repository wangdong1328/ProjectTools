#include "CustomTestWidget.h"
#include "ui_CustomTestWidget.h"
#include <QAbstractItemView>
#include <QJsonArray>
#include <QLineEdit>

CustomTestWidget::CustomTestWidget(QJsonObject obj, QWidget* parent) : QWidget(parent), ui(new Ui::CustomTestWidget)
{
    ui->setupUi(this);

    ui->comboBox->setPlaceholderText(obj["desc"].toString());

    connect(ui->comboBox, &QComboBox::activated, this, [&](int index) {
        ui->comboBox->setCurrentIndex(-1);
    });

    QJsonArray jsonArray = obj["items"].toArray();

    for (int i = 0; i < jsonArray.size(); ++i)
    {
        QJsonObject itemObj = jsonArray.at(i).toObject();

        QString strTemp = "";
        if ("kill" == itemObj["type"].toString())
        {
            strTemp = QString("[signal]: %1").arg(itemObj["value"].toString());
        }
        else if ("key" == itemObj["type"].toString())
        {
            strTemp = QString("[sleep]: %1").arg(itemObj["value"].toString());
        }

        ui->comboBox->addItem(QString("[%1]: %2 ;%3 ;[com_alias]: %4")
                                  .arg(itemObj["type"].toString(), itemObj["desc"].toString(), strTemp,
                                       itemObj["com_alias"].toString()));
    }
}

CustomTestWidget::~CustomTestWidget()
{
    delete ui;
}
