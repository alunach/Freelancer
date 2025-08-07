#ifndef LINEEDITUPPER_H
#define LINEEDITUPPER_H

#include "mylibrary_global.h"

class MYLIBRARYSHARED_EXPORT LineEditUpper : public QLineEdit
{
    Q_OBJECT
public:
    explicit LineEditUpper(QWidget* parent = 0);

private slots:
    void on_lineEdit_textChanged();

private:

};

#endif // LINEEDITUPPER_H
