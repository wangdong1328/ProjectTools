#ifndef CONFIGSERIALDIALOG_H
#define CONFIGSERIALDIALOG_H

#include <QDialog>
#include <QSerialPort>
#include <QSerialPortInfo>

namespace Ui
{
class ConfigSerialDialog;
}

class ConfigSerialDialog : public QDialog
{
    Q_OBJECT

public:
    explicit ConfigSerialDialog(QWidget* parent = nullptr);
    ~ConfigSerialDialog();

    // QWidget interface
protected:
    void showEvent(QShowEvent* event) override;

private:
    void Init();

private:
    Ui::ConfigSerialDialog* ui;
    // 串口
    QSerialPort* m_pSerialPort { nullptr };
};

#endif   // CONFIGSERIALDIALOG_H
