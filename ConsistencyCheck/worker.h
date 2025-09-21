/**
 * @file    : worker.h
 * @author  : wangdong (wangdong1328@163.com)
 * @brief   : 具体工作的线程
 * @version : 0.1
 * @date    : 2025/9/14
 *
 * @copyright Copyright (c) 2025
 *
 **********************************************************
 *
 * @Attention   :
 * @par 修改日志:
 * <table>
 * <tr><th>Date       <th>Version   <th>Author       <th>Description
 * <tr><td>2025-09-14 <td>1.0       <td>wangdong     <td>创建初始版本
 * </table>
 *
 */
#ifndef WORKER_H
#define WORKER_H

#include <QObject>
#include <QRunnable>

class Worker final : public QObject, public QRunnable
{
    Q_OBJECT

public:
    explicit Worker();
    ~Worker();

    // QRunnable interface
public:
    void run() override;

signals:
    // 报告总数信号
    void ReportTotalSignal(unsigned int uiCount);
    // 当前已生成报告路径信号
    void CurrentFinishedReportSignal(QString strReportPath);
    // 所有报告生成完成信号
    void AllReportFinishedSignal();
    // 执行异常信号
    void ErrorSignal(int);

private:
    // 列出目录下所有的文件
    void ListFilesInDirectory(const QString& strDirPath, QStringList& lstFilePaths, bool bRecursive = true);
    // 设置需要保留的文件后缀过滤器
    QStringList CompareRules();
    // 排除特殊文件
    bool FilterRules(const QString& strFilePath);
    // 生成报告
    bool GenerateReport(const QString& strFilePath, QString& strReportPath);
    // 转换报告格式
    void ConversionReport(const QString& strReportPath);

private:
    QString m_strCurrentDirPath { "" };
    QString m_strPreviousDirPath { "" };
    QString m_strCompareToolPath { "" };
};

#endif //WORKER_H
