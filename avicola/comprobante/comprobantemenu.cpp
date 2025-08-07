#include "comprobantemenu.h"
#include "ui_comprobantemenu.h"

ComprobanteMenu::ComprobanteMenu(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::ComprobanteMenu)
{
    ui->setupUi(this);

    ui->pushButton_compraBoleta->hide();
    ui->pushButton_compraFactura->hide();
    ui->pushButton_ventaBoleta->hide();
    ui->pushButton_ventaFactura->hide();
    ui->pushButton_compraBoleta->setStyleSheet("QPushButton{color: rgb(0, 0, 0); background-color: rgb(150, 255, 255); }");
    ui->pushButton_compraFactura->setStyleSheet("QPushButton{color: rgb(0, 0, 0); background-color: rgb(255, 255, 0); }");
    ui->pushButton_compraPedido->setStyleSheet("QPushButton{color: rgb(0, 0, 0); background-color: rgb(255, 255, 0); }");
    ui->pushButton_ventaNPedido->setStyleSheet("QPushButton{color: rgb(0, 0, 0); background-color: rgb(255, 255, 0); }");
    ui->pushButton_ventaBoleta->setStyleSheet("QPushButton{color: rgb(0, 0, 0); background-color: rgb(255, 255, 0); }");
    ui->pushButton_ventaFactura->setStyleSheet("QPushButton{color: rgb(0, 0, 0); background-color: rgb(255, 255, 0); }");
}

ComprobanteMenu::~ComprobanteMenu()
{
    delete ui;
}

void ComprobanteMenu::on_pushButton_compraFactura_clicked()
{
    Comprobante* w = new Comprobante();
    w->setAttribute(Qt::WA_DeleteOnClose);    

    str_operacion_item = Comprobante::str_compra;
    str_comprobante_item = Comprobante::str_factura;

    w->setTipoComprobante("", str_operacion_item, str_comprobante_item);

    w->showMaximized();
    this->close();
    /*
    MenuTransaccion* w = new MenuTransaccion;
    w->setAttribute(Qt::WA_DeleteOnClose);

    str_operacion_item = Comprobante::str_compra;
    str_comprobante_item = Comprobante::str_factura;

    connect(w, SIGNAL(closing()), this, SLOT(on_menuTransaccion_closing()));

    w->show();
    this->hide();*/
}

void ComprobanteMenu::on_pushButton_ventaNPedido_clicked()
{
    Comprobante* w = new Comprobante();
    w->setAttribute(Qt::WA_DeleteOnClose);

    str_operacion_item = Comprobante::str_venta;
    str_comprobante_item = Comprobante::str_npedido;

    w->setTipoComprobante("", str_operacion_item, str_comprobante_item);

    w->showMaximized();
    this->close();
    /*
    MenuTransaccion* w = new MenuTransaccion;
    w->setAttribute(Qt::WA_DeleteOnClose);

    str_operacion_item = Comprobante::str_venta;
    str_comprobante_item = Comprobante::str_npedido;

    connect(w, SIGNAL(closing()), this, SLOT(on_menuTransaccion_closing()));

    w->show();
    this->hide();*/
}

void ComprobanteMenu::on_pushButton_ventaBoleta_clicked()
{
    Comprobante* w = new Comprobante();
    w->setAttribute(Qt::WA_DeleteOnClose);

    str_operacion_item = Comprobante::str_venta;
    str_comprobante_item = Comprobante::str_boleta;

    w->setTipoComprobante("", str_operacion_item, str_comprobante_item);

    w->showMaximized();
    this->close();
    /*
    MenuTransaccion* w = new MenuTransaccion;
    w->setAttribute(Qt::WA_DeleteOnClose);

    str_operacion_item = Comprobante::str_venta;
    str_comprobante_item = Comprobante::str_boleta;

    connect(w, SIGNAL(closing()), this, SLOT(on_menuTransaccion_closing()));

    w->show();
    this->hide();*/
}

void ComprobanteMenu::on_pushButton_ventaFactura_clicked()
{
    Comprobante* w = new Comprobante();
    w->setAttribute(Qt::WA_DeleteOnClose);

    str_operacion_item = Comprobante::str_venta;
    str_comprobante_item = Comprobante::str_factura;

    w->setTipoComprobante("", str_operacion_item, str_comprobante_item);

    w->showMaximized();
    this->close();
    /*
    MenuTransaccion* w = new MenuTransaccion;
    w->setAttribute(Qt::WA_DeleteOnClose);

    str_operacion_item = Comprobante::str_venta;
    str_comprobante_item = Comprobante::str_factura;

    connect(w, SIGNAL(closing()), this, SLOT(on_menuTransaccion_closing()));

    w->show();
    this->hide();*/
}
void ComprobanteMenu::on_menuTransaccion_closing()
{
    MenuTransaccion* menuTran = (MenuTransaccion*)sender();
    QString transaccionEscogida = menuTran->get_transaccionItem();

    Comprobante* w = new Comprobante();
    w->setAttribute(Qt::WA_DeleteOnClose);
    w->setTipoComprobante(transaccionEscogida, Comprobante::str_compra, Comprobante::str_factura);

    w->showMaximized();
    this->close();
}
void ComprobanteMenu::showEvent(QShowEvent *event)
{
    event->accept();
}
void ComprobanteMenu::closeEvent(QCloseEvent *event)
{
    event->accept();
}

void ComprobanteMenu::on_pushButton_compraPedido_clicked()
{
    Comprobante* w = new Comprobante();
    w->setAttribute(Qt::WA_DeleteOnClose);

    str_operacion_item = Comprobante::str_compra;
    str_comprobante_item = Comprobante::str_npedido;

    w->setTipoComprobante("", str_operacion_item, str_comprobante_item);

    w->showMaximized();
    this->close();
}

void ComprobanteMenu::on_pushButton_salida_clicked()
{
    Comprobante* w = new Comprobante();
    w->setAttribute(Qt::WA_DeleteOnClose);

    str_operacion_item = Comprobante::str_venta;
    str_comprobante_item = Comprobante::str_salida;

    w->setTipoComprobante("", str_operacion_item, str_comprobante_item);

    w->showMaximized();
    this->close();
}
