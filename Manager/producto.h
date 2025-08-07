#ifndef PRODUCTO_H
#define PRODUCTO_H

#include "managerglobal.h"

namespace Ui {
class Producto;
}

class MANAGERSHARED_EXPORT Producto : public QWidget
{
    Q_OBJECT

public:
    explicit Producto(QWidget *parent = 0);
    ~Producto();

private:
    Ui::Producto *ui;
};

#endif // PRODUCTO_H
