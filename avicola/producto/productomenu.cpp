#include "productomenu.h"
#include "ui_productomenu.h"

ProductoMenu::ProductoMenu(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::ProductoMenu)
{
    ui->setupUi(this);
}

ProductoMenu::~ProductoMenu()
{
    delete ui;
}

void ProductoMenu::on_pushButton_insumo_clicked()
{
    Producto* w = new Producto();
    w->setAttribute(Qt::WA_DeleteOnClose);
    w->setTipoProducto("", Producto::str_insumo);
    w->setWindowTitle("Insumo");

    w->show();
    this->close();
}

void ProductoMenu::on_pushButton_familia_clicked()
{
    Categoria* w = new Categoria();
    w->setAttribute(Qt::WA_DeleteOnClose);

    w->show();
    this->close();
}

void ProductoMenu::on_pushButton_producto_clicked()
{
    Producto* w = new Producto();
    w->setAttribute(Qt::WA_DeleteOnClose);
    w->setTipoProducto("", Producto::str_producto);

    w->show();
    this->close();
}
