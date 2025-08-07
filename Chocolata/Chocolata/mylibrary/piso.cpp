#include "piso.h"
#include "ui_piso.h"

Piso::Piso(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Piso)
{
    ui->setupUi(this);

    esAceptar = false;
    ui->spinBox_x->setReadOnly(true);
    ui->spinBox_y->setReadOnly(true);
}

Piso::~Piso()
{
    delete ui;
}
void Piso::set_x_y(int x, int y){
    this->x = x;
    this->y = y;
    ui->spinBox_x->setValue(x);
    ui->spinBox_y->setValue(y);
}
int Piso::get_numero()
{
    if(esAceptar)
        return ui->spinBox_numero->value();
    else
        return 99;
}
void Piso::on_pushButton_aceptar_clicked()
{
    QString str_query = "SELECT id FROM piso WHERE x="+QString().setNum(x)
            +" AND y="+QString().setNum(y);
    QSqlQuery query;
    qDebug()<<str_query<<endl;
    if(query.exec(str_query)){
        if(query.next()){
            QString id = query.value(0).toString();
            str_query = "UPDATE piso SET";
            str_query += " num = "+QString().setNum(ui->spinBox_numero->value());
            str_query += ", x = "+QString().setNum(x);
            str_query += ", y = "+QString().setNum(y);
            str_query += " WHERE id="+id;

            qDebug()<<str_query<<endl;
            if(query.exec(str_query)){
                esAceptar = true;
            }
        }else{
            str_query = "INSERT INTO piso(num, x, y) VALUES ("+QString().setNum(ui->spinBox_numero->value())+", "+QString().setNum(x)
                    +", "+QString().setNum(y)+")";
            qDebug()<<str_query<<endl;
            if(query.exec(str_query)){
                esAceptar = true;
            }
        }
    }else{

    }
    this->close();
}

void Piso::on_pushButton_salir_clicked()
{
    ui->spinBox_numero->setValue(99);
    this->close();
}
void Piso::closeEvent(QCloseEvent *event)
{
    emit closing();
    event->accept();
}
