#ifndef BUSBUSCAR_H
#define BUSBUSCAR_H

#include <QWidget>

namespace Ui {
class BusBuscar;
}

class BusBuscar : public QWidget
{
    Q_OBJECT

public:
    explicit BusBuscar(QWidget *parent = 0);
    ~BusBuscar();

private:
    Ui::BusBuscar *ui;
};

#endif // BUSBUSCAR_H
