#ifndef SERIALCOMM_H
#define SERIALCOMM_H

#include <QSerialPort>
#include <QThread>

class SerialComm : public QThread
{
    Q_OBJECT

  public:
    SerialComm();

    /**
     * @brief OpenSerial 打开串口
     */
    bool Open(QString strPortName, qint32 iBaudRate, QSerialPort::DataBits dataBit,
              QSerialPort::Parity parity, QSerialPort::StopBits stopBit);

    /**
     * @brief 关闭串口
     */
    void Close();

    /**
     * @brief 发送消息
     *
     * @param ba
     * @return
     */
    bool Send(const QByteArray& ba);

    /**
     * @brief 是否打开
     *
     * @return
     */
    bool IsOpen();

  private slots:
    // 读取数据槽函数
    void OnReadyReadSlot();
    //  错误槽函数
    void OnErrorOccuredSlot(QSerialPort::SerialPortError error);

private:
    QSerialPort* m_pSerialPort {nullptr};
};

#endif   // SERIALCOMM_H
