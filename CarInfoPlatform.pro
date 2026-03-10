QT       += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    database/dbmanager.cpp \
    main.cpp \
    mainwindow.cpp \
    modules/login/logindialog.cpp \
    modules/user_vehicle/userwidget.cpp \
    modules/user_vehicle/vehicleeditdialog.cpp \
    modules/user_vehicle/vehiclewidget.cpp \
    utils/helper.cpp

HEADERS += \
    database/dbmanager.h \
    mainwindow.h \
    modules/login/logindialog.h \
    modules/user_vehicle/userwidget.h \
    modules/user_vehicle/vehicleeditdialog.h \
    modules/user_vehicle/vehiclewidget.h \
    utils/constants.h \
    utils/helper.h

FORMS += \
    mainwindow.ui \
    modules/login/logindialog.ui \
    modules/user_vehicle/userwidget.ui \
    modules/user_vehicle/vehicleeditdialog.ui \
    modules/user_vehicle/vehiclewidget.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

QT +=sql
