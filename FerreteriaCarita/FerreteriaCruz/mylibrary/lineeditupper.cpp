#include "lineeditupper.h"

LineEditUpper::LineEditUpper(QWidget* parent)
    :QLineEdit(parent)
{
    connect(this, SIGNAL(textChanged(QString)), this, SLOT(on_lineEdit_textChanged()));
}
void LineEditUpper::on_lineEdit_textChanged()
{

    disconnect(this, SIGNAL(textChanged()), this, SLOT(on_lineEdit_textChanged()));
    QString str = text().toUpper();
    int position = cursorPosition();
    setText(str);
    setCursorPosition(position);
    connect(this, SIGNAL(textChanged()), this, SLOT(on_lineEdit_textChanged()));

}
