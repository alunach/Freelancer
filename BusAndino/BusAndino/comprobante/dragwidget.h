#ifndef DRAGWIDGET_H
#define DRAGWIDGET_H

#include "mylibrary/mylibrary_global.h"
#include "comprobante/asiento.h"

QT_BEGIN_NAMESPACE
class QDragEnterEvent;
class QDropEvent;
QT_END_NAMESPACE

//! [0]
class MYLIBRARYSHARED_EXPORT DragWidget : public QFrame
{
public:
    explicit DragWidget(QWidget *parent = nullptr);

    void set_hviaje(QTime hora_viaje){
        hviaje = hora_viaje;
    }
    void set_destino(QString destino){
        this->destino = destino;
    }
    QTime get_hviaje(){
        return hviaje;
    }
    QString get_destino(){
        return destino;
    }
    void obtenerCroquis();

private:
    QTime hviaje;
    QString destino;

protected:
    void dragEnterEvent(QDragEnterEvent *event) override;
    void dragMoveEvent(QDragMoveEvent *event) override;
    void dropEvent(QDropEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
};
//! [0]

#endif // DRAGWIDGET_H
