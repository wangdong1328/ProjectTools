#ifndef CUSTOMTESTWIDGET_H
#define CUSTOMTESTWIDGET_H

#include <QJsonObject>
#include <QWidget>

namespace Ui
{
class CustomTestWidget;
}

class CustomTestWidget : public QWidget
{
    Q_OBJECT

public:
    explicit CustomTestWidget(QJsonObject obj, QWidget* parent = nullptr);
    ~CustomTestWidget();

private:
    Ui::CustomTestWidget* ui;
};

#endif   // CUSTOMTESTWIDGET_H
