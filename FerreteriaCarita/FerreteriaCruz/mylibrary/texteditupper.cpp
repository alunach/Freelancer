#include "texteditupper.h"

TextEditUpper::TextEditUpper(QWidget* parent)
    :QTextEdit(parent)
{
    connect(this, SIGNAL(textChanged()), this, SLOT(on_textEdit_textChanged()));
    connect(this, SIGNAL(cursorPositionChanged()), this, SLOT(on_textEdit_cursorPositionChanged()));

}
void TextEditUpper::on_textEdit_textChanged()
{

    disconnect(this, SIGNAL(textChanged()), this, SLOT(on_textEdit_textChanged()));
    QString text = toPlainText().toUpper();
    QTextCursor cursor = textCursor();
    setPlainText(text);
    setTextCursor(cursor);
    connect(this, SIGNAL(textChanged()), this, SLOT(on_textEdit_textChanged()));


}
void TextEditUpper::on_textEdit_cursorPositionChanged()
{

}
