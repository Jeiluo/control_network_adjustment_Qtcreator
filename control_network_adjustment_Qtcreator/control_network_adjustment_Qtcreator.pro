QT       += core gui
# armadillo需要把libopenblas.lib和libopenblas.dll放在当前文件夹下
INCLUDEPATH += "F:/Users/21910/Desktop/Programming/armadillo/armadillo-14.4.2/include"
LIBS += F:/Users/21910/Desktop/Programming/armadillo/libopenblas.lib
        F:/Users/21910/Desktop/Programming/armadillo/libopenblas.dll

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    calculate.cpp \
    data_storage.cpp \
    main.cpp \
    control_network_adjustment.cpp

HEADERS += \
    calculate.h \
    control_network_adjustment.h \
    data_storage.h

FORMS += \
    control_network_adjustment.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target
