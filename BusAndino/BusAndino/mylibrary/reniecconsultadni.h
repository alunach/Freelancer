#ifndef RENIECCONSULTADNI_H
#define RENIECCONSULTADNI_H

#include "mylibrary_global.h"

class MYLIBRARYSHARED_EXPORT ReniecConsultaDNI : public QWidget
{
	Q_OBJECT
public:
	explicit ReniecConsultaDNI(QWidget * parent = 0);
	~ReniecConsultaDNI();

	void set_data(QLabel* label_captcha, QLineEdit* lineEdit_dni
    , QLineEdit* lineEdit_codigoCaptcha, QLineEdit* lineEdit_nombre
    , QLineEdit* lineEdit_direccion);

private:

signals :

private slots :
    void on_le_consulta_dni_textEdited();

public:
    QLineEdit* le_dni;
    QLineEdit* le_direccion;

    QLineEdit* le_captcha;
    QLineEdit* le_nombre;

    int tt_image;
};

#endif RENIECCONSULTADNI_H
