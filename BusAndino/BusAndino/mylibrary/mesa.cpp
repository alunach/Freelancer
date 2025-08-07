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
    str_query += " JOIN bus_has_asiento ba ON a.id = ba.asiento_id";
    str_query += " JOIN bus b ON b.id = ba.bus_id";
    str_query += " WHERE a.numero='"+QString().setNum(ui->spinBox_numero->value())+"'";
    str_query += " AND b.placa='"+ui->lineEdit_placa->text()+"'";
    //str_query += " AND DATE(b.fecha_viaje)='"+fviaje.toString("yyyy-MM-dd")+"'";
    //str_query += " AND TIME_FORMAT(b.hora_viaje, '%H:%i')='"+hviaje.toString("hh:mm")+"'";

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
            select_bus += " placa='"+ui->lineEdit_placa->text()+"'";
            select_bus += " AND DATE(b.fecha_viaje)='"+fviaje.toString("yyyy-MM-dd")+"'";
            select_bus += " AND TIME_FORMAT(b.hora_viaje, '%H:%i')='"+hviaje.toString("hh:mm")+"')";

            str_query = "INSERT INTO asiento(numero, x, y) VALUES ("+QString().setNum(ui->spinBox_numero->value())+", "+QString().setNum(ui->spinBox_x->value())
                    +", "+QString().setNum(ui->spinBox_y->value())+")";
            str_query += "&&END_QUERY&&";
            str_query += "INSERT INTO bus_has_asiento(bus_id, asiento_id) VALUES ("+select_bus+"";
            str_query += ", (SELECT MAX(a.id) FROM asiento a))";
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
