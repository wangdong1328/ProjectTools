#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QFileDialog>
#include <QMessageBox>

#include "config.h"
#include "settingsdialog.h"
#include <QThreadPool>

#include "worker.h"

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent), ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    Init();

    QThreadPool::globalInstance()->setMaxThreadCount(1);
}

MainWindow::~MainWindow()
{
    QThreadPool::globalInstance()->waitForDone();

    delete ui;
}

void MainWindow::Init()
{
    connect(ui->action_previous, &QAction::triggered, this, &MainWindow::OnPreviousSlot);
    connect(ui->action_current, &QAction::triggered, this, &MainWindow::OnCurrentSlot);
    connect(ui->action_start, &QAction::triggered, this, &MainWindow::OnStartSlot);
    connect(ui->action_settings, &QAction::triggered, this, [&]() {
        SettingsDialog clsSettingsDialog;
        clsSettingsDialog.exec();
    });

    connect(ui->action_clear, &QAction::triggered, this, [&]() {
        ui->listWidget_report->clear();
        m_pTotalReportsLabel->setText(QString("报告总数: %1").arg(0));
        m_pStatusLabel->setText(QString("当前状态: %1").arg(m_lstStatusOptions[0]));
        m_pTimeElapsedLabel->setText("执行用时: 00:00:00");
    });

    connect(ui->pushButton_current, &QPushButton::clicked, this, &MainWindow::OnCurrentSlot);
    connect(ui->pushButton_previous, &QPushButton::clicked, this, &MainWindow::OnPreviousSlot);

    InitStatusBar();

    ui->lineEdit_current->setText(
        Config::GetInstance().GetValue("CodePath", "currentCodePath", "").toString());

    ui->lineEdit_previous->setText(
        Config::GetInstance().GetValue("CodePath", "previousCodePath", "").toString());
}

void MainWindow::InitStatusBar()
{
    m_pTotalReportsLabel = new QLabel(this);   // 左边：报告总数
    m_pStatusLabel = new QLabel(this);         // 中间：当前状态
    m_pTimeElapsedLabel = new QLabel(this);    // 右边：执行用时

    // 设置样式，增加一些间距和边框以便区分区域
    m_pTotalReportsLabel->setStyleSheet("padding: 0 10px; border-right: 1px solid #ccc;");
    m_pStatusLabel->setStyleSheet("padding: 0 10px; border-right: 1px solid #ccc;");
    m_pTimeElapsedLabel->setStyleSheet("padding: 0 10px;");

    // 获取状态栏并添加部件
    QStatusBar* statusBar = this->statusBar();

    // 左边：报告总数（普通部件）
    statusBar->addWidget(m_pTotalReportsLabel, 1);
    // 中间：执行用时（普通部件）
    statusBar->addWidget(m_pTimeElapsedLabel, 1);
    // 右边：当前状态（永久部件，不会被临时消息覆盖）
    statusBar->addPermanentWidget(m_pStatusLabel);

    m_lstStatusOptions << "未开始" << "执行中" << "已中止" << "已完成";

    m_pTotalReportsLabel->setText(QString("报告总数: %1").arg(0));
    m_pStatusLabel->setText(QString("当前状态: %1").arg(m_lstStatusOptions[0]));
    m_pTimeElapsedLabel->setText("执行用时: 00:00:00");
}

void MainWindow::OnPreviousSlot()
{
    const QString strDirPath = QFileDialog::getExistingDirectory(this,
                                                                 tr("选择变更前源代码目录"), QDir::currentPath(),
                                                                 QFileDialog::ShowDirsOnly |
                                                                 QFileDialog::DontResolveSymlinks
        );

    if (strDirPath.isEmpty())
    {
        QMessageBox::warning(this, "警告", "选择的目录为空！");
        return;
    }

    ui->lineEdit_previous->setText(strDirPath);

    Config::GetInstance().SetValue("CodePath", "previousCodePath", strDirPath);
}

void MainWindow::OnCurrentSlot()
{
    const QString strDirPath = QFileDialog::getExistingDirectory(this,
                                                                 tr("选择变更后源代码目录"), QDir::currentPath(),
                                                                 QFileDialog::ShowDirsOnly |
                                                                 QFileDialog::DontResolveSymlinks
        );

    if (strDirPath.isEmpty())
    {
        QMessageBox::warning(this, "警告", "选择的目录为空！");
        return;
    }

    ui->lineEdit_current->setText(strDirPath);

    Config::GetInstance().SetValue("CodePath", "currentCodePath", strDirPath);
}

void MainWindow::OnStartSlot(bool bStart)
{
    ui->action_start->setIcon(QIcon(":/res/icon/pause.png"));
    ui->action_start->setIconText("取消生成报告");
    ui->action_start->setEnabled(false);
    ui->listWidget_report->clear();

    Worker* pWorker = new Worker();

    connect(pWorker, &Worker::ReportTotalSignal, this, [&](unsigned int uiReportCount) {
        m_pTotalReportsLabel->setText(QString("报告总数: %1").arg(uiReportCount));
    });

    connect(pWorker, &Worker::CurrentFinishedReportSignal, this, [&](QString strReportPath) {
        ui->listWidget_report->addItem(strReportPath);
    });

    connect(pWorker, &Worker::AllReportFinishedSignal, this, [&]() {
        ui->action_start->setIcon(QIcon(":/res/icon/start.png"));
        ui->action_start->setIconText("开始生成报告");
        ui->action_start->setEnabled(true);

        m_pStatusLabel->setText(QString("当前状态: %1").arg(m_lstStatusOptions[3]));
        // 更新执行时间（毫秒转换为时分秒）
        qint64 elapsed = m_clsElapsedTimer.elapsed() / 1000;   // 转换为秒
        int hours = elapsed / 3600;
        int minutes = (elapsed % 3600) / 60;
        int seconds = elapsed % 60;
        m_pTimeElapsedLabel->setText(QString("执行用时: %1:%2:%3")
                                         .arg(hours, 2, 10, QLatin1Char('0'))
                                         .arg(minutes, 2, 10, QLatin1Char('0'))
                                         .arg(seconds, 2, 10, QLatin1Char('0')));
    });

    connect(pWorker, &Worker::ErrorSignal, this, [&](int iErrorCode) {
        ui->action_start->setIcon(QIcon(":/res/icon/start.png"));
        ui->action_start->setIconText("开始生成报告");
        ui->action_start->setEnabled(true);

        m_pStatusLabel->setText(
            QString("当前状态: %1, 故障码为 %2").arg(m_lstStatusOptions[2]).arg(iErrorCode));
    });

    QThreadPool::globalInstance()->start(pWorker);

    m_pStatusLabel->setText(QString("当前状态: %1").arg(m_lstStatusOptions[1]));
    m_pTimeElapsedLabel->setText("执行用时: 00:00:00");
    m_clsElapsedTimer.start();
}


