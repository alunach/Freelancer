#ifndef ASIENTO_H
#define ASIENTO_H

#include "mylibrary/mylibrary_global.h"

namespace Ui {
class Asiento;
}

class MYLIBRARYSHARED_EXPORT Asiento : public QWidget
{
    Q_OBJECT

public:
    explicit Asiento(QWidget *parent = 0);
    ~Asiento();

    void setNumero(int numero);

    void setImagen(QPixmap pixmap);

protected:
    bool eventFilter(QObject *obj, QEvent *event);

private:
    Ui::Asiento *ui;
};

#endif // ASIENTO_H
