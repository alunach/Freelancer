#ifndef PRODUCTOMENU_H
#define PRODUCTOMENU_H

#include "mylibrary/mylibrary_global.h"

namespace Ui {
class ProductoMenu;
}

class MYLIBRARYSHARED_EXPORT ProductoMenu : public QWidget
{
    Q_OBJECT

public:
    explicit ProductoMenu(QWidget *parent = 0);
    ~ProductoMenu();

private:
    Ui::ProductoMenu *ui;
};

#endif // PRODUCTOMENU_H
