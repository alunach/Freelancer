#ifndef UNIDADMENU_H
#define UNIDADMENU_H

#include <QWidget>
#include "mylibrary/share_static_include.h"

namespace Ui {
class UnidadMenu;
}

class UnidadMenu : public QWidget
{
    Q_OBJECT

public:
    explicit UnidadMenu(QWidget *parent = 0);
    ~UnidadMenu();

    QString getNombre() { return str_nombre_item; }

private slots:
    void on_pushButton_unid_clicked();

    void on_pushButton_kg_clicked();

    void on_pushButton_pollos_clicked();

protected:
    void showEvent(QShowEvent *event);
    void closeEvent(QCloseEvent *event);

signals:
    void closing();

private:
    Ui::UnidadMenu *ui;

    QString str_nombre_item;
};

#endif // UNIDADMENU_H
