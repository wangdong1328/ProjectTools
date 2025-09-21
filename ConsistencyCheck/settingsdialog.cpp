#include "settingsdialog.h"

#include <QFileDialog>
#include <QMessageBox>

#include "config.h"
#include "ui_SettingsDialog.h"

SettingsDialog::SettingsDialog(QWidget* parent) : QDialog(parent), ui(new Ui::SettingsDialog)
{
    ui->setupUi(this);

    connect(ui->pushButton_confirm, &QPushButton::clicked, this, &SettingsDialog::OnPushButtonConfirmClicked);

    connect(ui->pushButton_cancel, &QPushButton::clicked, this, [&]() {
        QDialog::reject();
    });

    connect(ui->pushButton_comparePath, &QPushButton::clicked, this, [&]() {
        const QString strFilePath =
            QFileDialog::getOpenFileName(this, tr("选择BCompare可执行程序"), QDir::currentPath(),
                                         ";所有文件 (*)"   // 文件过滤器
            );

        if (strFilePath.isEmpty())
        {
            QMessageBox::warning(this, "警告", "选择的目录为空！");
            return;
        }

        ui->lineEdit_comparePath->setText(strFilePath);
        // 保存比较工具路径
        Config::GetInstance().SetValue("CompareTool", "comparePath", strFilePath);
    });
}

SettingsDialog::~SettingsDialog()
{
    delete ui;
}

void SettingsDialog::OnPushButtonConfirmClicked()
{
    // 比较文件规则
    Config::GetInstance().SetValue("CompareRule", "cSuffix", ui->checkBox_cSuffix->isChecked() ? "1" : "0");
    Config::GetInstance().SetValue("CompareRule", "hSuffix", ui->checkBox_hSuffix->isChecked() ? "1" : "0");
    Config::GetInstance().SetValue("CompareRule", "cppSuffix", ui->checkBox_cppSuffix->isChecked() ? "1" : "0");
    Config::GetInstance().SetValue("CompareRule", "otherSuffix", ui->lineEdit_otherSuffix->text());

    // 过滤文件规则
    Config::GetInstance().SetValue("CompareRule", "uiFilter", ui->checkBox_uiFilter->isChecked() ? "1" : "0");
    Config::GetInstance().SetValue("CompareRule", "mocFilter", ui->checkBox_mocFilter->isChecked() ? "1" : "0");
    Config::GetInstance().SetValue("CompareRule", "otherFilter", ui->lineEdit_otherFilter->text());

    QDialog::accept();
}

void SettingsDialog::showEvent(QShowEvent* show_event)
{
    ui->lineEdit_comparePath->setText(
        Config::GetInstance().GetValue("CompareTool", "comparePath", "").toString());

    if ("1" == Config::GetInstance().GetValue("CompareRule", "cSuffix", "0").toString())
    {
        ui->checkBox_cSuffix->setChecked(true);
    }

    if ("1" == Config::GetInstance().GetValue("CompareRule", "hSuffix", "0").toString())
    {
        ui->checkBox_hSuffix->setChecked(true);
    }

    if ("1" == Config::GetInstance().GetValue("CompareRule", "cppSuffix", "0").toString())
    {
        ui->checkBox_cppSuffix->setChecked(true);
    }

    ui->lineEdit_otherSuffix->setText(
        Config::GetInstance().GetValue("CompareRule", "otherSuffix", "").toString());

    if ("1" == Config::GetInstance().GetValue("CompareRule", "uiFilter", "0").toString())
    {
        ui->checkBox_uiFilter->setChecked(true);
    }

    if ("1" == Config::GetInstance().GetValue("CompareRule", "mocFilter", "0").toString())
    {
        ui->checkBox_mocFilter->setChecked(true);
    }

    ui->lineEdit_otherFilter->setText(
        Config::GetInstance().GetValue("CompareRule", "otherFilter", "").toString());

    QDialog::showEvent(show_event);
}
