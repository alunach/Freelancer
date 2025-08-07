#ifndef CROQUIS_H
#define CROQUIS_H

#include "mylibrary/mylibrary_global.h"
#include "persona/personabuscar.h"
#include "mylibrary/mesa.h"
#include "mylibrary/piso.h"

namespace Ui {
class Croquis;
}

class MYLIBRARYSHARED_EXPORT Croquis : public QWidget
{
    Q_OBJECT

public:
    explicit Croquis(QWidget *parent = 0);
    ~Croquis();

    void setBus(QDate fviaje, QTime hviaje, QString placa);

private:
    void clean_mesas();
    void clean_pisos();
    void clean_void_mesas();
    void clean_void_pisos();

private slots:
    void on_spinBox_fil_pisos_valueChanged(int arg1);

    void on_spinBox_col_pisos_valueChanged(int arg1);

    void on_spinBox_fil_mesas_valueChanged(int arg1);

    void on_spinBox_col_mesas_valueChanged(int arg1);
private:
    void fill_pisos();
    void fill_mesas();

private slots:
    void on_piso_escogerAct_triggered(QAction* action);

    void on_piso_nuevoAct_triggered(QAction* action);

    void on_mesa_venderAct_triggered(QAction* action);

    void on_mesa_reservarAct_triggered(QAction* action);

    void on_mesa_anularAct_triggered(QAction* action);

    void on_mesa_nuevoAct_triggered(QAction* action);

    void on_closing_piso();

    void on_closing_mesa();

    void on_pushButton_edit_conductor1_clicked();

    void on_pushButton_edit_conductor2_clicked();

protected:
    void showEvent(QShowEvent *event);

private:
    Ui::Croquis *ui;

    QToolButton* tb_currentPiso;
    QToolButton* tb_currentMesa;
};

#endif // CROQUIS_H
