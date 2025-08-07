#ifndef COBRANZA_H
#define COBRANZA_H

#include "mylibrary/mylibrary_global.h"
#include "persona/persona.h"

namespace Ui {
class Cobranza;
}

class MYLIBRARYSHARED_EXPORT Cobranza : public QWidget
{
    Q_OBJECT

public:
    explicit Cobranza(QWidget *parent = 0);
    ~Cobranza();

    void setEsVenta(bool esVenta){ this->esVenta = esVenta; }

public slots:
    void on_timer_timeout();

    void select(QDate fecha);

    void select_montos(QDate fecha);

    void select_montos(QDate fecha, QString persona_id);

    void select_saldo(QDate fecha, QString persona_id);

    int search_persona_id(QString persona_id);
private slots:
    void on_pushButton_pararReloj_clicked();

    void on_pushButton_disparar_clicked();

    void on_pushButton_izqCom_clicked();

    void on_pushButton_derCom_clicked();

    void on_pushButton_buscarCodPer_clicked();

    void on_pushButton_buscarNomPer_clicked();

    void on_completer_buscarNombre_activated(const QString& arg1);

    void on_tableWidget_itemChanged(QTableWidgetItem *item);
public slots:
    void on_pushButton_guardar_clicked();

private slots:

    void on_pushButton_subir_clicked();

    void on_pushButton_bajar_clicked();

    void on_dateTimeEdit_fechaEmision_dateTimeChanged(const QDateTime &dateTime);

    void on_pushButton_quitar_clicked();

    void on_pushButton_imprimir_clicked();

    void on_checkBox_mostrarTodo_stateChanged(int arg1);

private:
    void mostrarTodo(bool flag);

    void multiple_insert_cobranzas();

    void insert_cobranza(QString id, QString cobranza_id, QString persona_id, QString nombre, QString saldo, QString monto, QString acuenta);

private:
    Ui::Cobranza *ui;

    enum{NOMBRE, SALDO, MONTO, TOTAL, ACUENTA, SALDO_MENOS_ACUENTA, TOTAL_2, ID_COBRANZA, ID_PERSONA, ID};
    QTimer* timer;

    QString cobranza_id;
    bool esVenta{false};
};

#endif // COBRANZA_H
