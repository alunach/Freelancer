#ifndef PERSONA_H
#define PERSONA_H

#include "managerglobal.h"

namespace Ui {
class Persona;
}

class MANAGERSHARED_EXPORT Persona : public QWidget
{
    Q_OBJECT

public:
    explicit Persona(QWidget *parent = 0);
    ~Persona();

private:
    Ui::Persona *ui;
};

#endif // PERSONA_H
