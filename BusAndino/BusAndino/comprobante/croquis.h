#ifndef CROQUIS_H
#define CROQUIS_H

#include "mylibrary/mylibrary_global.h"

namespace Ui {
class Croquis;
}

class MYLIBRARYSHARED_EXPORT Croquis : public QWidget
{
    Q_OBJECT

public:
    explicit Croquis(QWidget *parent = 0);
    ~Croquis();

private:
    void clean_void_croquis();
    void clean_croquis();
    void insert_tb(int x, int y);
private:
    Ui::Croquis *ui;

    int fils;
    int cols;
};

#endif // CROQUIS_H
