#ifndef ITEM_H
#define ITEM_H

#include "managerglobal.h"

namespace Ui {
class Item;
}

class MANAGERSHARED_EXPORT Item : public QWidget
{
    Q_OBJECT

public:
    explicit Item(QWidget *parent = 0);
    ~Item();

private:
    Ui::Item *ui;
};

#endif // ITEM_H
