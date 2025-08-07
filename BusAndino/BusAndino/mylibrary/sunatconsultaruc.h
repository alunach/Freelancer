#ifndef SUNATCONSULTARUC_H
#define SUNATCONSULTARUC_H

#include "mylibrary_global.h"

class MYLIBRARYSHARED_EXPORT SunatConsultaRUC : public QWidget
{
	Q_OBJECT
public:
    explicit SunatConsultaRUC(QWidget *parent = 0);
    ~SunatConsultaRUC();

    void set_data(QLabel* label_captcha
		, QLineEdit* le_ruc, QLineEdit* le_captcha
		, QLineEdit* le_razonSocial, QLineEdit* le_tipoContribuyente
		, QLineEdit* le_nombreComercial, QLineEdit* le_direccion
        , QLineEdit* le_estado, QLineEdit* le_condicion, QTableWidget* table_establecimientos);

private:
    

signals:

private slots :
    void on_le_consulta_ruc_textEdited();

public:
    QLineEdit* le_ruc;

    QLabel* label_captcha;
    QLineEdit* le_captcha;

    QLineEdit* le_razonSocial;
    QLineEdit* le_tipoContribuyente;
    QLineEdit* le_nombreComercial;
    QLineEdit* le_direccion;
    QLineEdit* le_estado;
    QLineEdit* le_condicion;

    QTableWidget* table_establecimientos;

};

#endif // SUNATCONSULTARUC_H
