#include "ConfigSerialDialog.h"
#include <QMessageBox>
#include "CommManager.h"
#include "ui_ConfigSerialDialog.h"

ConfigSerialDialog::ConfigSerialDialog(QWidget* parent) : QDialog(parent), ui(new Ui::ConfigSerialDialog)
{
    ui->setupUi(this);

    Init();

    connect(ui->pushButton_open, &QPushButton::clicked, this, [&]() {
        QString strPortName = ui->comboBox_serial->currentData().toString();
        qint32 iBaudRate = ui->comboBox_baudrate->currentData().toInt();
        QSerialPort::DataBits dataBit = ui->comboBox_data->currentData().value<QSerialPort::DataBits>();
        QSerialPort::Parity parity = ui->comboBox_verify->currentData().value<QSerialPort::Parity>();
        QSerialPort::StopBits stopBit = ui->comboBox_stop->currentData().value<QSerialPort::StopBits>();

        QString strComAlias = ui->comboBox_serial_alias->currentText();

        if (CommManager::GetInstance().OpenSerial(strPortName, iBaudRate, dataBit, parity, stopBit,
                                                  strComAlias))
        {
            QMessageBox msgBox(QMessageBox::Information, "提示", "串口打开成功！ ");
            msgBox.setStandardButtons(QMessageBox::NoButton);
            QPushButton* pOkButton = msgBox.addButton("确认", QMessageBox::AcceptRole);
            pOkButton->setMinimumWidth(100);
            msgBox.exec();

            QDialog::accept();
        }
        else
        {
            QMessageBox msgBox(QMessageBox::Critical, "错误", "串口打开失败！ ");
            msgBox.setStandardButtons(QMessageBox::NoButton);
            QPushButton* pOkButton = msgBox.addButton("确认", QMessageBox::AcceptRole);
            pOkButton->setMinimumWidth(100);
            msgBox.exec();

            QDialog::reject();
        }
    });

    connect(ui->pushButton_close, &QPushButton::clicked, this, [&]() {
        QString strComAlias = ui->comboBox_serial_alias->currentText();
        CommManager::GetInstance().CloseSerial(strComAlias);
        QDialog::reject();
    });
}

ConfigSerialDialog::~ConfigSerialDialog()
{
    delete ui;
}

void ConfigSerialDialog::Init()
{
    // 获取支持的波特率
    QList<qint32> lstBaudRates = QSerialPortInfo::standardBaudRates();
    for (int iIndex = 0; iIndex < lstBaudRates.size(); ++iIndex)
    {
        ui->comboBox_baudrate->addItem(QString::number(lstBaudRates.at(iIndex)), lstBaudRates.at(iIndex));
    }

    ui->comboBox_baudrate->setCurrentText("115200");

    // 数据位QSerialPort::Data8
    ui->comboBox_data->addItem("5", QSerialPort::Data5);
    ui->comboBox_data->addItem("6", QSerialPort::Data6);
    ui->comboBox_data->addItem("7", QSerialPort::Data7);
    ui->comboBox_data->addItem("8", QSerialPort::Data8);
    ui->comboBox_data->setCurrentText("8");

    // 停止位
    ui->comboBox_stop->addItem("1", QSerialPort::OneStop);
    ui->comboBox_stop->addItem("1.5", QSerialPort::OneAndHalfStop);
    ui->comboBox_stop->addItem("2", QSerialPort::TwoStop);
    ui->comboBox_stop->setCurrentText("1");

    // 校验位
    ui->comboBox_verify->addItem("NONE", QSerialPort::NoParity);
    ui->comboBox_verify->addItem("EVEN", QSerialPort::EvenParity);
    ui->comboBox_verify->addItem("ODD", QSerialPort::OddParity);
    ui->comboBox_verify->addItem("SPACE", QSerialPort::SpaceParity);
    ui->comboBox_verify->addItem("MARK", QSerialPort::MarkParity);
    ui->comboBox_verify->setCurrentText("NONE");
}

void ConfigSerialDialog::showEvent(QShowEvent* event)
{
    // 加载串口
    ui->comboBox_serial->clear();
    QList<QSerialPortInfo> lstSerialPorts = QSerialPortInfo::availablePorts();
    for (const QSerialPortInfo& info : std::as_const(lstSerialPorts))
    {
        ui->comboBox_serial->addItem(info.portName() + ":" + info.description(), info.portName());
    }
}
