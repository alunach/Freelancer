#ifndef REPORTECOMPRA_H
#define REPORTECOMPRA_H

#include "mylibrary/mylibrary_global.h"

namespace Ui {
class ReporteCompra;
}

class MYLIBRARYSHARED_EXPORT ReporteCompra : public QWidget
{
    Q_OBJECT

public:
    explicit ReporteCompra(QWidget *parent = 0);
    ~ReporteCompra();

private:
    Ui::ReporteCompra *ui;
};

#endif // REPORTECOMPRA_H
