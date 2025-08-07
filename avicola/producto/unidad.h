#ifndef UNIDAD_H
#define UNIDAD_H

#include <QWidget>

namespace Ui {
class Unidad;
}

class Unidad : public QWidget
{
    Q_OBJECT

public:
    explicit Unidad(QWidget *parent = 0);
    ~Unidad();

private:
    Ui::Unidad *ui;
};

#endif // UNIDAD_H
