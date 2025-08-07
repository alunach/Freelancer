#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "managerglobal.h"

namespace Ui {
class MainWindow;
}

class MANAGERSHARED_EXPORT MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private:
    Ui::MainWindow *ui;
};

template class MANAGERSHARED_EXPORT Singleton<MainWindow>;

#endif // MAINWINDOW_H
