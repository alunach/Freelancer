#ifndef LABELDELEGATOR_H
#define LABELDELEGATOR_H

#include "mylibrary/mylibrary_global.h"

class MYLIBRARYSHARED_EXPORT LabelDelegate : public QStyledItemDelegate
{
    Q_OBJECT
public:
    explicit LabelDelegate(QObject *parent = 0);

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

#endif // LABELDELEGATOR_H
