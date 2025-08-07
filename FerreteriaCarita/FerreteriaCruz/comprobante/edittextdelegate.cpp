#include "edittextdelegate.h"
#include "ui_edittextdelegate.h"

#include "edittextdelegate.h"

EditTextDelegate::EditTextDelegate(QObject *parent) :
    QItemDelegate(parent)
{

}

QWidget *EditTextDelegate::createEditor(QWidget *parent,
     const QStyleOptionViewItem & option,
     const QModelIndex & index ) const
{
    TextEditUpper *editor = new TextEditUpper(parent);
    return editor;
}

void EditTextDelegate::paint(QPainter *painter, const QStyleOptionViewItem &option
                                  , const QModelIndex &index) const
{

    //if (index.column() == durationColumn) {
            //QString value = index.model()->data(index, Qt::DisplayRole).toString();

            QStyleOptionViewItem myOption = option;
            myOption.displayAlignment = Qt::AlignRight | Qt::AlignVCenter;
            myOption.state = QStyle::State_Enabled | QStyle::State_Raised
                    | QStyle::State_Editing;

            //drawDisplay(painter, myOption, myOption.rect, text);
            //drawFocus(painter, myOption, myOption.rect);

        //} else{
            QItemDelegate::paint(painter, option, index);
        //}

}
void EditTextDelegate::setEditorData(QWidget *editor,
                                     const QModelIndex &index) const
{
    QString arg = index.model()->data(index, Qt::EditRole).toString();

    QTextEdit *lineEdit = static_cast<QTextEdit*>(editor);
    lineEdit->setText(arg);
    lineEdit->clearFocus();
}

void EditTextDelegate::setModelData(QWidget *editor, QAbstractItemModel *model,
                                    const QModelIndex &index) const
{
    TextEditUpper *lineEdit = static_cast<TextEditUpper*>(editor);
    QString str = lineEdit->toPlainText();

    model->setData(index, str, Qt::EditRole);
    lineEdit->clearFocus();
}

void EditTextDelegate::updateEditorGeometry(QWidget *editor,
     const QStyleOptionViewItem &option, const QModelIndex &/* index */) const
{
    editor->setGeometry(option.rect);
}

