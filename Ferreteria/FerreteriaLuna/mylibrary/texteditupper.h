#ifndef TEXTEDITUPPER_H
#define TEXTEDITUPPER_H

#include "mylibrary_global.h"

class MYLIBRARYSHARED_EXPORT TextEditUpper : public QTextEdit
{
    Q_OBJECT
public:
    explicit TextEditUpper(QWidget* parent = 0);

private slots:
    void on_textEdit_textChanged();

    void on_textEdit_cursorPositionChanged();

private:

};

#endif // TEXTEDITUPPER_H
