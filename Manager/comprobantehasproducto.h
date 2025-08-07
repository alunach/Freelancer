#ifndef COMPROBANTEHASPRODUCTO_H
#define COMPROBANTEHASPRODUCTO_H

#include "managerglobal.h"

namespace Ui {
class ComprobanteHasProducto;
}

class MANAGERSHARED_EXPORT ComprobanteHasProducto : public QWidget
{
    Q_OBJECT

public:
    explicit ComprobanteHasProducto(QWidget *parent = 0);
    ~ComprobanteHasProducto();

private:
    Ui::ComprobanteHasProducto *ui;
};

#endif // COMPROBANTEHASPRODUCTO_H
