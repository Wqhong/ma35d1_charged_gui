#include <QApplication>
#include <QLabel>
#include <QFontDatabase>
#include <QDebug>

int main(int argc, char *argv[]) {
    QApplication a(argc, argv);

    // 列出所有可用字体
    qDebug() << "Available fonts:";
    QFontDatabase fontDB;
    foreach (const QString &family, fontDB.families()) {
        qDebug() << family;
    }

    // 创建标签显示中文
    QLabel label("测试中文字体显示");
    label.setWindowTitle("中文显示测试");
    label.resize(400, 200);

    // 尝试设置不同字体
    QFont font;
    font.setFamily("SimHei, WenQuanYi Micro Hei, Heiti TC, Microsoft YaHei, Arial Unicode MS");
    label.setFont(font);

    // 检查字体是否设置成功
    if (fontDB.hasFamily("SimHei")) {
        qDebug() << "找到SimHei字体";
    } else if (fontDB.hasFamily("WenQuanYi Micro Hei")) {
        qDebug() << "找到WenQuanYi Micro Hei字体";
    } else if (fontDB.hasFamily("Heiti TC")) {
        qDebug() << "找到Heiti TC字体";
    } else if (fontDB.hasFamily("Microsoft YaHei")) {
        qDebug() << "找到Microsoft YaHei字体";
    } else if (fontDB.hasFamily("Arial Unicode MS")) {
        qDebug() << "找到Arial Unicode MS字体";
    } else {
        qDebug() << "未找到中文字体";
    }

    label.show();
    return a.exec();
}