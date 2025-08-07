#include "unidadmenu.h"
#include "ui_unidadmenu.h"

UnidadMenu::UnidadMenu(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::UnidadMenu)
{
    ui->setupUi(this);

    ui->pushButton_unid->setStyleSheet("QPushButton{color: rgb(0, 0, 0); background-color: rgb(150, 255, 255); }");
    ui->pushButton_kg->setStyleSheet("QPushButton{color: rgb(0, 0, 0); background-color: rgb(0, 150, 255); }");
    ui->pushButton_pollos->setStyleSheet("QPushButton{color: rgb(0, 0, 0); background-color: rgb(255, 255, 0); }");
}

UnidadMenu::~UnidadMenu()
{
    delete ui;
}
void UnidadMenu::on_pushButton_unid_clicked()
{
    str_nombre_item = "UNID";
    this->close();
}
void UnidadMenu::on_pushButton_kg_clicked()
{
    str_nombre_item = "KG";
    this->close();
}
void UnidadMenu::on_pushButton_pollos_clicked()
{
    str_nombre_item = "POLLOS";
    this->close();
}

void UnidadMenu::showEvent(QShowEvent *event)
{
    event->accept();
}
void UnidadMenu::closeEvent(QCloseEvent *event)
{
    emit closing();
    event->accept();
}


