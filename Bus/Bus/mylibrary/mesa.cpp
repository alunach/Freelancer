#include "mesa.h"
#include "ui_mesa.h"

Mesa::Mesa(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Mesa)
{
    ui->setupUi(this);

    esAceptar = false;
    ui->lineEdit_placa->setReadOnly(true);
    ui->spinBox_x->setReadOnly(true);
    ui->spinBox_y->setReadOnly(true);
}

Mesa::~Mesa()
{
    delete ui;
}

void Mesa::set_placa_x_y_fviaje_hviaje(QString placa, int x, int y, QDate fviaje, QTime hviaje)
{
    ui->lineEdit_placa->setText(placa);
    ui->spinBox_x->setValue(x);
    ui->spinBox_y->setValue(y);

    this->fviaje = fviaje;
    this->hviaje = hviaje;
}
QString Mesa::get_numero()
{
    if(esAceptar)
        return QString().setNum(ui->spinBox_numero->value());
    else
        return "__";
}
void Mesa::on_pushButton_aceptar_clicked()
{
    QString str_query = "SELECT a.id, b.id FROM asiento a";
    str_query += " JOIN bus b ON b.id = a.bus_id";
    str_query += " WHERE a.numero='"+QString().setNum(ui->spinBox_numero->value())+"'";
    str_query += " AND b.placa='"+ui->lineEdit_placa->text()+"'";

    QSqlQuery query;
    qDebug()<<str_query<<endl;
    if(query.exec(str_query)){
        if(query.next()){
            QString id = query.value(0).toString();
            QString busID = query.value(1).toString();

            str_query = "UPDATE asiento SET";
            str_query += " numero = "+QString().setNum(ui->spinBox_numero->value());
            str_query += ", x = "+QString().setNum(ui->spinBox_x->value());
            str_query += ", y = "+QString().setNum(ui->spinBox_y->value());
            str_query += " WHERE";
            str_query += " id = "+id;
            qDebug()<<str_query<<endl;
            if(query.exec(str_query)){
                esAceptar = true;
            }
        }else{
            QString select_bus = "(SELECT b.id FROM bus b WHERE";
            select_bus += " placa='"+ui->lineEdit_placa->text()+"')";

            str_query = "INSERT INTO asiento(bus_id, numero, x, y) VALUES ("+select_bus+", "+QString().setNum(ui->spinBox_numero->value())+", "+QString().setNum(ui->spinBox_x->value())
                    +", "+QString().setNum(ui->spinBox_y->value())+")";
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
