#include "EditTestItemDialog.h"
#include "ui_EditTestItemDialog.h"

#include <QJsonArray>
#include <QJsonObject>
#include <QMessageBox>

EditTestItemDialog::EditTestItemDialog(QWidget* parent)
    : QDialog(parent)
    , ui(new Ui::EditTestItemDialog)
{
    ui->setupUi(this);

    Init();
}

EditTestItemDialog::~EditTestItemDialog()
{
    delete ui;
}

void EditTestItemDialog::Init()
{
    ui->lineEdit_sleep->setText("1");
    ui->comboBox_signals->setCurrentIndex(-1);
    ui->comboBox_alias->setCurrentIndex(0);

    // 按键测试项
    m_lstTestItems.append(ui->pushButton_ack);
    m_lstTestItems.append(ui->pushButton_unlock);
    m_lstTestItems.append(ui->pushButton_release);
    m_lstTestItems.append(ui->pushButton_num0);
    m_lstTestItems.append(ui->pushButton_num1);
    m_lstTestItems.append(ui->pushButton_num2);
    m_lstTestItems.append(ui->pushButton_num3);
    m_lstTestItems.append(ui->pushButton_num4);
    m_lstTestItems.append(ui->pushButton_num5);
    m_lstTestItems.append(ui->pushButton_num6);
    m_lstTestItems.append(ui->pushButton_num7);
    m_lstTestItems.append(ui->pushButton_num8);
    m_lstTestItems.append(ui->pushButton_num9);
    m_lstTestItems.append(ui->pushButton_query);
    m_lstTestItems.append(ui->pushButton_left);
    m_lstTestItems.append(ui->pushButton_down);
    m_lstTestItems.append(ui->pushButton_right);
    m_lstTestItems.append(ui->pushButton_up);
    m_lstTestItems.append(ui->pushButton_dump);
    m_lstTestItems.append(ui->pushButton_setting);
    m_lstTestItems.append(ui->pushButton_confirm);
    // kill 测试项
    m_lstTestItems.append(ui->pushButton_guard);
    m_lstTestItems.append(ui->pushButton_application);

    for (int iIndex = 0; iIndex < m_lstTestItems.count(); ++iIndex)
    {
        connect(m_lstTestItems[iIndex], &QPushButton::clicked, this, &EditTestItemDialog::OnTestItemClickedSlot);
    }

    connect(ui->pushButton_delete, &QPushButton::clicked, this, [&]() {
        QListWidgetItem* pCurrentItem = ui->listWidget_testItem->currentItem();
        if (pCurrentItem)
        {
            int row = ui->listWidget_testItem->row(pCurrentItem);

            // takeItem() 返回并移除项，需要手动删除
            delete ui->listWidget_testItem->takeItem(row);
        }
        else
        {
            QMessageBox msgBox(QMessageBox::Warning, "警告", "未选择测试项，无法删除! ");
            msgBox.setStandardButtons(QMessageBox::NoButton);
            QPushButton* pOkButton = msgBox.addButton("确认", QMessageBox::AcceptRole);
            pOkButton->setMinimumWidth(100);
            msgBox.exec();
        }
    });

    connect(ui->pushButton_insert, &QPushButton::clicked, this, [&]() {
        int currentRow = ui->listWidget_testItem->currentRow();
        ui->listWidget_testItem->insertItem(currentRow, "在当前选中位置插入的项目");
    });

    connect(ui->pushButton_append, &QPushButton::clicked, this, [&]() {
        ui->listWidget_testItem->setCurrentRow(-1);
    });

    // 退出编辑
    connect(ui->pushButton_exit, &QPushButton::clicked, this, [&]() {
        Clear();
        QDialog::reject();
    });

    // 完成编辑
    connect(ui->pushButton_complete, &QPushButton::clicked, this, [&]() {
        if (CompleteEdit())
        {
            QDialog::accept();
        }
    });
}

bool EditTestItemDialog::CompleteEdit()
{
    if (ui->lineEdit_desc->text().trimmed().isEmpty())
    {
        QMessageBox msgBox(QMessageBox::Warning, "警告", "必须输入测试序列描述! ");
        msgBox.setStandardButtons(QMessageBox::NoButton);
        QPushButton* pOkButton = msgBox.addButton("确认", QMessageBox::AcceptRole);
        pOkButton->setMinimumWidth(100);
        msgBox.exec();

        return false;
    }

    if (0 == ui->listWidget_testItem->count())
    {
        QMessageBox msgBox(QMessageBox::Warning, "警告", "未添加测试项! ");
        msgBox.setStandardButtons(QMessageBox::NoButton);
        QPushButton* pOkButton = msgBox.addButton("确认", QMessageBox::AcceptRole);
        pOkButton->setMinimumWidth(100);
        msgBox.exec();

        return false;
    }

    QJsonObject obj;
    obj["desc"] = ui->lineEdit_desc->text().trimmed();
    QJsonArray itemArray;

    for (int iIndex = 0; iIndex < ui->listWidget_testItem->count(); ++iIndex)
    {
        QListWidgetItem* pItem = ui->listWidget_testItem->item(iIndex);
        if (pItem)
        {
            QString strItem = pItem->text();
            QStringList lstData = strItem.split(";");

            if (!strItem.trimmed().isEmpty())
            {
                QJsonObject item;

                if (strItem.startsWith("[kill]:"))
                {
                    item["type"] = "kill";
                    item["desc"] = lstData[0].remove("[kill]:").trimmed();
                    item["value"] = lstData[1].remove("[signal]:").trimmed();
                    item["com_alias"] = lstData[2].remove("[com_alias]:").trimmed();
                }
                else if (strItem.startsWith("[key]:"))
                {
                    item["type"] = "key";
                    item["desc"] = lstData[0].remove("[key]:").trimmed();
                    item["value"] = lstData[1].remove("[sleep]:").trimmed();
                    item["com_alias"] = lstData[2].remove("[com_alias]:").trimmed();
                }

                itemArray.append(item);
            }
        }
    }

    obj["items"] = itemArray;

    emit SendTestItemSignal(obj);

    Clear();

    return true;
}

void EditTestItemDialog::Clear()
{
    ui->listWidget_testItem->clear();
    ui->lineEdit_sleep->setText("1");
    ui->comboBox_signals->setCurrentIndex(-1);
    ui->lineEdit_desc->clear();
}

void EditTestItemDialog::OnTestItemClickedSlot()
{
    QPushButton* pBtn = qobject_cast<QPushButton*>(sender());
    QString strButtonText = pBtn->text();

    QString strText = "";

    if (strButtonText.contains("dmi"))
    {
        QString strSignalValue =
            ui->comboBox_signals->currentText().isEmpty() ? "0" : ui->comboBox_signals->currentText();
        // dmi守护进程或应用程序
        strText = "[kill]: " + strButtonText + " ;[signal]: " + strSignalValue +
                  ";[com_alias]:" + ui->comboBox_alias->currentText();
    }
    else
    {

        // dmi 按键
        strText = "[key]: " + strButtonText + " ;[sleep]: " + ui->lineEdit_sleep->text() +
                  ";[com_alias]:" + ui->comboBox_alias->currentText();
    }

    // 获取当前选中的项
    QListWidgetItem* pCurItem = ui->listWidget_testItem->currentItem();

    if (pCurItem)
    {
        pCurItem->setText(strText);
    }
    else
    {
        ui->listWidget_testItem->addItem(strText);
    }

    // 自动滚动到底部
    ui->listWidget_testItem->scrollToBottom();
    ui->lineEdit_sleep->setText("1");
    ui->comboBox_signals->setCurrentIndex(-1);
}
