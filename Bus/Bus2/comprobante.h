#ifndef COMPROBANTE_H
#define COMPROBANTE_H

#include <QWidget>

namespace Ui {
class Comprobante;
}

class Comprobante : public QWidget
{
    Q_OBJECT

public:
    explicit Comprobante(QWidget *parent = 0);
    ~Comprobante();

private:
    Ui::Comprobante *ui;
};

#endif // COMPROBANTE_H
