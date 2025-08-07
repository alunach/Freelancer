#-------------------------------------------------
#
# Project created by QtCreator 2017-07-12T21:19:42
#
#-------------------------------------------------
CONFIG += c++14
QT       += core gui opengl sql webenginecore webenginewidgets charts printsupport

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

TARGET = Machelo
TEMPLATE = app

DEFINES += MYLIBRARY_LIBRARY SOAPSUNATCALL_LIBRARY
# DEFINES += WITH_GZIP WITH_DOM WITH_OPENSSL XMLSEC_CRYPTO_OPENSSL _WINSOCKAPI_
# The following define makes your compiler emit warnings if you use
# any feature of Qt which as been marked as deprecated (the exact warnings
# depend on your compiler). Please consult the documentation of the
# deprecated API in order to know how to port your code away from it.
DEFINES += QT_DEPRECATED_WARNINGS

# You can also make your code fail to compile if you use deprecated APIs.
# In order to do so, uncomment the following line.
# You can also select to disable deprecated APIs only up to a certain version of Qt.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0


SOURCES += \
    mylibrary/comboboxdelegate.cpp \
    mylibrary/database_connection.cpp \
    mylibrary/doublespinboxdelegate.cpp \
    mylibrary/lineedit.cpp \
    mylibrary/lineeditdelegate.cpp \
    mylibrary/lineeditnumberdelegate.cpp \
    mylibrary/mylibrary.cpp \
    mylibrary/reniecconsultadni.cpp \
    mylibrary/session.cpp \
    mylibrary/sistema.cpp \
    mylibrary/snackbarinfo.cpp \
    mylibrary/sunatconsultaruc.cpp \
    mylibrary/sunattipocambio.cpp \
    mylibrary/widgetnumber.cpp \    
    mylibrary/_startprogram.cpp \
    mylibrary/configuracion.cpp \
    mylibrary/login.cpp \
    mylibrary/managersystem.cpp \
    mylibrary/opcionesdb.cpp \
    mylibrary/toolbar.cpp \
    mylibrary/vercambio.cpp \
    mylibrary/verigv.cpp \
    main.cpp \
    comprobante/comprobante.cpp \
    persona/persona.cpp \
    producto/producto.cpp \
    comprobante/familia.cpp \
    comprobante/plato.cpp \
    comprobante/comprobantebuscar.cpp \
    mylibrary/adminpass.cpp \
    comprobante/previewticket.cpp \
    comprobante/sendmsg.cpp \
    comprobante/configgeneral.cpp \
    mylibrary/cambiarpass.cpp \
    mylibrary/cambiarcorreo.cpp \
    mylibrary/enviarmecorreo.cpp \
    persona/personamenu.cpp \
    persona/personabuscar.cpp \
    producto/productomenu.cpp \
    producto/productobuscar.cpp \
    comprobante/delivery.cpp \
    comprobante/pagar.cpp \
    comprobante/datosmodifcables.cpp \
    comprobante/anularcpe.cpp \
    comprobante/fraccionarcp.cpp \
    comprobante/dragwidget.cpp \
    mylibrary/piso.cpp \
    mylibrary/mesa.cpp \
    comprobante/reporte.cpp \
    comprobante/gridzone.cpp \
    mylibrary/mesawidget.cpp

HEADERS += \
    mylibrary/comboboxdelegate.h \
    mylibrary/database_connection.h \
    mylibrary/doublespinboxdelegate.h \
    mylibrary/lineedit.h \
    mylibrary/lineeditdelegate.h \
    mylibrary/lineeditnumberdelegate.h \
    mylibrary/mylibrary.h \
    mylibrary/mylibrary_global.h \
    mylibrary/reniecconsultadni.h \
    mylibrary/session.h \
    mylibrary/share_include.h \
    mylibrary/share_static_include.h \
    mylibrary/share_typedef.h \
    mylibrary/singleton.h \
    mylibrary/sistema.h \
    mylibrary/snackbarinfo.h \
    mylibrary/sunatconsultaruc.h \
    mylibrary/sunattipocambio.h \
    mylibrary/widgetnumber.h \
    mylibrary/_startprogram.h \
    mylibrary/configuracion.h \
    mylibrary/login.h \
    mylibrary/managersystem.h \
    mylibrary/modules_library.h \
    mylibrary/opcionesdb.h \
    mylibrary/shares.h \
    mylibrary/toolbar.h \
    mylibrary/vercambio.h \
    mylibrary/verigv.h \
    persona/persona_headers.h \
    producto/producto_headers.h \
    comprobante/comprobante_headers.h \
    comprobante/comprobante.h \
    persona/persona.h \
    producto/producto.h \
    comprobante/familia.h \
    comprobante/plato.h \
    comprobante/comprobantebuscar.h \
    mylibrary/adminpass.h \
    comprobante/previewticket.h \
    comprobante/sendmsg.h \
    comprobante/configgeneral.h \
    mylibrary/cambiarpass.h \
    mylibrary/cambiarcorreo.h \
    mylibrary/enviarmecorreo.h \
    persona/personamenu.h \
    persona/personabuscar.h \
    producto/productomenu.h \
    producto/productobuscar.h \
    comprobante/delivery.h \
    comprobante/pagar.h \
    comprobante/datosmodifcables.h \
    comprobante/anularcpe.h \
    comprobante/fraccionarcp.h \
    comprobante/dragwidget.h \
    mylibrary/piso.h \
    mylibrary/mesa.h \
    comprobante/reporte.h \
    comprobante/gridzone.h \
    mylibrary/mesawidget.h \
    mylibrary/filecomprobante.h

FORMS += \
    mylibrary/snackbarinfo.ui \
    mylibrary/configuracion.ui \
    mylibrary/login.ui \
    mylibrary/managersystem.ui \
    mylibrary/opcionesdb.ui \
    mylibrary/toolbar.ui \
    mylibrary/vercambio.ui \
    mylibrary/verigv.ui \
    comprobante/comprobante.ui \
    persona/persona.ui \
    producto/producto.ui \
    comprobante/familia.ui \
    comprobante/plato.ui \
    comprobante/comprobantebuscar.ui \
    mylibrary/adminpass.ui \
    comprobante/previewticket.ui \
    comprobante/sendmsg.ui \
    comprobante/configgeneral.ui \
    mylibrary/cambiarpass.ui \
    mylibrary/cambiarcorreo.ui \
    mylibrary/enviarmecorreo.ui \
    persona/personamenu.ui \
    persona/personabuscar.ui \
    producto/productomenu.ui \
    producto/productobuscar.ui \
    comprobante/delivery.ui \
    comprobante/pagar.ui \
    comprobante/datosmodifcables.ui \
    comprobante/anularcpe.ui \
    comprobante/fraccionarcp.ui \
    comprobante/dragwidget.ui \
    mylibrary/piso.ui \
    mylibrary/mesa.ui \
    comprobante/reporte.ui \
    comprobante/gridzone.ui \
    mylibrary/mesawidget.ui

RESOURCES += \
    iconos.qrc

win32:contains(QMAKE_HOST.arch, x86_64) {
    #MY LIBRARIES
    win32:CONFIG(release, debug|release): LIBS += -L$$PWD/../../build-QXlsx-Desktop_Qt_6_8_0_MSVC2019_64bit-Release/release/ -lQXlsx
    else:win32:CONFIG(debug, debug|release): LIBS += -L$$PWD/../../build-QXlsx-Desktop_Qt_6_8_0_MSVC2019_64bit-Debug/debug/ -lQXlsx
    else:unix: LIBS += -L$$PWD/../../build-QXlsx-Desktop_Qt_6_8_0_MSVC2019_64bit-Debug/ -lQtXlsxWriter


    # TESSERACT LIBRARY
    win32:CONFIG(release, debug|release): LIBS += -L$$PWD/../../../VS2019_Tesseract-master/vcpkg/installed/x64-windows/lib/ -llibpng16
    else:win32:CONFIG(debug, debug|release): LIBS += -L$$PWD/../../../VS2019_Tesseract-master/vcpkg/installed/x64-windows/lib/ -llibpng16d
    else:unix: LIBS += -L$$PWD/../../../VS2019_Tesseract-master/vcpkg/installed/x64-windows/lib/ -llibpng16

    win32:CONFIG(release, debug|release): LIBS += -L$$PWD/../../../VS2019_Tesseract-master/vcpkg/installed/x64-windows/lib/ -lwebp
    else:win32:CONFIG(debug, debug|release): LIBS += -L$$PWD/../../../VS2019_Tesseract-master/vcpkg/installed/x64-windows/lib/ -lwebpd
    else:unix: LIBS += -L$$PWD/../../../VS2019_Tesseract-master/vcpkg/installed/x64-windows/lib/ -lwebp

    win32:CONFIG(release, debug|release): LIBS += -L$$PWD/../../../VS2019_Tesseract-master/vcpkg/installed/x64-windows/lib/ -lleptonica-1.80.0
    else:win32:CONFIG(debug, debug|release): LIBS += -L$$PWD/../../../VS2019_Tesseract-master/vcpkg/installed/x64-windows/lib/ -lleptonica-1.80.0d
    else:unix: LIBS += -L$$PWD/../../../VS2019_Tesseract-master/vcpkg/installed/x64-windows/lib/ -lleptonica-1.80.0

    win32:CONFIG(release, debug|release): LIBS += -L$$PWD/../../../VS2019_Tesseract-master/vcpkg/installed/x64-windows/lib/ -ltesseract41
    else:win32:CONFIG(debug, debug|release): LIBS += -L$$PWD/../../../VS2019_Tesseract-master/vcpkg/installed/x64-windows/lib/ -ltesseract41d
    else:unix: LIBS += -L$$PWD/../../../VS2019_Tesseract-master/vcpkg/installed/x64-windows/lib/ -ltesseract41
} else {
    win32:CONFIG(release, debug|release): LIBS += -L$$PWD/../../build-QtXlsxWriter-Desktop_Qt_5_15_2_MSVC2019_32bit-Release/release/ -lQtXlsxWriter
    else:win32:CONFIG(debug, debug|release): LIBS += -L$$PWD/../../build-QtXlsxWriter-Desktop_Qt_5_15_2_MSVC2019_32bit-Debug/debug/ -lQtXlsxWriter
    else:unix: LIBS += -L$$PWD/../build-QtXlsxWriter-Desktop_Qt_5_15_2_MSVC2019_32bit-Debug/ -lQtXlsxWriter

    win32:CONFIG(release, debug|release): LIBS += -L$$PWD/../../build-SMTPEmail-Desktop_Qt_5_15_2_MSVC2019_32bit-Release/release/ -lSMTPEmail
    else:win32:CONFIG(debug, debug|release): LIBS += -L$$PWD/../../build-SMTPEmail-Desktop_Qt_5_15_2_MSVC2019_32bit-Debug/debug/ -lSMTPEmail
    else:unix: LIBS += -L$$PWD/../../build-SMTPEmail-Desktop_Qt_5_15_2_MSVC2019_32bit-Debug/ -lSMTPEmail
}

INCLUDEPATH += $$PWD/../../QXlsx/header
DEPENDPATH += $$PWD/../../QXlsx/header

INCLUDEPATH += $$PWD/'../../../../Documents/Visual Studio 2019/ServiceProject/ServiceProject'
DEPENDPATH += $$PWD/'../../../../Documents/Visual Studio 2019/ServiceProject/ServiceProject'

INCLUDEPATH += C:\gsoap-2.8\gsoap
DEPENDPATH += C:\gsoap-2.8\gsoap

INCLUDEPATH += C:\gsoap-2.8\gsoap\plugin
DEPENDPATH += C:\gsoap-2.8\gsoap\plugin

INCLUDEPATH += C:\gsoap-2.8\gsoap\import
DEPENDPATH += C:\gsoap-2.8\gsoap\import

INCLUDEPATH += C:\openssl1_1-win-build-master\build-VS2019\x64\Release\include
INCLUDEPATH += C:\openssl1_1-win-build-master\build-VS2019\x64\Release\include

INCLUDEPATH += $$PWD/../../../VS2019_Tesseract-master/vcpkg/installed/x64-windows/include
DEPENDPATH += $$PWD/../../../VS2019_Tesseract-master/vcpkg/installed/x64-windows/include

INCLUDEPATH += $$PWD/'../../../../Documents/Visual Studio 2019/libxslt-win-build'
DEPENDPATH += $$PWD/'../../../../Documents/Visual Studio 2019/libxslt-win-build'

INCLUDEPATH += $$PWD/'../../../../Documents/Visual Studio 2019/libxslt-win-build'
DEPENDPATH += $$PWD/'../../../../Documents/Visual Studio 2019/libxslt-win-build'

INCLUDEPATH += $$PWD/'../../../../Documents/Visual Studio 2019/libiconv-win-build/include'
DEPENDPATH += $$PWD/'../../../../Documents/Visual Studio 2019/libiconv-win-build/include'

INCLUDEPATH += $$PWD/'../../../../Documents/Visual Studio 2019/zlib-win-build'
DEPENDPATH += $$PWD/'../../../../Documents/Visual Studio 2019/zlib-win-build'

INCLUDEPATH += $$PWD/'../../../../Documents/Visual Studio 2019/libxml2-win-build/include'
DEPENDPATH += $$PWD/'../../../../Documents/Visual Studio 2019/libxml2-win-build/include'

INCLUDEPATH += $$PWD/'../../../../Documents/Visual Studio 2019/xmlsec/include'
DEPENDPATH += $$PWD/'../../../../Documents/Visual Studio 2019/xmlsec/include'

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target
