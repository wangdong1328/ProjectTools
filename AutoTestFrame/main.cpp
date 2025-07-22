#include "MainWindow.h"

#include <QApplication>
#include <QFile>

void LoadStyleSheet()
{
    // 加载QSS文件
    QFile file(":/res/style/style.qss");
    if (!file.open(QFile::ReadOnly))
    {
        qDebug() << "Failed to open style sheet:" << file.errorString();
        return;
    }

    QTextStream stream(&file);
    qApp->setStyleSheet(stream.readAll());
    file.close();
}

int main(int argc, char* argv[])
{
    QApplication a(argc, argv);

    // 加载并应用QSS文件
    LoadStyleSheet();

    MainWindow w;
    w.show();
    return a.exec();
}
