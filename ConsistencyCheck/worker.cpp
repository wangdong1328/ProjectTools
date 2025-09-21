#include "config.h"
#include "worker.h"
#include <QCoreApplication>
#include <QDebug>
#include <QDirIterator>
#include <QThread>
#include "global.h"
#include <QProcess>
#include <QAxObject>
#include <QDir>

Worker::Worker()
{
    m_strCurrentDirPath = Config::GetInstance().GetValue("CodePath", "currentCodePath", "").toString();
    m_strPreviousDirPath = Config::GetInstance().GetValue("CodePath", "previousCodePath", "").toString();
    m_strCompareToolPath = Config::GetInstance().GetValue("CompareTool", "comparePath", "").toString();
}

Worker::~Worker()
{
}

void Worker::run()
{
    if (m_strPreviousDirPath.isEmpty() || m_strCurrentDirPath.isEmpty())
    {
        emit ErrorSignal(static_cast<int>(EErrorCode::ERROR_EMPTY));
        return;
    }

    QStringList lstFilePaths;
    ListFilesInDirectory(m_strCurrentDirPath, lstFilePaths);

    // 报告总数
    emit ReportTotalSignal(lstFilePaths.size());

    QString strReportPath = QCoreApplication::applicationDirPath() + QDir::separator() + "results";
    QDir dir(strReportPath);
    if (!dir.exists())
    {
        dir.mkpath(strReportPath);
    }

    for (int iIndex = 0; iIndex < lstFilePaths.size(); ++iIndex)
    {
        if (GenerateReport(lstFilePaths.at(iIndex), strReportPath))
        {
            ConversionReport(QDir::toNativeSeparators(strReportPath));

            emit CurrentFinishedReportSignal(QDir::toNativeSeparators(strReportPath));
        }
    }

    emit AllReportFinishedSignal();
}

void Worker::ListFilesInDirectory(const QString& strDirPath, QStringList& lstFilePaths,
                                  bool bRecursive /*= true*/)
{
    QDirIterator it(strDirPath, CompareRules(), QDir::Files | QDir::NoDotAndDotDot,
                    bRecursive ? QDirIterator::Subdirectories : QDirIterator::NoIteratorFlags);

    while (it.hasNext())
    {
        it.next();

        // 保留符合条件的文件路径
        QString strFilePath = it.filePath();
        if (!FilterRules(strFilePath))
        {
            lstFilePaths.append(strFilePath);
        }
    }
}

QStringList Worker::CompareRules()
{
    // 设置需要保留的文件后缀过滤器
    QStringList filters;

    // 比较文件规则
    if ("1" == Config::GetInstance().GetValue("CompareRule", "cSuffix", "0").toString())
    {
        filters << "*.c";
    }

    if ("1" == Config::GetInstance().GetValue("CompareRule", "hSuffix", "0").toString())
    {
        filters << "*.h";
    }

    if ("1" == Config::GetInstance().GetValue("CompareRule", "cppSuffix", "0").toString())
    {
        filters << "*.cpp";
    }

    QString strOtherSuffix = Config::GetInstance().GetValue("CompareRule", "otherSuffix", "").toString();
    if (!strOtherSuffix.isEmpty())
    {
        QStringList lstData = strOtherSuffix.split(',');

        for (int iIndex = 0; iIndex < lstData.size(); ++iIndex)
        {
            filters << "*." << lstData.at(iIndex);
        }
    }

    return filters;
}

bool Worker::FilterRules(const QString& strFilePath)
{
    QFileInfo fileInfo(strFilePath);

    if ("1" == Config::GetInstance().GetValue("CompareRule", "uiFilter", "0").toString())
    {
        if (fileInfo.fileName().startsWith("ui"))
        {
            return true;
        }
    }

    if ("1" == Config::GetInstance().GetValue("CompareRule", "mocFilter", "0").toString())
    {
        if (fileInfo.fileName().startsWith("moc"))
        {
            return true;
        }
    }

    QString strOtherFilter = Config::GetInstance().GetValue("CompareRule", "otherFilter", "").toString();
    if (!strOtherFilter.isEmpty())
    {
        QStringList lstData = strOtherFilter.split(',');

        for (int iIndex = 0; iIndex < lstData.size(); ++iIndex)
        {
            if (0 == fileInfo.fileName().compare(lstData[iIndex]))
            {
                return true;
            }
        }
    }

    return false;
}

bool Worker::GenerateReport(const QString& strFilePath, QString& strReportPath)
{
    // 获取相对路径
    QString strTempPath = strFilePath;
    QString strPreviousPath = strTempPath.replace(m_strCurrentDirPath, m_strPreviousDirPath);

    QFileInfo fileInfo(strFilePath);
    strReportPath += QDir::separator() + fileInfo.baseName() + ".xlsx";

    QProcess process;
    process.start(m_strCompareToolPath,
                  QStringList() << "@compare.txt" << strFilePath << strPreviousPath << strReportPath);

    if (process.waitForFinished())
    {
        // 获取退出码
        int exitCode = process.exitCode();
        qDebug() << "退出码:" << exitCode;
    }
    else
    {
        qDebug() << "命令执行超时或失败";
    }

    return true;
}

void Worker::ConversionReport(const QString& strReportPath)
{
    // 初始化 Excel 应用程序
    QAxObject excel("Excel.Application");
    if (excel.isNull())
    {
        qDebug() << "无法启动 Excel 应用程序，请确保已安装 Excel";
    }

    // 隐藏 Excel 窗口（可选）
    excel.setProperty("Visible", false);

    // 获取工作簿集合
    QAxObject* workbooks = excel.querySubObject("Workbooks");
    if (!workbooks)
    {
        qDebug() << "无法获取工作簿集合";
        excel.dynamicCall("Quit()");
    }

    // 打开输入文件
    QAxObject* workbook = workbooks->querySubObject("Open(const QString&)", strReportPath);
    if (!workbook)
    {
        qDebug() << "无法打开文件:" << strReportPath;
        workbooks->clear();
        excel.dynamicCall("Quit()");
    }

    // 保存为 xlsx 格式（FileFormat=51）
    // 第二个参数 51 对应 Excel 的 xlsx 格式
    bool saveSuccess = workbook->dynamicCall("SaveAs(const QString&, int)", strReportPath, 51).toBool();

    if (!saveSuccess)
    {
        qDebug() << "文件保存失败:" << strReportPath;
    }

    // 关闭工作簿和 Excel 应用
    workbook->dynamicCall("Close()");
    excel.dynamicCall("Quit()");

    // 释放资源
    delete workbook;
    delete workbooks;
}
