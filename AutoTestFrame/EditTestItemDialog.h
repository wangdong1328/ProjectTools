#ifndef EDITTESTITEMDIALOG_H
#define EDITTESTITEMDIALOG_H

#include <QDialog>
#include <QJsonObject>
#include <QList>

namespace Ui { class EditTestItemDialog; }

class EditTestItemDialog : public QDialog
{
    Q_OBJECT

public:
    explicit EditTestItemDialog(QWidget* parent = nullptr);
    ~EditTestItemDialog();

    // 清理
    void Clear();

private:
    // 初始化
    void Init();
    // 完成编辑
    bool CompleteEdit();

private slots:
    // 测试项点击
    void OnTestItemClickedSlot();

signals:
    void SendTestItemSignal(QJsonObject obj);

private:
    Ui::EditTestItemDialog* ui;
    // 存储测试按钮
    QList<QPushButton*> m_lstTestItems;
};

#endif   // EDITTESTITEMDIALOG_H
