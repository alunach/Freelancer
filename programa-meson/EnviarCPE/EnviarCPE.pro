#-------------------------------------------------
#
# Project created by QtCreator 2018-10-08T23:04:28
#
#-------------------------------------------------

CONFIG += c++11
QT       += core gui opengl sql webengine webenginewidgets charts network networkauth xml

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

TARGET = EnviarCPE
TEMPLATE = app

DEFINES += MYLIBRARY_LIBRARY SOAPSUNATCALL_LIBRARY
DEFINES += WITH_GZIP WITH_DOM WITH_OPENSSL XMLSEC_CRYPTO_OPENSSL _WINSOCKAPI_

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
    mylibrary/_startprogram.cpp \
    mylibrary/adminpass.cpp \
    mylibrary/cambiarcorreo.cpp \
    mylibrary/cambiarpass.cpp \
    mylibrary/comboboxdelegate.cpp \
    mylibrary/configuracion.cpp \
    mylibrary/database_connection.cpp \
    mylibrary/doublespinboxdelegate.cpp \
    mylibrary/enviarmecorreo.cpp \
    mylibrary/lineedit.cpp \
    mylibrary/lineeditdelegate.cpp \
    mylibrary/lineeditnumberdelegate.cpp \
    mylibrary/login.cpp \
    mylibrary/managersystem.cpp \
    mylibrary/mylibrary.cpp \
    mylibrary/opcionesdb.cpp \
    mylibrary/reniecconsultadni.cpp \
    mylibrary/session.cpp \
    mylibrary/sistema.cpp \
    mylibrary/snackbarinfo.cpp \
    mylibrary/sunatconsultaruc.cpp \
    mylibrary/sunattipocambio.cpp \
    mylibrary/toolbar.cpp \
    mylibrary/vercambio.cpp \
    mylibrary/verigv.cpp \
    mylibrary/widgetnumber.cpp \
    persona/persona.cpp \
    persona/personabuscar.cpp \
    persona/personaclientedni.cpp \
    persona/personaclienteruc.cpp \
    persona/personamenu.cpp \
    persona/personaproveedor.cpp \
    persona/personatransportista.cpp \
    persona/personausuario.cpp

HEADERS += \
    mylibrary/_startprogram.h \
    mylibrary/adminpass.h \
    mylibrary/cambiarcorreo.h \
    mylibrary/cambiarpass.h \
    mylibrary/comboboxdelegate.h \
    mylibrary/configuracion.h \
    mylibrary/database_connection.h \
    mylibrary/doublespinboxdelegate.h \
    mylibrary/enviarmecorreo.h \
    mylibrary/lineedit.h \
    mylibrary/lineeditdelegate.h \
    mylibrary/lineeditnumberdelegate.h \
    mylibrary/login.h \
    mylibrary/managersystem.h \
    mylibrary/modules_library.h \
    mylibrary/mylibrary.h \
    mylibrary/mylibrary_global.h \
    mylibrary/opcionesdb.h \
    mylibrary/reniecconsultadni.h \
    mylibrary/session.h \
    mylibrary/share_include.h \
    mylibrary/share_static_include.h \
    mylibrary/share_typedef.h \
    mylibrary/shares.h \
    mylibrary/singleton.h \
    mylibrary/sistema.h \
    mylibrary/snackbarinfo.h \
    mylibrary/sunatconsultaruc.h \
    mylibrary/sunattipocambio.h \
    mylibrary/toolbar.h \
    mylibrary/vercambio.h \
    mylibrary/verigv.h \
    mylibrary/widgetnumber.h \
    persona/persona.h \
    persona/persona_headers.h \
    persona/personabuscar.h \
    persona/personaclientedni.h \
    persona/personaclienteruc.h \
    persona/personamenu.h \
    persona/personaproveedor.h \
    persona/personatransportista.h \
    persona/personausuario.h \
    persona/usuario.h

FORMS += \
    mylibrary/adminpass.ui \
    mylibrary/cambiarcorreo.ui \
    mylibrary/cambiarpass.ui \
    mylibrary/configuracion.ui \
    mylibrary/enviarmecorreo.ui \
    mylibrary/login.ui \
    mylibrary/managersystem.ui \
    mylibrary/opcionesdb.ui \
    mylibrary/snackbarinfo.ui \
    mylibrary/toolbar.ui \
    mylibrary/vercambio.ui \
    mylibrary/verigv.ui \
    persona/persona.ui \
    persona/personabuscar.ui \
    persona/personaclientedni.ui \
    persona/personaclienteruc.ui \
    persona/personamenu.ui \
    persona/personaproveedor.ui \
    persona/personatransportista.ui \
    persona/personausuario.ui

win32:contains(QMAKE_HOST.arch, x86_64) {
    win32:CONFIG(release, debug|release): LIBS += -L$$PWD/../../../VS2015_Tesseract-master/x64/release/ -lzlib
    else:win32:CONFIG(debug, debug|release): LIBS += -L$$PWD/../../../VS2015_Tesseract-master/x64/debug/ -lzlib
    else:unix: LIBS += -L$$PWD/../../../VS2015_Tesseract-master/x64/ -lzlib

    win32:CONFIG(release, debug|release): LIBS += -L$$PWD/../../../VS2015_Tesseract-master/x64/release/ -lgiflib
    else:win32:CONFIG(debug, debug|release): LIBS += -L$$PWD/../../../VS2015_Tesseract-master/x64/debug/ -lgiflib
    else:unix: LIBS += -L$$PWD/../../../VS2015_Tesseract-master/x64/ -lgiflib

    win32:CONFIG(release, debug|release): LIBS += -L$$PWD/../../../VS2015_Tesseract-master/x64/release/ -llibjpeg
    else:win32:CONFIG(debug, debug|release): LIBS += -L$$PWD/../../../VS2015_Tesseract-master/x64/debug/ -llibjpeg
    else:unix: LIBS += -L$$PWD/../../../VS2015_Tesseract-master/x64/ -llibjpeg

    win32:CONFIG(release, debug|release): LIBS += -L$$PWD/../../../VS2015_Tesseract-master/x64/release/ -llibpng
    else:win32:CONFIG(debug, debug|release): LIBS += -L$$PWD/../../../VS2015_Tesseract-master/x64/debug/ -llibpng
    else:unix: LIBS += -L$$PWD/../../../VS2015_Tesseract-master/x64/ -llibpng

    win32:CONFIG(release, debug|release): LIBS += -L$$PWD/../../../VS2015_Tesseract-master/x64/release/ -llibtiff
    else:win32:CONFIG(debug, debug|release): LIBS += -L$$PWD/../../../VS2015_Tesseract-master/x64/debug/ -llibtiff
    else:unix: LIBS += -L$$PWD/../../../VS2015_Tesseract-master/x64/ -llibtiff

    win32:CONFIG(release, debug|release): LIBS += -L$$PWD/../../../VS2015_Tesseract-master/x64/release/ -llibwebp
    else:win32:CONFIG(debug, debug|release): LIBS += -L$$PWD/../../../VS2015_Tesseract-master/x64/debug/ -llibwebp
    else:unix: LIBS += -L$$PWD/../../../VS2015_Tesseract-master/x64/ -llibwebp

    win32:CONFIG(release, debug|release): LIBS += -L$$PWD/../../../VS2015_Tesseract-master/x64/release/ -lopenjpeg
    else:win32:CONFIG(debug, debug|release): LIBS += -L$$PWD/../../../VS2015_Tesseract-master/x64/debug/ -lopenjpeg
    else:unix: LIBS += -L$$PWD/../../../VS2015_Tesseract-master/x64/ -lopenjpeg

    win32:CONFIG(release, debug|release): LIBS += -L$$PWD/../../../VS2015_Tesseract-master/x64/release/ -lliblept
    else:win32:CONFIG(debug, debug|release): LIBS += -L$$PWD/../../../VS2015_Tesseract-master/x64/debug/ -lliblept
    else:unix: LIBS += -L$$PWD/../../../VS2015_Tesseract-master/x64/ -lliblept

    win32:CONFIG(release, debug|release): LIBS += -L$$PWD/../../../VS2015_Tesseract-master/x64/release/ -llibtesseract
    else:win32:CONFIG(debug, debug|release): LIBS += -L$$PWD/../../../VS2015_Tesseract-master/x64/debug/ -llibtesseract
    else:unix: LIBS += -L$$PWD/../../../VS2015_Tesseract-master/x64/ -llibtesseract

    win32:CONFIG(release, debug|release): LIBS += -L$$PWD/../../build-QtXlsxWriter-Desktop_Qt_5_10_1_MSVC2015_64bit-Release/release/ -lQtXlsxWriter
    else:win32:CONFIG(debug, debug|release): LIBS += -L$$PWD/../../build-QtXlsxWriter-Desktop_Qt_5_10_1_MSVC2015_64bit-Debug/debug/ -lQtXlsxWriter
    else:unix: LIBS += -L$$PWD/../../build-QtXlsxWriter-Desktop_Qt_5_10_1_MSVC2015_64bit-Debug/ -lQtXlsxWriter

    win32:CONFIG(release, debug|release): LIBS += -L$$PWD/../../build-SMTPEmail-Desktop_Qt_5_10_1_MSVC2015_64bit-Release/release/ -lSMTPEmail
    else:win32:CONFIG(debug, debug|release): LIBS += -L$$PWD/../../build-SMTPEmail-Desktop_Qt_5_10_1_MSVC2015_64bit-Debug/debug/ -lSMTPEmail
    else:unix: LIBS += -L$$PWD/../../build-SMTPEmail-Desktop_Qt_5_10_1_MSVC2015_64bit-Debug/ -lSMTPEmail

} else {
    win32:CONFIG(release, debug|release): LIBS += -L$$PWD/../../../VS2015_Tesseract-master/release/ -lzlib
    else:win32:CONFIG(debug, debug|release): LIBS += -L$$PWD/../../../VS2015_Tesseract-master/debug/ -lzlib
    else:unix: LIBS += -L$$PWD/../../../VS2015_Tesseract-master/ -lzlib

    win32:CONFIG(release, debug|release): LIBS += -L$$PWD/../../../VS2015_Tesseract-master/release/ -lgiflib
    else:win32:CONFIG(debug, debug|release): LIBS += -L$$PWD/../../../VS2015_Tesseract-master/debug/ -lgiflib
    else:unix: LIBS += -L$$PWD/../../../VS2015_Tesseract-master/x64/ -lgiflib

    win32:CONFIG(release, debug|release): LIBS += -L$$PWD/../../../VS2015_Tesseract-master/release/ -llibjpeg
    else:win32:CONFIG(debug, debug|release): LIBS += -L$$PWD/../../../VS2015_Tesseract-master/debug/ -llibjpeg
    else:unix: LIBS += -L$$PWD/../../../VS2015_Tesseract-master/ -llibjpeg

    win32:CONFIG(release, debug|release): LIBS += -L$$PWD/../../../VS2015_Tesseract-master/release/ -llibpng
    else:win32:CONFIG(debug, debug|release): LIBS += -L$$PWD/../../../VS2015_Tesseract-master/debug/ -llibpng
    else:unix: LIBS += -L$$PWD/../../../VS2015_Tesseract-master/ -llibpng

    win32:CONFIG(release, debug|release): LIBS += -L$$PWD/../../../VS2015_Tesseract-master/release/ -llibtiff
    else:win32:CONFIG(debug, debug|release): LIBS += -L$$PWD/../../../VS2015_Tesseract-master/debug/ -llibtiff
    else:unix: LIBS += -L$$PWD/../../../VS2015_Tesseract-master/ -llibtiff

    win32:CONFIG(release, debug|release): LIBS += -L$$PWD/../../../VS2015_Tesseract-master/release/ -llibwebp
    else:win32:CONFIG(debug, debug|release): LIBS += -L$$PWD/../../../VS2015_Tesseract-master/debug/ -llibwebp
    else:unix: LIBS += -L$$PWD/../../../VS2015_Tesseract-master/ -llibwebp

    win32:CONFIG(release, debug|release): LIBS += -L$$PWD/../../../VS2015_Tesseract-master/release/ -lopenjpeg
    else:win32:CONFIG(debug, debug|release): LIBS += -L$$PWD/../../../VS2015_Tesseract-master/debug/ -lopenjpeg
    else:unix: LIBS += -L$$PWD/../../../VS2015_Tesseract-master/ -lopenjpeg

    win32:CONFIG(release, debug|release): LIBS += -L$$PWD/../../../VS2015_Tesseract-master/release/ -lliblept
    else:win32:CONFIG(debug, debug|release): LIBS += -L$$PWD/../../../VS2015_Tesseract-master/debug/ -lliblept
    else:unix: LIBS += -L$$PWD/../../../VS2015_Tesseract-master/ -lliblept

    win32:CONFIG(release, debug|release): LIBS += -L$$PWD/../../../VS2015_Tesseract-master/release/ -llibtesseract
    else:win32:CONFIG(debug, debug|release): LIBS += -L$$PWD/../../../VS2015_Tesseract-master/debug/ -llibtesseract
    else:unix: LIBS += -L$$PWD/../../../VS2015_Tesseract-master/ -llibtesseract

    win32:CONFIG(release, debug|release): LIBS += -L$$PWD/../../build-QtXlsxWriter-Desktop_Qt_5_10_1_MSVC2015_32bit-Release/release/ -lQtXlsxWriter
    else:win32:CONFIG(debug, debug|release): LIBS += -L$$PWD/../../build-QtXlsxWriter-Desktop_Qt_5_10_1_MSVC2015_32bit-Debug/debug/ -lQtXlsxWriter
    else:unix: LIBS += -L$$PWD/../../build-QtXlsxWriter-Desktop_Qt_5_10_1_MSVC2015_32bit-Debug/ -lQtXlsxWriter

    win32:CONFIG(release, debug|release): LIBS += -L$$PWD/../../build-SMTPEmail-Desktop_Qt_5_10_1_MSVC2015_32bit-Release/release/ -lSMTPEmail
    else:win32:CONFIG(debug, debug|release): LIBS += -L$$PWD/../../build-SMTPEmail-Desktop_Qt_5_10_1_MSVC2015_32bit-Debug/debug/ -lSMTPEmail
    else:unix: LIBS += -L$$PWD/../../build-SMTPEmail-Desktop_Qt_5_10_1_MSVC2015_32bit-Debug/ -lSMTPEmail
}
    INCLUDEPATH += $$PWD/../../../VS2015_Tesseract-master/zlib/include
    DEPENDPATH += $$PWD/../../../VS2015_Tesseract-master/zlib/include

    INCLUDEPATH += $$PWD/../../../VS2015_Tesseract-master/giflib
    DEPENDPATH += $$PWD/../../../VS2015_Tesseract-master/giflib

    INCLUDEPATH += $$PWD/../../../VS2015_Tesseract-master/libjpeg
    DEPENDPATH += $$PWD/../../../VS2015_Tesseract-master/libjpeg

    INCLUDEPATH += $$PWD/../../../VS2015_Tesseract-master/libpng
    DEPENDPATH += $$PWD/../../../VS2015_Tesseract-master/libpng

    INCLUDEPATH += $$PWD/../../../VS2015_Tesseract-master/libtiff
    DEPENDPATH += $$PWD/../../../VS2015_Tesseract-master/libtiff

    INCLUDEPATH += $$PWD/../../../VS2015_Tesseract-master/libwebp/src
    DEPENDPATH += $$PWD/../../../VS2015_Tesseract-master/libwebp/src

    INCLUDEPATH += $$PWD/../../../VS2015_Tesseract-master/openjpeg
    DEPENDPATH += $$PWD/../../../VS2015_Tesseract-master/openjpeg

    INCLUDEPATH += $$PWD/../../../VS2015_Tesseract-master/liblept
    DEPENDPATH += $$PWD/../../../VS2015_Tesseract-master/liblept

    INCLUDEPATH += $$PWD/../../../VS2015_Tesseract-master/leptonica/src
    DEPENDPATH += $$PWD/../../../VS2015_Tesseract-master/leptonica/src

    INCLUDEPATH += $$PWD/../../../VS2015_Tesseract-master\tesseract_3.04\api
    INCLUDEPATH += $$PWD/../../../VS2015_Tesseract-master\tesseract_3.04\ccmain
    INCLUDEPATH += $$PWD/../../../VS2015_Tesseract-master\tesseract_3.04\ccstruct
    INCLUDEPATH += $$PWD/../../../VS2015_Tesseract-master\tesseract_3.04\ccutil
    INCLUDEPATH += $$PWD/../../../VS2015_Tesseract-master\tesseract_3.04\classify
    INCLUDEPATH += $$PWD/../../../VS2015_Tesseract-master\tesseract_3.04\cube
    INCLUDEPATH += $$PWD/../../../VS2015_Tesseract-master\tesseract_3.04\cutil
    INCLUDEPATH += $$PWD/../../../VS2015_Tesseract-master\tesseract_3.04\dict
    INCLUDEPATH += $$PWD/../../../VS2015_Tesseract-master\tesseract_3.04\neural_networks\runtime
    INCLUDEPATH += $$PWD/../../../VS2015_Tesseract-master\tesseract_3.04\opencl
    INCLUDEPATH += $$PWD/../../../VS2015_Tesseract-master\tesseract_3.04\textord
    INCLUDEPATH += $$PWD/../../../VS2015_Tesseract-master\tesseract_3.04\training
    INCLUDEPATH += $$PWD/../../../VS2015_Tesseract-master\tesseract_3.04\viewer
    INCLUDEPATH += $$PWD/../../../VS2015_Tesseract-master\tesseract_3.04\vs2010\port
    INCLUDEPATH += $$PWD/../../../VS2015_Tesseract-master\tesseract_3.04\wordrec

    DEPENDPATH += $$PWD/../../../VS2015_Tesseract-master\liblept
    DEPENDPATH += $$PWD/../../../VS2015_Tesseract-master\leptonica\src
    DEPENDPATH += $$PWD/../../../VS2015_Tesseract-master\tesseract_3.04\api
    DEPENDPATH += $$PWD/../../../VS2015_Tesseract-master\tesseract_3.04\ccmain
    DEPENDPATH += $$PWD/../../../VS2015_Tesseract-master\tesseract_3.04\ccmain
    DEPENDPATH += $$PWD/../../../VS2015_Tesseract-master\tesseract_3.04\ccutil
    DEPENDPATH += $$PWD/../../../VS2015_Tesseract-master\tesseract_3.04\classify
    DEPENDPATH += $$PWD/../../../VS2015_Tesseract-master\tesseract_3.04\cube
    DEPENDPATH += $$PWD/../../../VS2015_Tesseract-master\tesseract_3.04\cutil
    DEPENDPATH += $$PWD/../../../VS2015_Tesseract-master\tesseract_3.04\dict
    DEPENDPATH += $$PWD/../../../VS2015_Tesseract-master\tesseract_3.04\neural_networks\runtime
    DEPENDPATH += $$PWD/../../../VS2015_Tesseract-master\tesseract_3.04\opencl
    DEPENDPATH += $$PWD/../../../VS2015_Tesseract-master\tesseract_3.04\textord
    DEPENDPATH += $$PWD/../../../VS2015_Tesseract-master\tesseract_3.04\training
    DEPENDPATH += $$PWD/../../../VS2015_Tesseract-master\tesseract_3.04\viewer
    DEPENDPATH += $$PWD/../../../VS2015_Tesseract-master\tesseract_3.04\vs2010\port
    DEPENDPATH += $$PWD/../../../VS2015_Tesseract-master\tesseract_3.04\wordrec

    INCLUDEPATH += $$PWD/../../QtXlsxWriter
    DEPENDPATH += $$PWD/../../QtXlsxWriter

    INCLUDEPATH += $$PWD/../../SmtpClient-for-Qt-1.1\src
    DEPENDPATH += $$PWD/../../SmtpClient-for-Qt-1.1\src

    INCLUDEPATH += $$PWD/../../SmtpClient-for-Qt-1.1\src
    DEPENDPATH += $$PWD/../../SmtpClient-for-Qt-1.1\src

    INCLUDEPATH += C:\gsoap-2.8\gsoap\plugin
    DEPENDPATH += C:\gsoap-2.8\gsoap\plugin


INCLUDEPATH += C:\openssl-1.0.2j\inc32
DEPENDPATH += C:\openssl-1.0.2j\inc32

INCLUDEPATH += C:\openssl-1.0.2j\crypto
DEPENDPATH += C:\openssl-1.0.2j\crypto

INCLUDEPATH += C:\gsoap-2.8\gsoap\import
DEPENDPATH += C:\gsoap-2.8\gsoap\import

INCLUDEPATH += C:\gsoap-2.8\gsoap\plugin
DEPENDPATH += C:\gsoap-2.8\gsoap\import


win32:CONFIG(release, debug|release): LIBS += -L'C:/Users/$(USERNAME)/Documents/Visual Studio 2015/Projects/ServiceProject/x64/release/' -lServiceProject
else:win32:CONFIG(debug, debug|release): LIBS += -L'C:/Users/$(USERNAME)/Documents/Visual Studio 2015/Projects/ServiceProject/x64/debug/' -lServiceProject
else:unix: LIBS += -L'C:/Users/$(USERNAME)/Documents/Visual Studio 2015/Projects/ServiceProject/x64/' -lServiceProject

INCLUDEPATH += 'C:/Users/$(USERNAME)/Documents/Visual Studio 2015/Projects/ServiceProject/ServiceProject'
DEPENDPATH += 'C:/Users/$(USERNAME)/Documents/Visual Studio 2015/Projects/ServiceProject/ServiceProject'


RESOURCES += \
    iconos.qrc


