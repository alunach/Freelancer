#ifndef GRUPO_H
#define GRUPO_H

#include "managerglobal.h"

namespace Ui {
class Grupo;
}

class MANAGERSHARED_EXPORT Grupo : public QWidget
{
    Q_OBJECT

public:
    explicit Grupo(QWidget *parent = 0);
    ~Grupo();

private:
    Ui::Grupo *ui;
};

#endif // GRUPO_H
