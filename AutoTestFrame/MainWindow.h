#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "CommManager.h"
#include "CustomTestWidget.h"
#include "EditTestItemDialog.h"

#include <QLabel>
#include <QMainWindow>
#include <QList>
#include <QTimer>
#include <QVector>
#include <QMessageBox>
#include <QStandardItemModel>

QT_BEGIN_NAMESPACE
namespace Ui
{
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget* parent = nullptr);
    ~MainWindow();

private:
    /**
     * @brief 初始化
     * @return 
     */
    bool Init();

    /**
     * @brief 初始化信号槽
     */
    void InitSignalSlot();

    /**
     * @brief 丢弃测试序列
     */
    void DiscardTestSequence();

    /**
     * @brief 加载测试序列
     *
     * @param jsonDoc
     * @return
     */
    bool LoadTestSequence(QJsonDocument jsonDoc);

    /**
     * @brief 消息窗户
     *
     * @param strTitle
     * @param strContent
     */
    void MessageBox(QMessageBox::Icon icon, const QString& strTitle, const QString& strContent);

    /**
     * @brief 清理
     */
    void Clear();

    // QWidget interface
protected:
    virtual void showEvent(QShowEvent* event) override;

    // QObject interface
public:
    bool eventFilter(QObject* watched, QEvent* event) override;

private slots:
    // 编辑测试项槽函数
    void OnEditTestItemSlot(QJsonObject obj);
    // 返回测试按钮点击
    void OnReturnButtonClickSlot(bool bCheck);
    // 加载序列按钮点击
    void OnLoadSequenceButtonClickSlot(bool bCheck);
    // 开始测试按钮点击
    void OnStartTestClickSlot(bool bCheck);
    // 消息指令槽函数
    void OnMsgCmdSlot(EMsgType eMsgType, QByteArray ba);
    // 准备下一项测试
    void OnNextItemTestSlot(bool);
    // 编辑测试序列
    void OnEditTestSequenceSlot();
    // 保存测试序列槽函数
    bool OnSaveTestSequenceSlot();

private:
    Ui::MainWindow* ui;
    // 串口状态状态栏
    QLabel* m_pSerialStateStatusBar;
    // Json结构
    QList<QJsonObject> lstJsonObject;
    // 编辑窗口
    EditTestItemDialog* m_pEditItemDialog { nullptr };
    // 测试项
    QVector<CustomTestWidget*> m_vctCustomTestWidget;
    // 测试项模型
    QStandardItemModel* m_pTestItemModel { nullptr };
    // 指令显示模型
    QStandardItemModel* m_pTestCmdModel { nullptr };
};
#endif   // MAINWINDOW_H
