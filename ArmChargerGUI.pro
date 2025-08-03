QT += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    main.cpp \
    mainwindow.cpp \
    statemanager.cpp \
    business/chargemanager.cpp \
    ui/components/basewidget.cpp \
    ui/components/standbystatuswidget.cpp \
    ui/components/startingstatuswidget.cpp \
    ui/components/chargingstatuswidget.cpp \
    ui/components/chargedstatuswidget.cpp \
    ui/components/maintenancewidget.cpp

HEADERS += \
    mainwindow.h \
    statemanager.h \
    business/chargemanager.h \
    ui/components/basewidget.h \
    ui/components/standbystatuswidget.h \
    ui/components/startingstatuswidget.h \
    ui/components/chargingstatuswidget.h \
    ui/components/chargedstatuswidget.h \
    ui/components/maintenancewidget.h

FORMS += \
    mainwindow.ui \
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
    resources.qrc