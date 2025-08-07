#ifndef COMPROBANTEHASPERSONA_H
#define COMPROBANTEHASPERSONA_H

#include "managerglobal.h"

namespace Ui {
class ComprobanteHasPersona;
}

class MANAGERSHARED_EXPORT ComprobanteHasPersona : public QWidget
{
    Q_OBJECT

public:
    explicit ComprobanteHasPersona(QWidget *parent = 0);
    ~ComprobanteHasPersona();

private:
    Ui::ComprobanteHasPersona *ui;
};

#endif // COMPROBANTEHASPERSONA_H
