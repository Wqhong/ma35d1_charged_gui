QT += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# 根据构建类型配置交叉编译
contains(BUILD_TYPE, arm) {
    # 设置交叉编译工具链
    QMAKE_CC = aarch64-linux-gnu-gcc
    QMAKE_CXX = aarch64-linux-gnu-g++
    QMAKE_LINK = aarch64-linux-gnu-g++
    QMAKE_AR = aarch64-linux-gnu-ar
    QMAKE_STRIP = aarch64-linux-gnu-strip

    # 设置目标架构
    QMAKE_CFLAGS += -march=armv8-a -mtune=cortex-a53
    QMAKE_CXXFLAGS += -march=armv8-a -mtune=cortex-a53

    # 设置输出目录和统一的中间文件目录
    DESTDIR = ../../bin/arm
    INTERMEDIATE_DIR = ../../build/intermediate/arm
    OBJECTS_DIR = $${INTERMEDIATE_DIR}/obj
    MOC_DIR = $${INTERMEDIATE_DIR}
    RCC_DIR = $${INTERMEDIATE_DIR}
    UI_DIR = $${INTERMEDIATE_DIR}

    # 确保中间目录存在
    QMAKE_POST_LINK += mkdir -p $${INTERMEDIATE_DIR}/obj

    message("配置为ARM aarch64交叉编译，中间文件统一存放于$${INTERMEDIATE_DIR}")
} else {
    # 本地编译配置
    DESTDIR = ../../bin/local
    INTERMEDIATE_DIR = ../../build/intermediate/local
    OBJECTS_DIR = $${INTERMEDIATE_DIR}/obj
    MOC_DIR = $${INTERMEDIATE_DIR}
    RCC_DIR = $${INTERMEDIATE_DIR}
    UI_DIR = $${INTERMEDIATE_DIR}

    # 确保中间目录存在
    QMAKE_POST_LINK += mkdir -p $${INTERMEDIATE_DIR}/obj

    message("配置为本地编译，中间文件统一存放于$${INTERMEDIATE_DIR}")
}

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    src/main.cpp \
    src/mainwindow.cpp \
    src/statemanager.cpp \
    business/chargemanager.cpp \
    ui/components/basewidget.cpp \
    ui/components/standbystatuswidget.cpp \
    ui/components/startingstatuswidget.cpp \
    ui/components/chargingstatuswidget.cpp \
    ui/components/chargedstatuswidget.cpp \
    ui/components/maintenancewidget.cpp

HEADERS += \
    src/mainwindow.h \
    src/statemanager.h \
    business/chargemanager.h \
    ui/components/basewidget.h \
    ui/components/standbystatuswidget.h \
    ui/components/startingstatuswidget.h \
    ui/components/chargingstatuswidget.h \
    ui/components/chargedstatuswidget.h \
    ui/components/maintenancewidget.h

FORMS += \
    src/mainwindow.ui \
    ui/components/basewidget.ui \
    ui/components/standbystatuswidget.ui \
    ui/components/startingstatuswidget.ui \
    ui/components/chargingstatuswidget.ui \
    ui/components/chargedstatuswidget.ui \
    ui/components/maintenancewidget.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

RESOURCES += \
    src/resources.qrc