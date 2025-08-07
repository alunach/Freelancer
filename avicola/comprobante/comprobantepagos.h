#ifndef COMPROBANTEPAGOS_H
#define COMPROBANTEPAGOS_H

#include "mylibrary/mylibrary_global.h"
#include "comprobante/comprobante.h"
#include "persona/persona.h"

namespace Ui {
class ComprobantePagos;
}

class ComprobantePagos : public QWidget
{
    Q_OBJECT

public:
    explicit ComprobantePagos(QWidget *parent = 0);
    ~ComprobantePagos();

    void setOperacionItem(const QString& operacionItem){ this->str_operacion_item = operacionItem; }
    void setTipoItem(const QString& tipoItem){ this->str_tipo_item = tipoItem; }

private slots:
    void on_tableWidget_nombres_itemDoubleClicked(QTableWidgetItem *item);

    void on_lineEdit_nombre_textChanged(const QString &arg1);
    
    void on_pushButton_buscarNombre_clicked();

    void on_pushButton_pagar_clicked();

    void on_pushButton_cuotas_clicked();

    void on_pushButton_masDoc_clicked();

    void on_pushButton_salir_clicked();
        
protected:
    bool eventFilter(QObject *watched, QEvent *event);

private:
    Ui::ComprobantePagos *ui;

    QString str_operacion_item;
    QString str_tipo_item;

    bool firstShow;
    bool afterShow;
};

#endif // COMPROBANTEPAGOS_H
