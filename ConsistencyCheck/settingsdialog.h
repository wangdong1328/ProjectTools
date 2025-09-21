/**
 * @file    : settingsdialog.h
 * @author  : wangdong (wangdong1328@163.com)
 * @brief   : 界面配置类
 * @version : 0.1
 * @date    : 2025/9/7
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
#ifndef SETTINGSDIALOG_H
#define SETTINGSDIALOG_H

#include <QDialog>


QT_BEGIN_NAMESPACE

namespace Ui
{
class SettingsDialog;
}

QT_END_NAMESPACE

class SettingsDialog final : public QDialog
{
    Q_OBJECT

public:
    explicit SettingsDialog(QWidget* parent = nullptr);
    ~SettingsDialog() override;

private slots:
    void OnPushButtonConfirmClicked();

protected:
    void showEvent(QShowEvent*) override;

private:
    Ui::SettingsDialog* ui;
};


#endif // SETTINGSDIALOG_H