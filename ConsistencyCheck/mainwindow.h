/**
 * @file    : mainwindow.h
 * @author  : wangdong (wangdong1328@163.com)
 * @brief   :
 * @version : 0.1
 * @date    : 2025-09-07
 *
 * @copyright Copyright (c) 2025
 *
 **********************************************************
 *
 * @Attention   :
 * @par 修改日志:
 * <table>
 * <tr><th>Date       <th>Version   <th>Author       <th>Description
 * <tr><td>2025-09-07 <td>1.0       <td>wangdong     <td>创建初始版本
 * </table>
 *
 */
#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QLabel>
#include <QMainWindow>
#include <QThread>
#include "worker.h"

QT_BEGIN_NAMESPACE

namespace Ui
{
class MainWindow;
}

QT_END_NAMESPACE

class MainWindow final : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);
    ~MainWindow() override;

private:
    // 初始化
    void Init();
    // 状态栏初始化
    void InitStatusBar();

private slots:
    /**
     * @brief 选择先前的源代码路径
     */
    void OnPreviousSlot();

    /**
     * @brief 选择当前的源代码路径
     */
    void OnCurrentSlot();

    /**
     * @brief 开始生成报告点击
     */
    void OnStartSlot(bool bStart);

private:
    Ui::MainWindow* ui;

    // 状态栏三个区域的标签
    QLabel* m_pTotalReportsLabel;   // 左边：报告总数
    QLabel* m_pStatusLabel;         // 中间：当前状态
    QLabel* m_pTimeElapsedLabel;    // 右边：执行用时
    // 状态列表
    QStringList m_lstStatusOptions;

    QElapsedTimer m_clsElapsedTimer;   // 用来计算执行时间
};
#endif   // MAINWINDOW_H
