#include "mainwindow.h"
#include <QApplication>
#include <QStyleFactory>
#include "mainwindow.h"

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    // 设置应用程序样式
    a.setStyle(QStyleFactory::create("Fusion"));

    // 创建并显示主窗口
    MainWindow w;
    w.show();

    // 运行应用程序的事件循环
    return a.exec();
}