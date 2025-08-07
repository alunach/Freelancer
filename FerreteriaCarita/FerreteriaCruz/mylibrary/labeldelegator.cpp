#include "labeldelegator.h"

LabelDelegate::LabelDelegate(QObject *parent) :
    QStyledItemDelegate(parent)
{

}

QWidget *LabelDelegate::createEditor(QWidget *parent,
     const QStyleOptionViewItem & option,
     const QModelIndex & index ) const
{
    QLabel *editor = new QLabel(parent);
    return editor;
}

void LabelDelegate::paint(QPainter *painter, const QStyleOptionViewItem &option
                                  , const QModelIndex &index) const
{    
    QStyleOptionViewItem optionV4 = option;
    initStyleOption(&optionV4, index);

    QStyle *style = optionV4.widget? optionV4.widget->style() : QApplication::style();
    const QWidget* widget = option.widget;

    QTextDocument doc;
    doc.setHtml(optionV4.text);
    QString tempText = optionV4.text;
    optionV4.text = "";

    if(option.state & QStyle::State_Selected){
        painter->setPen(Qt::white);
        painter->setBrush(option.palette.highlightedText());
        style->drawControl(QStyle::CE_ItemViewItem, &optionV4, painter, widget);
    }else{
        painter->setPen(QPen(option.palette.windowText(), 0));
        painter->setBrush(qvariant_cast<QBrush>(index.data(Qt::TextAlignmentRole)));
    }
    QAbstractTextDocumentLayout::PaintContext ctx;

    QRect textRect = style->subElementRect(QStyle::SE_ItemViewItemText, &optionV4);
    painter->save();
    painter->translate(textRect.topLeft());
    painter->setClipRect(textRect.translated(-textRect.topLeft()));

    doc.documentLayout()->draw(painter, ctx);

    painter->restore();
    optionV4.displayAlignment = Qt::AlignRight | Qt::AlignVCenter;
    optionV4.state = QStyle::State_Enabled | QStyle::State_Raised
            | QStyle::State_Editing;

    optionV4.text = tempText;
}
void LabelDelegate::setEditorData(QWidget *editor,
                                     const QModelIndex &index) const
{
    QString arg = index.model()->data(index, Qt::EditRole).toString();

    QLabel *lineEdit = static_cast<QLabel*>(editor);
    lineEdit->setText(arg);
    lineEdit->clearFocus();
}

void LabelDelegate::setModelData(QWidget *editor, QAbstractItemModel *model,
                                    const QModelIndex &index) const
{
    QLabel *lineEdit = static_cast<QLabel*>(editor);
    QString str = lineEdit->text();

    model->setData(index, str, Qt::EditRole);
    lineEdit->clearFocus();
}

void LabelDelegate::updateEditorGeometry(QWidget *editor,
     const QStyleOptionViewItem &option, const QModelIndex &/* index */) const
{
    editor->setGeometry(option.rect);
}


