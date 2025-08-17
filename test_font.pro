QT += widgets

SOURCES += test_font.cpp

# 设置应用程序名称
TARGET = test_font

# 设置输出目录
DESTDIR = ./build/test

# 确保中文显示正常
QMAKE_CXXFLAGS += -finput-charset=UTF-8
QMAKE_LFLAGS += -finput-charset=UTF-8

# 为了确保Qt6兼容
greaterThan(QT_MAJOR_VERSION, 5) {
    QT += core gui
    greaterThan(QT_MAJOR_VERSION, 6) {
        warning("This project has not been tested with Qt > 6.0")
    }
}