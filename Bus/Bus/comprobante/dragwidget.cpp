#include <QtWidgets>

#include "dragwidget.h"

//! [0]
DragWidget::DragWidget(QWidget *parent)
    : QFrame(parent)
{
    setMinimumSize(200, 200);
    setFrameStyle(QFrame::Sunken | QFrame::StyledPanel);
    setAcceptDrops(true);    

    int numero = 1;
    int x = 0;
    int y = 0;
    QLabel *icon = new QLabel(this);
    //icon->setTextFormat(Qt::RichText);
    //icon->setText("<img src=:/new/Iconos/asiento.png>1");
    //icon->setNumero(numero);
    QPixmap pix = QPixmap(":/new/Iconos/asiento.png");
    QPainter painter( &pix );
    painter.setFont( QFont("Arial") );
    painter.drawText( QPoint(100, 100), "1" );

    icon->setScaledContents(true);
    icon->setMaximumSize(48, 48);
    icon->setPixmap(pix);
    icon->move(x, y);
    icon->show();
    icon->setAttribute(Qt::WA_DeleteOnClose);

    x = 100;
    y = 100;
    QLabel *icon2 = new QLabel(this);
    //icon->setNumero(numero);
    icon2->setScaledContents(true);
    icon2->setMaximumSize(48, 48);
    icon2->setPixmap(QPixmap(":/new/Iconos/asiento.png"));
    icon2->move(x, y);
    icon2->show();
    icon2->setAttribute(Qt::WA_DeleteOnClose);
}
void DragWidget::obtenerCroquis()
{
    QString str_query = "SELECT a.numero, a.x, a.y FROM bus b";
    str_query += " LEFT JOIN bus_has_asiento ba ON b.id = ba.bus_id";
    str_query += " LEFT JOIN asiento a ON a.id = ba.asiento_id";
    str_query += " WHERE TIME(b.hora_viaje) = '"+hviaje.toString("hh:mm:ss")+"'";
    str_query += " AND b.destino = '"+destino+"'";
    QSqlQuery query;
    qDebug()<<str_query<<endl;
    if(query.exec(str_query)){

        while(query.next()){
            int numero = query.value(0).toInt();
            int x = query.value(1).toInt();
            int y = query.value(2).toInt();
            Asiento *icon = new Asiento(this);
            icon->setNumero(numero);
            icon->setImagen(QPixmap(":/new/Iconos/asiento.png"));
            icon->move(x, y);
            icon->show();
            icon->setAttribute(Qt::WA_DeleteOnClose);
        }
    }

}
//! [0]

void DragWidget::dragEnterEvent(QDragEnterEvent *event)
{
    if (event->mimeData()->hasFormat("application/x-dnditemdata")) {
        if (event->source() == this) {
            event->setDropAction(Qt::MoveAction);
            event->accept();
        } else {
            event->acceptProposedAction();
        }
    } else {
        event->ignore();
    }
}

void DragWidget::dragMoveEvent(QDragMoveEvent *event)
{
    if (event->mimeData()->hasFormat("application/x-dnditemdata")) {
        if (event->source() == this) {
            event->setDropAction(Qt::MoveAction);
            event->accept();
        } else {
            event->acceptProposedAction();
        }
    } else {
        event->ignore();
    }
}

void DragWidget::dropEvent(QDropEvent *event)
{
    if (event->mimeData()->hasFormat("application/x-dnditemdata")) {
        QByteArray itemData = event->mimeData()->data("application/x-dnditemdata");
        QDataStream dataStream(&itemData, QIODevice::ReadOnly);

        QPixmap pixmap;
        QPoint offset;
        dataStream >> pixmap >> offset;

        QLabel *newIcon = new QLabel(this);
        newIcon->setScaledContents(true);
        newIcon->setMaximumSize(48, 48);
        newIcon->setPixmap(pixmap);
        newIcon->move(event->pos() - offset);
        newIcon->show();
        newIcon->setAttribute(Qt::WA_DeleteOnClose);

        if (event->source() == this) {
            event->setDropAction(Qt::MoveAction);
            event->accept();
        } else {
            event->acceptProposedAction();
        }
    } else {
        event->ignore();
    }
}

//! [1]
void DragWidget::mousePressEvent(QMouseEvent *event)
{
    QLabel *child = static_cast<QLabel*>(childAt(event->pos()));
    if (!child)
        return;

    QPixmap pixmap = *child->pixmap();

    QByteArray itemData;
    QDataStream dataStream(&itemData, QIODevice::WriteOnly);
    dataStream << pixmap << QPoint(event->pos() - child->pos());
//! [1]

//! [2]
    QMimeData *mimeData = new QMimeData;
    mimeData->setData("application/x-dnditemdata", itemData);
//! [2]

//! [3]
    QDrag *drag = new QDrag(this);
    drag->setMimeData(mimeData);
    drag->setPixmap(pixmap);
    drag->setHotSpot(event->pos() - child->pos());
//! [3]

    QPixmap tempPixmap = pixmap;
    QPainter painter;
    painter.begin(&tempPixmap);
    painter.fillRect(pixmap.rect(), QColor(127, 127, 127, 127));
    painter.end();

    child->setPixmap(tempPixmap);

    if (drag->exec(Qt::CopyAction | Qt::MoveAction, Qt::CopyAction) == Qt::MoveAction) {
        child->close();
    } else {
        child->show();
        child->setPixmap(pixmap);
    }
}
