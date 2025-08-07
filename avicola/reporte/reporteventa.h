#ifndef REPORTEVENTA_H
#define REPORTEVENTA_H

#include "mylibrary/mylibrary_global.h"

namespace Ui {
class ReporteVenta;
}

class MYLIBRARYSHARED_EXPORT ReporteVenta : public QWidget
{
    Q_OBJECT

public:
    explicit ReporteVenta(QWidget *parent = 0);
    ~ReporteVenta();

private:
    Ui::ReporteVenta *ui;
};

#endif // REPORTEVENTA_H
