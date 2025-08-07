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

    QRegExp regExp_placa("[a-z|A-Z|\\-|0-9]{3,3}[\\-]{1,1}[0-9]{3,3}");
    ui->lineEdit_placa->setValidator(new QRegExpValidator(regExp_placa));
}

Piso::~Piso()
{
    delete ui;
}
void Piso::set_x_y_fviaje_hviaje(int x, int y, QDate fviaje, QTime hviaje){
    this->x = x;
    this->y = y;
    ui->spinBox_x->setValue(x);
    ui->spinBox_y->setValue(y);
    ui->dateEdit_fviaje->setDate(fviaje);
    ui->timeEdit_hviaje->setTime(hviaje);
}
QString Piso::get_placa()
{
    if(esAceptar)
        return ui->lineEdit_placa->text();
    else
        return "____";
}
void Piso::on_pushButton_aceptar_clicked()
{
    QString str_query = "SELECT id FROM bus WHERE";
    //str_query += " x="+QString().setNum(x);
    //str_query += " AND y="+QString().setNum(y);
    str_query += " placa='"+ui->lineEdit_placa->text()+"'";
    //str_query += " AND DATE(fecha_viaje)='"+ui->dateEdit_fviaje->date().toString("yyyy-MM-dd")+"'";
    //str_query += " AND TIME_FORMAT(hora_viaje, '%H:%i')='"+ui->timeEdit_hviaje->time().toString("hh:mm")+"'";
    QSqlQuery query;
    qDebug()<<str_query<<endl;
    if(query.exec(str_query)){
        if(query.next()){
            QString id = query.value(0).toString();
            str_query = "UPDATE bus SET";
            str_query += " placa = '"+ui->lineEdit_placa->text()+"'";
            str_query += ", x = "+QString().setNum(x);
            str_query += ", y = "+QString().setNum(y);
            str_query += " WHERE id="+id;

            qDebug()<<str_query<<endl;
            if(query.exec(str_query)){
                esAceptar = true;
            }
        }else{
            str_query = "INSERT INTO bus(placa, x, y, fecha_viaje, hora_viaje) VALUES (";
            str_query += "'"+ui->lineEdit_placa->text()+"'";
            str_query += ", "+QString().setNum(x);
            str_query += ", "+QString().setNum(y)+"";
            str_query += ", '"+ui->dateEdit_fviaje->date().toString("yyyy-MM-dd")+"'";
            str_query += ", '"+ui->timeEdit_hviaje->time().toString("hh:mm")+"')";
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
    ui->lineEdit_placa->setText("____");
    this->close();
}
void Piso::closeEvent(QCloseEvent *event)
{
    emit closing();
    event->accept();
}

void Piso::on_lineEdit_placa_textChanged(const QString &arg1)
{
    disconnect(ui->lineEdit_placa, SIGNAL(textChanged(QString)), this, SLOT(on_lineEdit_placa_textChanged(QString)));
    ui->lineEdit_placa->setText(arg1.toUpper());
    connect(ui->lineEdit_placa, SIGNAL(textChanged(QString)), this, SLOT(on_lineEdit_placa_textChanged(QString)));
}
