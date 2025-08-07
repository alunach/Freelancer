#ifndef GRIDZONE_H
#define GRIDZONE_H

#include "mylibrary/mylibrary_global.h"
#include "mylibrary/mesawidget.h"

namespace Ui {
class GridZone;
}

class MYLIBRARYSHARED_EXPORT GridZone : public QWidget
{
    Q_OBJECT

public:
    explicit GridZone(QWidget *parent = 0);
    ~GridZone();

    void setTituloZona(QString str);
    void set_filas_columnas(int filas, int columnas);

    void setMozos_eco();
    void setComprobantes_eco();
    void select_comprobantes();

    void updateZone();

private slots:
    void on_spinBox_filas_valueChanged(int arg1);

    void on_spinBox_columnas_valueChanged(int arg1);

    void on_pushButton_addZona_clicked();

    void on_pushButton_minusZona_clicked();

    void on_pushButton_addMozo_clicked();

    void on_pushButton_minusMozo_clicked();

    void on_comboBox_tituloZona_currentTextChanged(const QString &arg1);

    void on_comboBox_tituloZona_activated(const QString &arg1);

    void on_pushButton_cancelarVentas_clicked();

private:
    void insert_mesa(int fila, int columna);
    void clean_mesas();
    void clean_void_mesas();
    void set_mesaWidget(int x, int y, QString zona);

protected:
    void showEvent(QShowEvent *event);

private:
    Ui::GridZone *ui;

};

#endif // GRIDZONE_H
