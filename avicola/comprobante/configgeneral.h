#ifndef CONFIGGENERAL_H
#define CONFIGGENERAL_H

#include "mylibrary/mylibrary_global.h"
#include "mylibrary/widgetevents.h"
#include "mylibrary/sunatconsultaruc.h"
#include "mylibrary/reniecconsultadni.h"
#include "cliente.h"
#include "producto/producto.h"
#include "mylibrary/adminpass.h"
#include "producto/categoria.h"

namespace Ui {
class ConfigGeneral;
}

class MYLIBRARYSHARED_EXPORT ConfigGeneral : public QWidget
{
    Q_OBJECT

public:
    explicit ConfigGeneral(QWidget *parent = 0);
    ~ConfigGeneral();

    void setFondoTapiz(QString fondoTapiz);

    QString getClave();

    int getCategoriaFilas();

    int getCategoriaColumnas();

    int getProductoFilas();

    int getProductoColumnas();

    QString getFondoTapiz();

    void clean_categorias();

    void clean_productos();

    void select_categorias();

    void select_productos(QString categoria);

private slots:
    void on_categoria_closing();

    void on_producto_closing();

    void on_categoria_fontAct_triggered(QAction* act);

    void on_categoria_colorAct_triggered(QAction* act);

    void on_categoria_color_de_fondo_Act_triggered(QAction* act);

    void on_categoria_categoriaAct_triggered(QAction* act);

    void on_producto_fontAct_triggered(QAction* act);

    void on_producto_colorAct_triggered(QAction* act);

    void on_producto_color_de_fondo_Act_triggered(QAction* act);

    void on_producto_insumoAct_triggered(QAction* act);

    void on_producto_productoAct_triggered(QAction* act);

    void on_comboBox_categoria_activated(const QString &arg1);

    void on_comboBox_producto_activated(const QString &arg1);

    void on_spinBox_categoria_filas_valueChanged(int arg1);

    void on_spinBox_categoria_columnas_valueChanged(int arg1);

    void on_spinBox_producto_filas_valueChanged(int arg1);

    void on_spinBox_producto_columnas_valueChanged(int arg1);

    void on_toolButton_categoria_clicked();

    void on_toolButton_producto_clicked();

    void on_pushButton_guardar_clave_clicked();

    void on_comboBox_categoria_currentTextChanged(const QString &arg1);

    void on_pushButton_fondoTapiz_clicked();

    void on_pushButton_formatoCategoria_clicked();

    void on_pushButton_colorCategoria_clicked();

    void on_pushButton_fondoCategoria_clicked();

    void on_pushButton_formatoProducto_clicked();

    void on_pushButton_colorProducto_clicked();

    void on_pushButton_fondoProducto_clicked();

protected:
    void showEvent(QShowEvent *event);

    void closeEvent(QCloseEvent *event);

    bool eventFilter(QObject *watched, QEvent *event);

signals:
    void closing();

private:
    Ui::ConfigGeneral *ui;

    bool afterShow;
    bool firstShow;

    QString fondoTapiz;
};

#endif // CONFIGGENERAL_H
