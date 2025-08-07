#ifndef EDITTEXTDELEGATE_H
#define EDITTEXTDELEGATE_H

#include "mylibrary/mylibrary_global.h"
#include "mylibrary/texteditupper.h"
namespace Ui {
class EditTextDelegate;
}

class MYLIBRARYSHARED_EXPORT EditTextDelegate : public QItemDelegate
{
    Q_OBJECT
public:
    explicit EditTextDelegate(QObject *parent = 0);

    QWidget *createEditor(QWidget *parent, const QStyleOptionViewItem &option,
                               const QModelIndex &index) const;

    void paint(QPainter * painter, const QStyleOptionViewItem & option
                              , const QModelIndex & index) const;
    void setEditorData(QWidget *editor, const QModelIndex &index) const;
    void setModelData(QWidget *editor, QAbstractItemModel *model,
                    const QModelIndex &index) const;

    void updateEditorGeometry(QWidget *editor,
        const QStyleOptionViewItem &option, const QModelIndex &index) const;

signals:

public slots:

private:

};

#endif // EDITTEXTDELEGATE_H
