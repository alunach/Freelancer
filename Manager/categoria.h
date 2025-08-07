#ifndef CATEGORIA_H
#define CATEGORIA_H

#include "managerglobal.h"

namespace Ui {
class Categoria;
}

class MANAGERSHARED_EXPORT Categoria : public QWidget
{
    Q_OBJECT

public:
    explicit Categoria(QWidget *parent = 0);
    ~Categoria();

private:
    Ui::Categoria *ui;
};

#endif // CATEGORIA_H
