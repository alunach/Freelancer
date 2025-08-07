#ifndef COMPROBANTEHASCOMPROBANTE_H
#define COMPROBANTEHASCOMPROBANTE_H

#include "managerglobal.h"

namespace Ui {
class ComprobanteHasComprobante;
}

class MANAGERSHARED_EXPORT ComprobanteHasComprobante : public QWidget
{
    Q_OBJECT

public:
    explicit ComprobanteHasComprobante(QWidget *parent = 0);
    ~ComprobanteHasComprobante();

private:
    Ui::ComprobanteHasComprobante *ui;
};

#endif // COMPROBANTEHASCOMPROBANTE_H
