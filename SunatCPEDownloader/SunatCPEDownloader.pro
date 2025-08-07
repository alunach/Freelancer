#-------------------------------------------------
#
# Project created by QtCreator 2019-01-10T15:17:43
#
#-------------------------------------------------

QT       += core gui opengl sql webengine webenginewidgets charts network networkauth xml

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

TARGET = SunatCPEDownloader
TEMPLATE = app
DEFINES += MYLIBRARY_LIBRARY
# The following define makes your compiler emit warnings if you use
# any feature of Qt which has been marked as deprecated (the exact warnings
# depend on your compiler). Please consult the documentation of the
# deprecated API in order to know how to port your code away from it.
DEFINES += QT_DEPRECATED_WARNINGS

# You can also make your code fail to compile if you use deprecated APIs.
# In order to do so, uncomment the following line.
# You can also select to disable deprecated APIs only up to a certain version of Qt.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0


SOURCES += \
        main.cpp \
        mainwindow.cpp \
    browser.cpp \
    browserwindow.cpp \
    browser.cpp \
    browserwindow.cpp \
    downloadmanagerwidget.cpp \
    downloadwidget.cpp \
    main.cpp \
    mainwindow.cpp \
    tabwidget.cpp \
    webpage.cpp \
    webpopupwindow.cpp \
    webview.cpp

HEADERS += \
        mainwindow.h \
    mylibrary_global.h \
    browser.h \
    browserwindow.h \
    browser.h \
    browserwindow.h \
    downloadmanagerwidget.h \
    downloadwidget.h \
    mainwindow.h \
    mylibrary_global.h \
    tabwidget.h \
    webpage.h \
    webpopupwindow.h \
    webview.h

FORMS += \
        mainwindow.ui \
    certificateerrordialog.ui \
    downloadmanagerwidget.ui \
    downloadwidget.ui \
    mainwindow.ui \
    passworddialog.ui

RESOURCES += \
    data/simplebrowser.qrc
