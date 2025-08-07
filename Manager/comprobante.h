#ifndef COMPROBANTE_H
#define COMPROBANTE_H

#include "managerglobal.h"

namespace Ui {
class Comprobante;
}

class MANAGERSHARED_EXPORT Comprobante : public QWidget
{
    Q_OBJECT

public:
    explicit Comprobante(QWidget *parent = 0);
    ~Comprobante();

private:
    Ui::Comprobante *ui;
};

#endif // COMPROBANTE_H
