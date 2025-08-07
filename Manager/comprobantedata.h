#ifndef COMPROBANTEDATA_H
#define COMPROBANTEDATA_H

#include "managerglobal.h"

namespace Ui {
class ComprobanteData;
}

class MANAGERSHARED_EXPORT ComprobanteData : public QWidget
{
    Q_OBJECT

public:
    explicit ComprobanteData(QWidget *parent = 0);
    ~ComprobanteData();

private:
    Ui::ComprobanteData *ui;
};

#endif // COMPROBANTEDATA_H
