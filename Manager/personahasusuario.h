#ifndef PERSONAHASUSUARIO_H
#define PERSONAHASUSUARIO_H

#include "managerglobal.h"

namespace Ui {
class PersonaHasUsuario;
}

class MANAGERSHARED_EXPORT PersonaHasUsuario : public QWidget
{
    Q_OBJECT

public:
    explicit PersonaHasUsuario(QWidget *parent = 0);
    ~PersonaHasUsuario();

private:
    Ui::PersonaHasUsuario *ui;
};

#endif // PERSONAHASUSUARIO_H
