#include "MainWindow.h"
#include "ConfigSerialDialog.h"
#include "EditTestItemDialog.h"
#include "ui_MainWindow.h"
#include "CustomTestWidget.h"
#include "CommManager.h"
#include <QDateTime>
#include <QFile>
#include <QJsonDocument>
#include <QMessageBox>
#include <QScreen>
#include <QFileDialog>
#include <QJsonArray>

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent), ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    qRegisterMetaType<EMsgType>("EMsgType");
    // 将窗口移动到屏幕中间位置
    QScreen* screen = QGuiApplication::screenAt(pos());
    if (!screen)
    {
        screen = QGuiApplication::primaryScreen();
    }

    QRect screenGeometry = screen->availableGeometry();

    move(screenGeometry.center() - rect().center());

    // 初始化页面
    Init();

    //
    ui->tableView_sequence->viewport()->installEventFilter(this);
}

MainWindow::~MainWindow()
{
    delete ui;
}

bool MainWindow::Init()
{
    // 状态栏设置
    m_pSerialStateStatusBar = new QLabel(this);
    m_pSerialStateStatusBar->setText(QString("串口状态：未连接"));
    ui->statusbar->addPermanentWidget(m_pSerialStateStatusBar);

    // 滚动区域设置
    // 允许滚动内容自适应大小
    ui->scrollArea->setWidgetResizable(true);
    // 关闭水平滚动条
    ui->scrollArea->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);

    // 编辑Test Item 对话窗
    m_pEditItemDialog = new EditTestItemDialog(this);
    connect(m_pEditItemDialog, &EditTestItemDialog::SendTestItemSignal, this, &MainWindow::OnEditTestItemSlot);

    // 设置表格属性示例
    ui->tableView_sequence->setEditTriggers(QAbstractItemView::NoEditTriggers);     // 禁止编辑
    ui->tableView_sequence->setSelectionBehavior(QAbstractItemView::SelectRows);    // 整行选择
    ui->tableView_sequence->setSelectionMode(QAbstractItemView::SingleSelection);   // 单选模式
    ui->tableView_sequence->verticalHeader()->setVisible(false);                    // 隐藏行号
    ui->tableView_sequence->setFocusPolicy(Qt::NoFocus);

    // 启用垂直滚动条，禁用水平滚动条
    ui->tableView_sequence->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    ui->tableView_sequence->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    // 自适应列宽，避免内容被水平滚动条遮挡
    ui->tableView_sequence->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    // 测试项模型设置
    m_pTestItemModel = new QStandardItemModel(0, 6, this);
    m_pTestItemModel->setHorizontalHeaderLabels({ "序列名称", "类型", "描述", "数值", "通道", "结果" });

    // 设置模型到表格视图
    ui->tableView_sequence->setModel(m_pTestItemModel);
    ui->tableView_sequence->horizontalHeader()->setVisible(true);   // 确保可见
    // ui->tableView_sequence->setEnabled(false);

    // 菜单栏按钮状态
    ui->action_return->setEnabled(false);
    ui->action_file_edit->setEnabled(true);
    ui->action_file_save->setEnabled(false);

    // 消息指令模型
    m_pTestCmdModel = new QStandardItemModel(0, 1, this);
    ui->listView_cmd->setModel(m_pTestCmdModel);
    ui->listView_cmd->setEditTriggers(QAbstractItemView::NoEditTriggers);

    // 初始化信号槽
    InitSignalSlot();

    return true;
}

void MainWindow::InitSignalSlot()
{
    connect(ui->action_setting_serial, &QAction::triggered, this,
            [&](bool bCheck) {
                ConfigSerialDialog clsSerialDialog;
                if (QDialog::Accepted == clsSerialDialog.exec())
                {
                    m_pSerialStateStatusBar->setText(QString("串口状态：已连接"));
                }
                else
                {
                    m_pSerialStateStatusBar->setText(QString("串口状态：未连接"));
                }
            });

    // 加载序列
    connect(ui->action_file_load, &QAction::triggered, this, &MainWindow::OnLoadSequenceButtonClickSlot);

    // 保存序列
    connect(ui->action_file_save, &QAction::triggered, this, &MainWindow::OnSaveTestSequenceSlot);

    // 返回测试序列
    connect(ui->action_return, &QAction::triggered, this, &MainWindow::OnReturnButtonClickSlot);

    // 编辑序列
    connect(ui->pushButton_edit, &QPushButton::clicked, this, &MainWindow::OnEditTestSequenceSlot);
    connect(ui->action_file_edit, &QAction::triggered, this, &MainWindow::OnEditTestSequenceSlot);

    // 添加序列
    connect(ui->pushButton_add, &QPushButton::clicked, this, [&]() {
        m_pEditItemDialog->exec();
    });

    // 开始测试
    connect(ui->pushButton_start, &QPushButton::clicked, this, &MainWindow::OnStartTestClickSlot);

    connect(&CommManager::GetInstance(), &CommManager::ShowMsgCmdSignal, this, &MainWindow::OnMsgCmdSlot);

    connect(&CommManager::GetInstance(), &CommManager::NextItemSignal, this, &MainWindow::OnNextItemTestSlot);

    connect(ui->action_clear, &QAction::triggered, this, [&](bool bCheck) { Clear(); });

    connect(ui->pushButton_delete, &QPushButton::clicked, this, [&]() {
        // Clear();
    });
}

bool MainWindow::OnSaveTestSequenceSlot()
{
    if (ui->lineEdit_seqName->text().trimmed().isEmpty() || ui->lineEdit_seqDesc->text().trimmed().isEmpty())
    {
        MessageBox(QMessageBox::Warning, "警告", "请填写测试序列名称或描述! ");
        return false;
    }

    if (0 == lstJsonObject.count())
    {
        MessageBox(QMessageBox::Warning, "警告", "请编辑测试项! ");
        return false;
    }

    QJsonObject obj;
    obj["name"] = ui->lineEdit_seqName->text().trimmed();
    obj["desc"] = ui->lineEdit_seqDesc->text().trimmed();
    obj["author"] = ui->lineEdit_author->text().trimmed();
    obj["create_time"] = ui->lineEdit_createTime->text().trimmed();
    obj["items_number"] = lstJsonObject.size();

    for (int iIndex = 0; iIndex < lstJsonObject.size(); ++iIndex)
    {
        obj[QString("item%1").arg(iIndex)] = lstJsonObject.at(iIndex);
    }

    // 转换为 JSON 文档
    QJsonDocument doc(obj);

    // 打开文件（使用 WriteOnly | Text 模式）
    QFile file("test.json");
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text))
    {
        qDebug() << "无法打开文件:" << "test.json";
        return false;
    }

    // 将 JSON 文档转换为字节数组（根据需要选择缩进格式）
    QByteArray jsonData = doc.toJson(QJsonDocument::Indented);

    // 使用 QTextStream 写入文件（自动处理编码）
    QTextStream out(&file);
    out << jsonData;

    // 关闭文件
    file.close();

    MessageBox(QMessageBox::Information, "保存结果", "文件保存成功，请检查路径下的test.json! ");

    DiscardTestSequence();

    return true;
}

void MainWindow::DiscardTestSequence()
{
    // 1. 获取 ScrollArea 的内容区域
    QWidget* scrollContent = ui->scrollArea->widget();

    // 2. 获取内容区域的垂直布局（假设已在UI设计器中设置）
    QVBoxLayout* layout = qobject_cast<QVBoxLayout*>(scrollContent->layout());
    if (!layout)
    {
        qDebug() << "Error: ScrollArea does not have a QVBoxLayout!";
        return;
    }

    for (int iIndex = 0; iIndex < m_vctCustomTestWidget.size(); ++iIndex)
    {
        // 3. 将控件移除到布局
        layout->removeWidget(m_vctCustomTestWidget[iIndex]);
        delete m_vctCustomTestWidget[iIndex];
    }

    lstJsonObject.clear();
    m_vctCustomTestWidget.clear();

    ui->lineEdit_seqDesc->setPlaceholderText("请输入测试序列描述");
    ui->lineEdit_seqName->setPlaceholderText("请输入序列名称");
}

bool MainWindow::LoadTestSequence(QJsonDocument jsonDoc)
{
    if (jsonDoc.isNull())
    {
        return false;
    }

    Clear();

    QJsonObject obj = jsonDoc.object();

    QString strSeqName = obj["name"].toString();
    QString strSeqDesc = obj["desc"].toString();
    // QString strSeqAuthor = obj["author"].toString();
    // QString strSeqCreateTime = obj["create_time"].toString();

    ui->statusbar->showMessage(QString("序列已加载,序列名称为：%1,序列描述：%2.").arg(strSeqName, strSeqDesc));
    m_pTestItemModel->setRowCount(0);

    for (int iIndex = 0; iIndex < obj["items_number"].toInt(); ++iIndex)
    {
        if (obj[QString("item%1").arg(iIndex)].isObject())
        {
            QJsonObject itemObj = obj[QString("item%1").arg(iIndex)].toObject();
            // OnEditTestItemSlot(itemObj);

            if (itemObj["items"].isArray())
            {
                QJsonArray itemArray = itemObj["items"].toArray();

                // 使用迭代器（推荐用于修改容器）
                for (auto it = itemArray.begin(); it != itemArray.end(); ++it)
                {
                    if (it->isObject())
                    {
                        QJsonObject specItem = it->toObject();

                        // 创建一个函数来创建并配置标准项
                        auto createStandardItem = [](const QString& text, Qt::Alignment alignment = Qt::AlignCenter) {
                            QStandardItem* item = new QStandardItem(text);
                            item->setTextAlignment(alignment);
                            return item;
                        };

                        // 使用初始化列表一次性创建并添加所有项
                        m_pTestItemModel->appendRow({
                            createStandardItem(itemObj["desc"].toString()),
                            createStandardItem(specItem.value("type").toString()),
                            createStandardItem(specItem.value("desc").toString()),
                            createStandardItem(specItem.value("value").toString()),
                            createStandardItem(specItem.value("com_alias").toString()),
                            createStandardItem("")   // 结果项初始为空
                        });
                    }
                }
            }
        }
    }

    return true;
}

void MainWindow::MessageBox(QMessageBox::Icon icon, const QString& strTitle, const QString& strContent)
{
    QMessageBox msgBox(icon, strTitle, strContent);
    msgBox.setStandardButtons(QMessageBox::NoButton);
    QPushButton* pOkButton = msgBox.addButton("确认", QMessageBox::AcceptRole);
    pOkButton->setMinimumWidth(100);
    msgBox.exec();
}

void MainWindow::Clear()
{
    m_pTestCmdModel->setRowCount(0);
    m_pTestItemModel->setRowCount(0);
    DiscardTestSequence();
    CommManager::GetInstance().Clear();
}

void MainWindow::OnEditTestItemSlot(QJsonObject obj)
{
    if (!obj.isEmpty())
    {
        lstJsonObject.push_back(obj);

        // 1. 获取 ScrollArea 的内容区域
        QWidget* scrollContent = ui->scrollArea->widget();

        // 2. 获取内容区域的垂直布局（假设已在UI设计器中设置）
        QVBoxLayout* layout = qobject_cast<QVBoxLayout*>(scrollContent->layout());
        if (!layout)
        {
            qDebug() << "Error: ScrollArea does not have a QVBoxLayout!";
            return;
        }

        // 3. 创建新的控件（例如按钮）
        CustomTestWidget* pCustomTestWidget = new CustomTestWidget(obj, this);
        m_vctCustomTestWidget.push_back(pCustomTestWidget);
        // 4. 将控件添加到布局
        layout->insertWidget(lstJsonObject.count(), pCustomTestWidget);
    }
}

void MainWindow::OnReturnButtonClickSlot(bool bCheck)
{
    QMessageBox msgBox(QMessageBox::Question, "警告", "是否保存所作的修改？ ");
    msgBox.setStandardButtons(QMessageBox::NoButton);
    QPushButton* pSaveButton = msgBox.addButton("保存", QMessageBox::AcceptRole);
    QPushButton* pDiscardButton = msgBox.addButton("丢弃", QMessageBox::AcceptRole);
    pSaveButton->setMinimumWidth(100);
    pDiscardButton->setMinimumWidth(100);
    msgBox.setDefaultButton(pSaveButton);
    msgBox.exec();

    QAbstractButton* pClickedButton = msgBox.clickedButton();

    if (pClickedButton == pSaveButton)
    {
        if (!OnSaveTestSequenceSlot())
        {
            MessageBox(QMessageBox::Critical, "保存失败", "保存测试序列失败, 请检查! ");
            return;
        }
    }

    DiscardTestSequence();
    m_pEditItemDialog->Clear();
    ui->stackedWidget->setCurrentIndex(0);
    ui->action_return->setEnabled(false);
    ui->action_file_edit->setEnabled(true);
    ui->action_file_save->setEnabled(false);
}

void MainWindow::OnLoadSequenceButtonClickSlot(bool bCheck)
{
    QString strFilePath = QFileDialog::getOpenFileName(this, "选择JSON文件", "", "JSON文件 (*.json);;所有文件 (*)");

    if (strFilePath.isEmpty())
    {
        MessageBox(QMessageBox::Warning, "警告", "未选择测试序列! ");
        return;
    }

    // 读取文件内容
    QFile file(strFilePath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        MessageBox(QMessageBox::Critical, "错误", "无法打开文件: " + strFilePath);
        return;
    }

    QByteArray jsonData = file.readAll();
    file.close();

    // 解析 JSON
    QJsonParseError parseError;
    QJsonDocument jsonDoc = QJsonDocument::fromJson(jsonData, &parseError);

    if (parseError.error != QJsonParseError::NoError)
    {
        MessageBox(QMessageBox::Critical, "解析错误", "JSON 解析错误: " + parseError.errorString());
        return;
    }

    LoadTestSequence(jsonDoc);
}

void MainWindow::showEvent(QShowEvent* event)
{
    QMainWindow::showEvent(event);
}

void MainWindow::OnStartTestClickSlot(bool bCheck)
{
    if (CommManager::GetInstance().IsSerialOpen())
    {
        OnNextItemTestSlot(false);
    }
    else
    {
        MessageBox(QMessageBox::Critical, "错误", "串口未打开！ ");
    }
}

void MainWindow::OnMsgCmdSlot(EMsgType eMsgType, QByteArray ba)
{
    QString strMsgType = "";

    if (ERECV_MSG == eMsgType)
    {
        strMsgType = "[Recv]: ";
    }
    else
    {
        strMsgType = "[Send]: ";
    }

    QStandardItem* standardItem = new QStandardItem(strMsgType + ba.toHex(' '));
    m_pTestCmdModel->appendRow(standardItem);
    ui->listView_cmd->scrollToBottom();
}

void MainWindow::OnNextItemTestSlot(bool bResult)
{
    QModelIndexList selectedRows = ui->tableView_sequence->selectionModel()->selectedRows();

    int iCurRow = -1;
    if (!selectedRows.isEmpty())
    {
        iCurRow = selectedRows.first().row();

        QModelIndex index = m_pTestItemModel->index(iCurRow, 5);

        if (bResult)
        {
            m_pTestItemModel->setData(index, "成功");
            m_pTestItemModel->setData(index, QBrush(Qt::green), Qt::ForegroundRole);
        }
        else
        {
            m_pTestItemModel->setData(index, "失败");
            m_pTestItemModel->setData(index, QBrush(Qt::red), Qt::ForegroundRole);
        }
    }

    if ((iCurRow + 1) < m_pTestItemModel->rowCount())
    {
        ui->tableView_sequence->selectRow(iCurRow + 1);

        // 这里不需要结果栏，所以列数减去1
        QString strRowData = "";
        QString strComAlias = "";
        for (int iCol = 1; iCol < m_pTestItemModel->columnCount() - 1; ++iCol)
        {
            QModelIndex index = m_pTestItemModel->index(iCurRow + 1, iCol);

            if (iCol == m_pTestItemModel->columnCount() - 2)
            {
                strComAlias = m_pTestItemModel->data(index).toString();
            }
            else
            {
                strRowData += m_pTestItemModel->data(index).toString() + " ";
            }
        }

        CommManager::GetInstance().Send(strComAlias, strRowData);
    }
    else
    {
        if (ui->checkBox_cycle->isChecked())
        {
            ui->tableView_sequence->selectionModel()->clearSelection();

            // 清空结果栏
            for (int iIndex = 0; iIndex < m_pTestItemModel->rowCount(); ++iIndex)
            {
                QModelIndex index = m_pTestItemModel->index(iIndex, 5);

                m_pTestItemModel->setData(index, "");
            }

            OnNextItemTestSlot(false);
        }
    }
}

void MainWindow::OnEditTestSequenceSlot()
{
    ui->stackedWidget->setCurrentIndex(1);
    ui->action_return->setEnabled(true);
    ui->action_file_edit->setEnabled(false);
    ui->action_file_save->setEnabled(true);

    m_pEditItemDialog->Clear();
    ui->lineEdit_seqDesc->clear();
    ui->lineEdit_seqName->clear();

    ui->lineEdit_seqDesc->setPlaceholderText("请输入测试序列描述");
    ui->lineEdit_seqName->setPlaceholderText("请输入序列名称");
    ui->lineEdit_author->setText("wangdong");
    ui->lineEdit_createTime->setText(QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss"));
}

bool MainWindow::eventFilter(QObject* watched, QEvent* event)
{
    if (watched == ui->tableView_sequence->viewport())
    {
        switch (event->type())
        {
            case QEvent::MouseButtonPress :
            case QEvent::MouseButtonRelease :
            case QEvent::MouseButtonDblClick :
            case QEvent::MouseMove :
                return true;
            default :
                break;
        }
    }

    return QMainWindow::eventFilter(watched, event);
}
