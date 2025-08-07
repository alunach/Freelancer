#include "mesa.h"
#include "ui_mesa.h"

Mesa::Mesa(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Mesa)
{
    ui->setupUi(this);

    esAceptar = false;
    ui->spinBox_numeroPiso->setReadOnly(true);
    ui->spinBox_x->setReadOnly(true);
    ui->spinBox_y->setReadOnly(true);
}

Mesa::~Mesa()
{
    delete ui;
}

void Mesa::set_piso_x_y(int piso, int x, int y){
    ui->spinBox_numeroPiso->setValue(piso);
    ui->spinBox_x->setValue(x);
    ui->spinBox_y->setValue(y);
}
int Mesa::get_numero()
{
    if(esAceptar)
        return ui->spinBox_numero->value();
    else
        return 99;
}
void Mesa::on_pushButton_aceptar_clicked()
{
    QString str_query = "SELECT m.id FROM mesa m";
    str_query += " JOIN piso_has_mesa pm ON m.id = pm.mesa_id";
    str_query += " JOIN piso p ON p.id = pm.piso_id";
    str_query += " WHERE p.num="+QString().setNum(ui->spinBox_numeroPiso->value())+" AND m.num="+QString().setNum(ui->spinBox_numero->value());

    QSqlQuery query;
    qDebug()<<str_query<<endl;
    if(query.exec(str_query)){
        if(query.next()){
            QString id = query.value(0).toString();

            str_query = "UPDATE mesa SET";
            str_query += " num = "+QString().setNum(ui->spinBox_numero->value());
            str_query += ", x = "+QString().setNum(ui->spinBox_x->value());
            str_query += ", y = "+QString().setNum(ui->spinBox_y->value());
            str_query += " WHERE";
            str_query += " id = "+id;
            qDebug()<<str_query<<endl;
            if(query.exec(str_query)){
                esAceptar = true;
            }
        }else{
            str_query = "INSERT INTO mesa(num, x, y) VALUES ("+QString().setNum(ui->spinBox_numero->value())+", "+QString().setNum(ui->spinBox_x->value())
                    +", "+QString().setNum(ui->spinBox_y->value())+")";
            str_query += "&&END_QUERY&&";
            str_query += "INSERT INTO piso_has_mesa(piso_id, mesa_id) VALUES ((SELECT p.id FROM piso p WHERE p.num = "+QString().setNum(ui->spinBox_numeroPiso->value())+")";
            str_query += ", (SELECT MAX(m.id) FROM mesa m))";
            str_query += "&&END_QUERY&&";
            SYSTEM->multiple_query(str_query);
            qDebug()<<str_query<<endl;
            if(query.exec(str_query)){
                esAceptar = true;
            }
        }
    }else{

    }
    this->close();
}

void Mesa::on_pushButton_salir_clicked()
{
    ui->spinBox_numero->setValue(99);
    this->close();
}
void Mesa::closeEvent(QCloseEvent *event)
{
    emit closing();
    event->accept();
}
