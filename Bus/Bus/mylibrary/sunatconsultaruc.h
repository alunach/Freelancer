#ifndef SUNATCONSULTARUC_H
#define SUNATCONSULTARUC_H

#include "mylibrary_global.h"

class MYLIBRARYSHARED_EXPORT SunatConsultaRUC : public QWidget
{
	Q_OBJECT
public:
    explicit SunatConsultaRUC(QWidget *parent = 0);
    ~SunatConsultaRUC();

    void setSearch(bool isSearch) { this->isSearch = isSearch; }

    void set_data(QLabel* label_captcha
		, QLineEdit* le_ruc, QLineEdit* le_captcha
		, QLineEdit* le_razonSocial, QLineEdit* le_tipoContribuyente
		, QLineEdit* le_nombreComercial, QLineEdit* le_direccion
        , QLineEdit* le_estado, QLineEdit* le_condicion, QTableWidget* table_establecimientos
        , QLineEdit* le_correo = nullptr, QLineEdit* le_telefono = nullptr);

	void setLock(bool lock) { this->lock = lock;  }    

private:
    

signals:

private slots :
    void setRUC();

	void setDatos();

    void setEstablecimientos();

	void show_time_datos();

    void show_time_ruc();

    void show_time_consultar_loc_anexos();

    void consultar_anexos();

    bool responseAPI_RUC(QString strURL);

    void show_time_establecimientos();

    void loadFinished(bool b);

    void on_le_consulta_ruc_textEdited();

public:
    bool isSearch{false};

    QTimer* timer_ruc;
    QTimer* timer_datos;
    QTimer* timer_consultar_loc_anexos;
    QTimer* timer_establecimientos;
    QVector<QString> urls;

    QLineEdit* le_ruc;

    QPixmap pixmap;
    QLabel* label_captcha;
    QLineEdit* le_captcha;

    QLineEdit* le_razonSocial;
    QLineEdit* le_tipoContribuyente;
    QLineEdit* le_nombreComercial;
    QLineEdit* le_direccion;
    QLineEdit* le_estado;
    QLineEdit* le_condicion;
    QLineEdit* le_telefono;
    QLineEdit* le_correo;

    QTableWidget* table_establecimientos;

    QWebEngineView* view_consultaRuc;

	bool isLoad;

    bool isRUCRead;
    bool isDatosRead;

    int count;
	int count_datos;    

    int tt_ruc;
	int time_transcurred;
    int time_establecimientos_transcurred;

	int firstTime_load;

	bool lock;

    QString ruc;

    QString establecimientos;
};

#endif // SUNATCONSULTARUC_H
