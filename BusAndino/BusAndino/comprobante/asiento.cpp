#include "asiento.h"
#include "ui_asiento.h"

Asiento::Asiento(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Asiento)
{
    ui->setupUi(this);

    installEventFilter(this);
}

Asiento::~Asiento()
{
    delete ui;
}

void Asiento::setNumero(int numero)
{
    ui->label_numero->setText(QString().setNum(numero));
}

void Asiento::setImagen(QPixmap pixmap)
{
    ui->label_numero->setPixmap(pixmap);
}

bool Asiento::eventFilter(QObject *obj, QEvent *event)
{
    if(event->type() == QEvent::ContextMenu)
       {
           QMouseEvent *mouseEvent = static_cast<QMouseEvent*> (event);
           QMenu *menu = new QMenu(this);
           menu->addAction(new QAction("Reservar",this));
           menu->addAction(new QAction("Vender",this));
           menu->addAction(new QAction("Anular",this));
           menu->exec(mouseEvent->globalPos());
           return false;
       }
       else
           return QWidget::eventFilter(obj, event);
}
