#ifndef REPORTEHOJADIARIA_H
#define REPORTEHOJADIARIA_H

#include "mylibrary/mylibrary_global.h"

namespace Ui {
class ReporteHojaDiaria;
}

class MYLIBRARYSHARED_EXPORT ReporteHojaDiaria : public QWidget
{
    Q_OBJECT

public:
    explicit ReporteHojaDiaria(QWidget *parent = 0);
    ~ReporteHojaDiaria();

private:
    Ui::ReporteHojaDiaria *ui;
};

#endif // REPORTEHOJADIARIA_H
