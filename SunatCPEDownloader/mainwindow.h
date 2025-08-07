#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QWebEngineView>
#include <QWebEnginePage>
#include <QTimer>
#include <QWebEngineProfile>
#include <QWebEngineCookieStore>

//#include "downloadmanager.h"

#include "mylibrary_global.h"

namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = 0);
    ~MainWindow();

private slots :
    void loadFinished(bool b);

    void loadFinished_login(bool b);

    void loadFinished_consultarCPE(bool b);

    void loadFinished_downloader(bool b);

    void downloadRequested(QWebEngineDownloadItem* download);

    void on_timer_formConsultar_timeout();

private:
    Ui::MainWindow *ui;

    QWebEngineView* view_consultaRuc;
    QTimer* timer_formConsultar;

    QWebEngineView* view_iFrameApplication;

    QWebEngineView* view_downloader;
};

#endif // MAINWINDOW_H
