QT += core gui widgets

# 设置可执行文件名称
# 根据BUILD_TYPE设置不同的可执行文件名称
contains(BUILD_TYPE, arm) {
    TARGET = ArmChargerGUI
} else {
    TARGET = LinuxChargerGUI
}

# 明确指定使用Qt5
QT_VERSION_MAJOR = 5

# 添加库路径
LIBS += -L/usr/lib/x86_64-linux-gnu

# 明确链接Qt Widgets库
LIBS += -lQt5Widgets

# CONFIG += c++17
# CONFIG += c++17

# 根据构建类型配置交叉编译
contains(BUILD_TYPE, arm) {
    # 仅在ARM构建时应用交叉编译配置
    # 设置Qt5交叉编译库路径
    QT_INSTALL_PREFIX = /usr/aarch64-linux-gnu
    QMAKE_INCDIR_QT = $${QT_INSTALL_PREFIX}/include/qt5
    QMAKE_LIBDIR_QT = $${QT_INSTALL_PREFIX}/lib
    QMAKE_MKSPECS_DIR = $${QT_INSTALL_PREFIX}/lib/qt5/mkspecs
    QMAKE_MKSPEC = linux-g++

    # 添加库路径到链接器标志
    QMAKE_LFLAGS += -L$${QMAKE_LIBDIR_QT}

    # 设置交叉编译工具链

    # 设置交叉编译工具链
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
    # 使用绝对路径确保可执行文件输出到正确位置
    DESTDIR = $$PWD/bin
    INTERMEDIATE_DIR = $$PWD/build/intermediate/arm
    OBJECTS_DIR = $${INTERMEDIATE_DIR}/obj
    MOC_DIR = $${INTERMEDIATE_DIR}
    RCC_DIR = $${INTERMEDIATE_DIR}
    UI_DIR = $${INTERMEDIATE_DIR}
    
    # 设置.qmake.stash文件位置到build目录
    QMAKE_STASH = $$PWD/build/.qmake.stash.arm

    # 确保中间目录存在
    QMAKE_POST_LINK += mkdir -p $${INTERMEDIATE_DIR}/obj
    QMAKE_PRE_LINK += mkdir -p $$PWD/build
    message("配置为ARM aarch64交叉编译，中间文件统一存放于$${INTERMEDIATE_DIR}")
    message("QMake stash文件配置为: $$QMAKE_STASH")
}

# 本地构建配置
!contains(BUILD_TYPE, arm) {
    # 使用绝对路径确保可执行文件输出到正确位置
    DESTDIR = $$PWD/bin
    INTERMEDIATE_DIR = $$PWD/build/intermediate/local
    OBJECTS_DIR = $${INTERMEDIATE_DIR}/obj
    MOC_DIR = $${INTERMEDIATE_DIR}
    RCC_DIR = $${INTERMEDIATE_DIR}
    UI_DIR = $${INTERMEDIATE_DIR}
    
    # 设置.qmake.stash文件位置到build目录
    QMAKE_STASH = $$PWD/build/.qmake.stash.local

    # 确保中间目录存在
    QMAKE_POST_LINK += mkdir -p $${INTERMEDIATE_DIR}/obj
    QMAKE_PRE_LINK += mkdir -p $$PWD/build

    message("配置为本地编译，中间文件统一存放于$${INTERMEDIATE_DIR}")
    message("QMake stash文件配置为: $$QMAKE_STASH")
}

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x050000    # disables all the APIs deprecated before Qt 5.0.0

SOURCES += \
    src/app/main.cpp \
    src/ui/mainwindow/mainwindow.cpp \
    src/interface/businessinterface.cpp \
    src/statemanagement/uistatemanager.cpp \
    src/app/applicationcontroller.cpp \
    src/business/chargerbusiness.cpp \
    src/communication/ipcclient.cpp \
    src/ui/components/basewidget.cpp \
    src/ui/components/standbystatuswidget.cpp \
    src/ui/components/startingstatuswidget.cpp \
    src/ui/components/chargingstatuswidget.cpp \
    src/ui/components/chargedstatuswidget.cpp \
    src/ui/components/maintenancewidget.cpp \
    src/infrastructure/logging/logmanager.cpp \
    src/infrastructure/logging/logconfig.cpp \
    src/infrastructure/logging/logutils.cpp \
    src/infrastructure/eventbus/eventbus.cpp

HEADERS += \
    src/communication/ipcclient.h \
    src/business/chargerbusiness.h \
    src/ui/mainwindow/mainwindow.h \
    api/appstates.h \
    src/interface/businessinterface.h \
    src/statemanagement/uistatemanager.h \
    src/app/applicationcontroller.h \
    src/ui/components/basewidget.h \
    src/ui/components/standbystatuswidget.h \
    src/ui/components/startingstatuswidget.h \
    src/ui/components/chargingstatuswidget.h \
    src/ui/components/chargedstatuswidget.h \
    src/ui/components/maintenancewidget.h \
    api/interfacedefinitions.h \
    api/uistatedata.h \
    src/data/standbyinterface.h \
    src/data/startinginterface.h \
    src/data/charginginterface.h \
    src/data/chargedinterface.h \
    src/data/maintenanceinterface.h \
    src/infrastructure/logging/logmanager.h \
    src/infrastructure/logging/logconfig.h \
    src/infrastructure/logging/logmacros.h \
    src/infrastructure/eventbus/eventbus.h

FORMS += \
    src/ui/mainwindow/mainwindow.ui \
    src/ui/components/basewidget.ui \
    src/ui/components/standbystatuswidget.ui \
    src/ui/components/startingstatuswidget.ui \
    src/ui/components/chargingstatuswidget.ui \
    src/ui/components/chargedstatuswidget.ui \
    src/ui/components/maintenancewidget.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

RESOURCES += \
    src/resources/resources.qrc