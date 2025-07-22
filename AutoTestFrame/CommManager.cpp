#include "CommManager.h"
#include "TestItem.h"
#include <QDebug>

CommManager::~CommManager() {}

CommManager& CommManager::GetInstance()
{
    static CommManager instance;
    return instance;
}

bool CommManager::Init()
{
    m_mapCmdTypeName["key"] = 0x01;
    m_mapCmdTypeName["clear"] = 0x02;
    m_mapCmdTypeName["get"] = 0x03;
    m_mapCmdTypeName["kill"] = 0x04;
    m_mapCmdTypeName["see"] = 0x05;

    // 互换 m_mapKeyNameValue
    m_mapNameValue["警惕"] = 0x01;
    m_mapNameValue["解锁"] = 0x02;
    m_mapNameValue["缓解"] = 0x03;
    m_mapNameValue["向前/1"] = 0x04;
    m_mapNameValue["调车/2"] = 0x05;
    m_mapNameValue["车位/3"] = 0x06;
    m_mapNameValue["进路号/4"] = 0x07;
    m_mapNameValue["定标/5"] = 0x08;
    m_mapNameValue["向后/6"] = 0x09;
    m_mapNameValue["开车/7"] = 0x0A;
    m_mapNameValue["自动校正/8"] = 0x0B;
    m_mapNameValue["出入库/9"] = 0x0C;
    m_mapNameValue["巡检/0"] = 0x0D;
    m_mapNameValue["查询"] = 0x0E;
    m_mapNameValue["向上"] = 0x0F;
    m_mapNameValue["向下"] = 0x10;
    m_mapNameValue["向左"] = 0x11;
    m_mapNameValue["向右"] = 0x12;
    m_mapNameValue["转储"] = 0x13;
    m_mapNameValue["设定"] = 0x14;
    m_mapNameValue["确认"] = 0x15;

    // kill 相关内容
    m_mapNameValue["dmi应用程序"] = 0x01;
    m_mapNameValue["dmi守护进程"] = 0x02;

    return true;
}

bool CommManager::OpenSerial(QString strPortName, qint32 iBaudRate, QSerialPort::DataBits dataBit,
                             QSerialPort::Parity parity, QSerialPort::StopBits stopBit, QString strComAlias)
{
    bool bRet = false;

    auto iter = m_mapComAliasSerial.find(strComAlias);
    if (iter != m_mapComAliasSerial.end())
    {
        bRet = iter.value()->Open(strPortName, iBaudRate, dataBit, parity, stopBit);
    }
    else
    {
        if (!strComAlias.isEmpty())
        {
            // 串口通信
            SerialComm* pSerialComm = new SerialComm();
            bRet = pSerialComm->Open(strPortName, iBaudRate, dataBit, parity, stopBit);
            m_mapComAliasSerial[strComAlias] = pSerialComm;
        }
    }

    return bRet;
}

void CommManager::CloseSerial(const QString& strSerilAlias)
{
    auto iter = m_mapComAliasSerial.find(strSerilAlias);
    if (iter != m_mapComAliasSerial.end())
    {
        if (iter.value())
        {
            iter.value()->Close();
        }
    }
}

bool CommManager::Send(const QString& strSerilAlias, const QString& strMsg)
{
    bool bRet = false;

    QByteArray ba;
    if (ConverSendProtocal(strMsg, ba))
    {
        auto iter = m_mapComAliasSerial.find(strSerilAlias);

        if (iter != m_mapComAliasSerial.end())
        {
            if (iter.value() && iter.value()->Send(ba))
            {
                m_queueSendMsg.enqueue(ba);
                emit ShowMsgCmdSignal(ESEND_MSG, ba);

                bRet = true;
            }
        }
    }

    return bRet;
}

void CommManager::Recv(const QByteArray& baData)
{
    m_buffer.append(baData);
    emit ShowMsgCmdSignal(ERECV_MSG, baData);

    // 回复数据格式为： 0x7f2(2) + 长度(2) + 命令(1) + 内容(n) + CRC校验(2)
    if (m_buffer.size() > HEAD_TOTAL_LENGTH)
    {
        QDataStream recvStream(m_buffer);
        recvStream.setVersion(QDataStream::Qt_4_8);
        recvStream.setByteOrder(QDataStream::LittleEndian);

        unsigned short usDataHead = 0;
        unsigned short usDataLength = 0;

        recvStream >> usDataHead >> usDataLength;

        if (DMI_TO_PC == usDataHead)
        {
            if ((m_buffer.size() - HEAD_TOTAL_LENGTH) >= usDataLength)
            {
                unsigned short usCrcValue = 0;
                memcpy(&usCrcValue, m_buffer.data() + HEAD_TOTAL_LENGTH + usDataLength - 2,
                       sizeof(unsigned short));

                if (usCrcValue ==
                    CalcCrc16((unsigned char*)m_buffer.data(), HEAD_TOTAL_LENGTH + usDataLength - 2))
                {
                    if (m_queueSendMsg.size() > 0)
                    {
                        // 校验CRC
                        QByteArray baSendMsg = m_queueSendMsg.back();
                        if (baSendMsg.at(4) == m_buffer.at(4))
                        {
                            if (0xAA == (m_buffer.at(5) & 0xFF))
                            {
                                emit NextItemSignal(true);
                            }
                            else if (0x55 == (m_buffer.at(5) & 0xFF))
                            {
                                emit NextItemSignal(false);
                            }

                            m_queueSendMsg.dequeue();
                        }
                    }
                    m_buffer.remove(0, HEAD_TOTAL_LENGTH + usDataLength);
                }
                else
                {
                    qDebug() << "Crc verify failed, data is " << m_buffer;
                    m_buffer.clear();
                }
            }
        }
        else
        {
            qDebug() << "Recv data error, data is: " << baData.toHex(' ');
            m_buffer.clear();
        }
    }
}

bool CommManager::IsSerialOpen()
{
    bool bRet = true;

    for (auto iter = m_mapComAliasSerial.begin(); iter != m_mapComAliasSerial.end(); ++iter)
    {
        if (iter.value())
        {
            bRet &= iter.value()->IsOpen();
        }
    }
    return bRet;
}

void CommManager::Clear() { m_queueSendMsg.clear(); }

bool CommManager::ConverSendProtocal(const QString& strMsg, QByteArray& ba)
{
    if (strMsg.isEmpty())
    {
        return false;
    }

    QStringList lstData = strMsg.trimmed().simplified().split(" ");
    if (lstData.size() != 3)
    {
        return false;
    }

    ba.clear();
    QMap<QString, int>::Iterator iter = m_mapCmdTypeName.find(lstData[0]);
    if (iter != m_mapCmdTypeName.end())
    {
        QMap<QString, int>::Iterator iterkey = m_mapNameValue.find(lstData[1]);
        if (iterkey != m_mapNameValue.end())
        {

            QDataStream dataStream(&ba, QIODevice::WriteOnly);
            dataStream.setVersion(QDataStream::Qt_4_8);
            dataStream.setByteOrder(QDataStream::LittleEndian);

            // 添加指令头
            dataStream << static_cast<qint16>(PC_TO_DMI);
            // 添加数据长度
            unsigned short usLength = 5;
            dataStream << usLength;

            // 添加指令类型
            dataStream << static_cast<qint8>(iter.value());

            // 添加具体操作
            dataStream << static_cast<qint8>(iterkey.value());
            // 添加值
            dataStream << static_cast<qint8>(lstData[2].toUInt());
            // 添加crc
            dataStream << CalcCrc16((unsigned char*)ba.data(), ba.size());
        }
        else
        {
            qDebug() << "Unknown cmd type " << iterkey.key();

            return false;
        }
    }
    else
    {
        qDebug() << "Not find cmd type" << iter.key();
        return false;
    }

    return true;
}

unsigned short CommManager::CalcCrc16(unsigned char* pData, unsigned int uiLength)
{
    unsigned short usCrc = 0;
    const unsigned short usInitValue = 0x1021;

    for (int iIndex = 0; iIndex < uiLength; ++iIndex)
    {
        usCrc ^= pData[iIndex] << 8;

        for (int jIndex = 0; jIndex < 8; ++jIndex)
        {
            if (usCrc & 0x8000)
            {
                usCrc = (usCrc << 1) ^ usInitValue;
            }
            else
            {
                usCrc <<= 1;
            }
        }
    }

    return usCrc;
}

CommManager::CommManager(QObject* parent) : QObject(parent)
{
    Init();
}
