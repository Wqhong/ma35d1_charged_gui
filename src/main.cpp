#include "mainwindow.h"
#include <QApplication>
#include <QStyleFactory>
#include <QTextCodec>
#include <QFontDatabase>
#include <QDebug>
#include "mainwindow.h"

int main(int argc, char *argv[]){
    QApplication a(argc, argv);

    // 设置UTF-8编码
    QTextCodec *codec = QTextCodec::codecForName("UTF-8");
    QTextCodec::setCodecForLocale(codec);

    // 兼容Qt4/Qt5的编码设置
    #if QT_VERSION < QT_VERSION_CHECK(5, 0, 0)
        QTextCodec::setCodecForCStrings(codec);
        QTextCodec::setCodecForTr(codec);
    #endif

    // 设置中文字体支持
    QFont font;
    QFontDatabase fontDB;

    // 尝试加载嵌入式字体
    int fontId = fontDB.addApplicationFont(":/fonts/wqy-microhei.ttf");
    if (fontId != -1) {
        QStringList fontFamilies = fontDB.applicationFontFamilies(fontId);
        if (!fontFamilies.isEmpty()) {
            font.setFamily(fontFamilies.at(0));
            qDebug() << "Loaded embedded font: " << fontFamilies.at(0);
        }
    } else {
        // 如果嵌入式字体加载失败，使用字体回退机制
        font.setFamily("SimHei, WenQuanYi Micro Hei, Heiti TC, Microsoft YaHei, Arial Unicode MS, FreeSans");
        qDebug() << "Embedded font loading failed, using fallback fonts.";
    }

    font.setStyleStrategy(QFont::PreferAntialias);
    a.setFont(font);

    // 验证字体是否设置成功
    if (!fontDB.hasFamily(font.family())) {
        qWarning() << "No Chinese font found. Please install Chinese fonts.";
    }

    // 设置应用程序样式
    a.setStyle(QStyleFactory::create("Fusion"));

    // 创建并显示主窗口
    MainWindow w;
    w.show();

    // 运行应用程序的事件循环
    return a.exec();
}