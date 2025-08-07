#ifndef MANAGERSYSTEM_H
#define MANAGERSYSTEM_H

#include "mylibrary_global.h"
#include "persona/persona.h"

#include "shares.h"
#include <QTimer>

namespace Ui {
class ManagerSystem;
}

class MYLIBRARYSHARED_EXPORT ManagerSystem : public QMainWindow
{
    Q_OBJECT

public:
    explicit ManagerSystem(QWidget *parent = 0);
    ~ManagerSystem();

    void set_toolBar(QWidget* w);

    void showToolBar();
    void hideToolBar();

public slots:
    void on_shortCut_salir();

    void on_application_state_changed(Qt::ApplicationState state);

    void on_thread_started();

    void on_thread_finished();

    void on_timer_timeout_closing();

    void on_process_started();

    void on_timer_timeout();

    void on_process_backup_finished(int exitCode, QProcess::ExitStatus exitStatus);
    void on_process_backup2_finished(int exitCode, QProcess::ExitStatus exitStatus);
    void on_process_backup3_finished(int exitCode, QProcess::ExitStatus exitStatus);
    void on_process_backup4_finished(int exitCode, QProcess::ExitStatus exitStatus);
    void on_process_backup5_finished(int exitCode, QProcess::ExitStatus exitStatus);

    void on_process_ftp_finished(int exitCode, QProcess::ExitStatus exitStatus);

    void on_process_restore_finished(int exitCode, QProcess::ExitStatus exitStatus);

protected:
    void focusInEvent(QFocusEvent *fe);

    void focusOutEvent(QFocusEvent *fe);


    void showEvent(QShowEvent *se);

    void closeEvent(QCloseEvent* ce);

private slots:
    void on_actionPor_Producto_triggered();

private:
    bool eventFilter(QObject *, QEvent *);

private:
    Ui::ManagerSystem *ui;

    bool afterShow;

    QShortcut* shortCut_salir;

    QTimer* timer;

    SnackBarInfo* snackBar;

    QString id;

    //QString tipo_doc;
};

template class Q_DECL_EXPORT singleton<ManagerSystem>;

#endif // MANAGERSYSTEM_H
