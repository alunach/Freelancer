#ifndef PRODUCTOBUSCAR_H
#define PRODUCTOBUSCAR_H

#include "mylibrary/mylibrary_global.h"

namespace Ui {
class ProductoBuscar;
}

class MYLIBRARYSHARED_EXPORT ProductoBuscar : public QWidget
{
    Q_OBJECT

public:
    explicit ProductoBuscar(QWidget *parent = 0);
    ~ProductoBuscar();

private:
    Ui::ProductoBuscar *ui;
};

#endif // PRODUCTOBUSCAR_H
