#ifndef RUTAS_H
#define RUTAS_H

#include <QWidget>

namespace Ui {
class Rutas;
}

class Rutas : public QWidget
{
    Q_OBJECT

public:
    explicit Rutas(QWidget *parent = 0);
    ~Rutas();

private:
    Ui::Rutas *ui;
};

#endif // RUTAS_H
