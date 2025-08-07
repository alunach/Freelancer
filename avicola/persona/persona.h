#ifndef PERSONA_H
#define PERSONA_H

#include "mylibrary/mylibrary_global.h"
#include "mylibrary/widgetevents.h"
#include "mylibrary/sunatconsultaruc.h"
#include "mylibrary/reniecconsultadni.h"
#include "mylibrary/adminpass.h"

namespace Ui {
class Persona;
}

class MYLIBRARYSHARED_EXPORT Persona : public WidgetEvents
{
    Q_OBJECT

public:
    explicit Persona(QWidget *parent = 0);
    ~Persona();

    void setTipoPersona(QString transaccion, QString tipo);

private slots:
    void on_pushButton_mostrarContrasenia_clicked();

    void on_pushButton_guardar_clicked();

    void on_pushButton_eliminar_clicked();

    void on_pushButton_salir_clicked();

    void on_lineEdit_codigo_textChanged(const QString &arg1);

    void on_lineEdit_nombre_textChanged(const QString &arg1);

    void on_pushButton_buscarCodigo_clicked();

    void on_pushButton_buscarNombre_clicked();

    void on_completer_buscarNombre_activated(const QString& arg1);

protected:
    bool eventFilter(QObject *watched, QEvent *event);

public:
    const static QString str_transportista;
    const static QString str_proveedor;
    const static QString str_clienteDNI;
    const static QString str_clienteRUC;
    const static QString str_empleado;
    const static QString str_almacenero;

private:
    Ui::Persona *ui;

    SunatConsultaRUC sunat_consultaRUC;
    ReniecConsultaDNI reniec_consultDNI;

    bool hasSunatReniec;

    QString str_transaccion_item;
    QString str_tipo_item;

    int pos;
    int size_query;
};

#endif // PERSONA_H
