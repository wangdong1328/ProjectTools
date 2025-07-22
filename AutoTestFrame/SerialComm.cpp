#include "CommManager.h"
#include "SerialComm.h"
#include <QDebug>

SerialComm::SerialComm()
{
    m_pSerialPort = new QSerialPort(this);
    connect(m_pSerialPort, &QSerialPort::readyRead, this, &SerialComm::OnReadyReadSlot);
    connect(m_pSerialPort, &QSerialPort::errorOccurred, this, &SerialComm::OnErrorOccuredSlot);
}

bool SerialComm::Open(QString strPortName, qint32 iBaudRate, QSerialPort::DataBits dataBit,
                      QSerialPort::Parity parity, QSerialPort::StopBits stopBit)
{
    Close();
    m_pSerialPort->setPortName(strPortName);
    m_pSerialPort->setBaudRate(iBaudRate);
    m_pSerialPort->setDataBits(dataBit);
    m_pSerialPort->setParity(parity);
    m_pSerialPort->setStopBits(stopBit);

    return m_pSerialPort->open(QIODevice::ReadWrite);
}

void SerialComm::Close()
{
    if (m_pSerialPort->isOpen())
    {
        m_pSerialPort->close();
    }
}

bool SerialComm::Send(const QByteArray& ba)
{
    if (m_pSerialPort->isOpen())
    {
        qint64 bytesWritten = m_pSerialPort->write(ba);
        if (bytesWritten == -1)
        {
            qDebug() << "发送失败:" << m_pSerialPort->errorString();
            return false;
        }
        m_pSerialPort->waitForBytesWritten();
    }
    return true;
}

bool SerialComm::IsOpen() { return m_pSerialPort->isOpen(); }

void SerialComm::OnReadyReadSlot()
{
    // 读取所有可用数据
    CommManager::GetInstance().Recv(m_pSerialPort->readAll());
}

void SerialComm::OnErrorOccuredSlot(QSerialPort::SerialPortError error)
{
    if (error != QSerialPort::NoError)
    {
        qDebug() << "串口错误：" << m_pSerialPort->errorString();
    }
}
