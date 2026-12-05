QT += widgets

CONFIG += c++17
QT +=concurrent
# 网络模块（TCP/UDP 各页面依赖 QtNetwork）
QT += network
# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    dataconverter.cpp \
    errorhandler.cpp \
    formchilddataconversion.cpp \
    formdataconversion.cpp \
    formdateexchange.cpp \
    formtcpclinet.cpp \
    formtcpserver.cpp \
    formudplinet.cpp \
    formudpsever.cpp \
    inputvaildator.cpp \
    main.cpp \
    mainwindow.cpp \
    network.cpp

HEADERS += \
    dataconverter.h \
    errorhandler.h \
    formchilddataconversion.h \
    formdataconversion.h \
    formdateexchange.h \
    formtcpclinet.h \
    formtcpserver.h \
    formudplinet.h \
    formudpsever.h \
    inputvaildator.h \
    mainwindow.h \
    network.h

FORMS += \
    formchilddataconversion.ui \
    formdataconversion.ui \
    formdateexchange.ui \
    formtcpclinet.ui \
    formtcpserver.ui \
    formudplinet.ui \
    formudpsever.ui \
    mainwindow.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

RESOURCES += \
    imges.qrc
RC_FILE += applogo.rc
# Windows 下给 exe 文件本身加图标（资源管理器里显示的那个）
RC_ICONS = images/NDALogo.ico
