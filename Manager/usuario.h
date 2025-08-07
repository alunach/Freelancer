#ifndef USUARIO_H
#define USUARIO_H

#include "managerglobal.h"

namespace Ui {
class Usuario;
}

class MANAGERSHARED_EXPORT Usuario : public QWidget
{
    Q_OBJECT

public:
    explicit Usuario(QWidget *parent = 0);
    ~Usuario();

private:
    Ui::Usuario *ui;
};

#endif // USUARIO_H
