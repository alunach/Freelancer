#ifndef MANAGERGLOBAL_H
#define MANAGERGLOBAL_H

#include <QtCore/qglobal.h>
//INCLUDES

#include <QMainWindow>
#include <QWidget>
#include <QByteArray>
#include <QApplication>
#include <QLineEdit>
#include <QString>
#include <QStatusBar>
#include <QMenuBar>
#include <QMenu>
#include <QWebEngineView>
#include <QWebEnginePage>
#include <QWebEngineProfile>
#include <QWebEngineCookieStore>
#include <QDesktopWidget>
#include <QMessageBox>
#include <QSharedData>
#include <QDebug>
#include <QSqlError>
#include <QShortcut>
#include <QtGui>
#include <QMenu>
#include <QFontDialog>
#include <QColorDialog>
#include <QToolButton>
#include <QPixmap>
#include <QPushButton>
#include <QLineEdit>
#include <QComboBox>
#include <QSplitter>
#include <QSplitterHandle>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QString>
#include <QVariant>
#include <QSqlRecord>
#include <QDebug>
#include <QHeaderView>
#include <QSqlQueryModel>
#include <QSqlRelationalTableModel>
#include <QModelIndex>
#include <QSqlRelationalTableModel>
#include <QTableView>
#include <QDateTimeEdit>
#include <QStandardItemModel>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QEvent>
#include <QKeyEvent>
#include <QList>
#include <QStandardItemModel>
#include <QTreeWidget>
#include <QTreeWidgetItem>
#include <QListWidget>
#include <QStringList>
#include <QTextEdit>
#include <QTextDocument>
#include <QTimer>
#include <QCloseEvent>
#include <QHideEvent>
#include <QShowEvent>
#include <QMouseEvent>
#include <QFormLayout>
#include <QDate>
#include <QScrollBar>
#include <QHeaderView>
#include <QCompleter>
#include <QFrame>
#include <QTime>
#include <QTimer>
#include <QObject>
#include <QPrinter>
#include <QPrinterInfo>
#include <QPrintDialog>
#include <QPainter>
#include <QFile>
#include <QFileDialog>
#include <QLabel>
#include <QItemDelegate>
#include <QCheckBox>
#include <QStylePainter>
#include <QGraphicsScene>
#include <QGraphicsView>
#include <QGraphicsPixmapItem>
#include <QGuiApplication>
#include <QDoubleSpinBox>
#include <QProcess>
#include <QList>
#include <QHostInfo>
#include <QNetworkInterface>
#include <QKeyEvent>
#include <QAbstractItemView>
#include <QtMath>

// my includes
#if defined(MANAGER_LIBRARY)
#  define MANAGERSHARED_EXPORT Q_DECL_EXPORT
#else
#  define MANAGERSHARED_EXPORT Q_DECL_IMPORT
#endif

#include "singleton.h"

#include "categoriasql.h"
#include "comprobantedatasql.h"
#include "comprobantehascomprobantesql.h"
#include "comprobantehaspersonasql.h"
#include "comprobantehasproductosql.h"
#include "comprobantesql.h"
#include "gruposql.h"
#include "itemsql.h"
#include "medidasql.h"
#include "personahasusuariosql.h"
#include "personasql.h"
#include "unidadsql.h"
#include "usuariosql.h"
#include "valorsql.h"

#include "mainwindow.h"



#endif // MANAGERGLOBAL_H
