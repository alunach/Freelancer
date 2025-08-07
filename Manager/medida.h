#ifndef MEDIDA_H
#define MEDIDA_H

#include "managerglobal.h"

namespace Ui {
class Medida;
}

class MANAGERSHARED_EXPORT Medida : public QWidget
{
    Q_OBJECT

public:
    explicit Medida(QWidget *parent = 0);
    ~Medida();

private:
    Ui::Medida *ui;
};

#endif // MEDIDA_H
