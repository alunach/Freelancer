#ifndef VALOR_H
#define VALOR_H

#include "managerglobal.h"

namespace Ui {
class Valor;
}

class MANAGERSHARED_EXPORT Valor : public QWidget
{
    Q_OBJECT

public:
    explicit Valor(QWidget *parent = 0);
    ~Valor();

private:
    Ui::Valor *ui;
};

#endif // VALOR_H
