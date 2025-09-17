QT       += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    entity/gpgga.cpp \
    entity/gpgsa.cpp \
    entity/gpgsv.cpp \
    entity/gprmc.cpp \
    entity/nmea.cpp \
    main.cpp \
    mainwindow.cpp \
    nmeaprocessor.cpp

HEADERS += \
    entity/gpgga.h \
    entity/gpgsa.h \
    entity/gpgsv.h \
    entity/gprmc.h \
    entity/nmea.h \
    mainwindow.h \
    nmeaprocessor.h

FORMS += \
    mainwindow.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target
