#ifndef CONVERSION_H
#define CONVERSION_H

#include <QWidget>

namespace Ui {
class Conversion;
}

class Conversion : public QWidget
{
    Q_OBJECT

public:
    explicit Conversion(QWidget *parent = 0);
    ~Conversion();

private:
    Ui::Conversion *ui;
};

#endif // CONVERSION_H
