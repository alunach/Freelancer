#ifndef RENIECCONSULTADNI_H
#define RENIECCONSULTADNI_H

#include "mylibrary_global.h"

class MYLIBRARYSHARED_EXPORT ReniecConsultaDNI : public QWidget
{
	Q_OBJECT
public:
	explicit ReniecConsultaDNI(QWidget * parent = 0);
	~ReniecConsultaDNI();

    void setSearch(bool isSearch) { this->isSearch = isSearch; }

	void set_data(QLabel* label_captcha, QLineEdit* lineEdit_dni
    , QLineEdit* lineEdit_codigoCaptcha, QLineEdit* lineEdit_nombre
    , QLineEdit* lineEdit_direccion);

private:
    bool responseAPI_DNI(QString strURL);
signals :

private slots :
    void setConsult();

    void show_time_consult();

	void loadFinished(bool b);

    void on_le_consulta_dni_textEdited();


public:
    QTimer* timer_consult;

    bool isSearch{false};

    QLineEdit* le_dni;
    QLineEdit* le_direccion;

    QString dni;
    QString nombre;

    QPixmap pixmap;
    QLabel* label_captcha;
    QLineEdit* le_captcha;
    QLineEdit* le_nombre;

    QWebEngineView* view_consultaDNI;

    bool isLoad;
    int count;
    int time_transcurred;

    int tt_consult;
};

#endif RENIECCONSULTADNI_H
