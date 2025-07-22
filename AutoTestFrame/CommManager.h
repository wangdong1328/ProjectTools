#ifndef COMMMANAGER_H
#define COMMMANAGER_H

#include "SerialComm.h"

#include <QObject>
#include <QMap>
#include <QQueue>

enum EMsgType
{
    ERECV_MSG = 0x01,   // 接收消息
    ESEND_MSG = 0x02    // 发送消息
};

class CommManager : public QObject
{
    Q_OBJECT

public:
    ~CommManager();
    CommManager(const CommManager&) = delete;
    CommManager& operator=(const CommManager&) = delete;

    static CommManager& GetInstance();

    /**
     * @brief OpenSerial 打开串口
     */
    bool OpenSerial(QString strPortName, qint32 iBaudRate, QSerialPort::DataBits dataBit,
                    QSerialPort::Parity parity, QSerialPort::StopBits stopBit, QString strComAlias = "");

    /**
     * @brief 关闭串口
     *
     * @param strSerilAlias
     */
    void CloseSerial(const QString& strSerilAlias);

    /**
     * @brief Send
     *
     * @param strSerilAlias 串口别名
     * @param strMsg 消息
     * @return
     */
    bool Send(const QString& strSerilAlias, const QString& strMsg);

    /**
     * @brief 接收消息
     *
     * @param baData, 消息内容

     */
    void Recv(const QByteArray& baData);

    /**
     * @brief 串口是否打开
     * @return
     */
    bool IsSerialOpen();

    /**
     * @brief 清理数据
     */
    void Clear();

  private:
    bool Init();

    // 转换发送消息

    /**
     * @brief 转换发送协议
     *
     * @param strMsg
     * @param ba
     * @return
     */
    bool ConverSendProtocal(const QString& strMsg, QByteArray& ba);

    /**
     * @brief CalcCrc16
     *
     * @param pData
     * @param uiLength
     * @return
     */
    static unsigned short CalcCrc16(unsigned char* pData, unsigned int uiLength);

  signals:
    void ShowMsgCmdSignal(EMsgType, QByteArray);
    // 下一项测试信号
    void NextItemSignal(bool bResult);

  private:
    CommManager(QObject* parent = nullptr);

    // 指令类型与名称的映射表
    QMap<QString, int> m_mapCmdTypeName;
    // 名称 值与按键名称的映射表
    QMap<QString, int> m_mapNameValue;
    // 发送消息对垒
    QQueue<QByteArray> m_queueSendMsg;
    // 串口别名与串口指针对应表
    QMap<QString, SerialComm*> m_mapComAliasSerial;

    // 数据缓冲
    QByteArray m_buffer;
};

#endif   // COMMMANAGER_H
