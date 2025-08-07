#include "fraccionarcp.h"
#include "ui_fraccionarcp.h"

FraccionarCP::FraccionarCP(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::FraccionarCP)
{
    ui->setupUi(this);

    id_doc = "";
    per_nombre = "";
    per_direccion = "";
    per_cod = "";
    tipo_impuesto = "";

    ui->tableWidget_in->hideColumn(2);
    ui->tableWidget_out->hideColumn(2);
    ui->tableWidget_in->hideColumn(4);
    ui->tableWidget_out->hideColumn(4);
    ui->tableWidget_in->hideColumn(5);
    ui->tableWidget_out->hideColumn(5);
    ui->tableWidget_in->hideColumn(6);
    ui->tableWidget_out->hideColumn(6);
}

FraccionarCP::~FraccionarCP()
{
    delete ui;
}

void FraccionarCP::select_CPE(QString serie, QString numero, bool isAll)
{
    QString str_query;
    str_query += "(SELECT c.id, c.nombre, per.direccion, per.cod, c.tipo_impuesto, c.fecha_emision, '' FROM comprobante c";
    str_query += " JOIN comprobante_has_persona c_h_per ON c.id = c_h_per.comprobante_id";
    str_query += " JOIN persona per ON per.cod = c_h_per.persona_cod";
    str_query += " WHERE c.serie='"+serie+"'"+" AND c.numero="+numero;
    str_query += " AND c.operacion_item_nombre='"+QString(VENTA)+"'";
    str_query += " AND (c.tipo_item_nombre='"+QString(BOLETA)+"'";
    str_query += " OR c.tipo_item_nombre='"+QString(FACTURA)+"')";
    str_query += ")UNION ALL(";
    str_query += "SELECT c_h_prod.cantidad, prod.nombre, prod.id, c_h_prod.precio/c_h_prod.cantidad, fam.nombre, c_h_prod.icbper, c_h_prod.tipo_impuesto FROM comprobante c";
    str_query += " JOIN comprobante_has_producto c_h_prod ON c.id = c_h_prod.comprobante_id";
    str_query += " JOIN producto prod ON prod.id = c_h_prod.producto_id";
    str_query += " JOIN familia fam ON fam.id = prod.familia_id";
    str_query += " WHERE c.serie='"+serie+"'"+" AND c.numero="+numero;
    str_query += " AND c.operacion_item_nombre='"+QString(VENTA)+"'";
    str_query += " AND (c.tipo_item_nombre='"+QString(BOLETA)+"'";
    str_query += " OR c.tipo_item_nombre='"+QString(FACTURA)+"'))";

    QSqlQuery query;
    qDebug()<<str_query<<endl;
    if(query.exec(str_query)){
        if(!query.next()){
            return;
        }
        QString id_doc = query.value(0).toString();
        QString per_nombre = query.value(1).toString();
        QString per_direccion = query.value(2).toString();
        QString per_cod = query.value(3).toString();
        QString tipo_impuesto = query.value(4).toString();
        QString fecha_emision = query.value(5).toString();

        //QDateTime dt_fecha_emision = QDateTime::fromString(query.value(5).toString(), "yyyy-MM-dd hh:mm:ss");
        this->id_doc = id_doc;
        this->per_nombre = per_nombre;
        this->per_direccion = per_direccion;
        this->per_cod = per_cod;
        this->tipo_impuesto = tipo_impuesto;
        this->fecha_emision = fecha_emision;

        int i=0;

        while(query.next()){
            QString cantidad = QString().setNum(query.value(0).toDouble(), ' ', 0);
            QString nombre = query.value(1).toString();
            QString id = query.value(2).toString();
            QString precio = QString().setNum(query.value(3).toDouble(), ' ', 2);
            QString familia_nombre = query.value(4).toString();
            QString icbper = query.value(5).toString();
            QString tipo_impuesto = query.value(6).toString();

            ui->tableWidget_in->setRowCount(ui->tableWidget_in->rowCount()+1);

            QTableWidgetItem* item_cantidad_in = new QTableWidgetItem(cantidad);
            QTableWidgetItem* item_nombre_in = new QTableWidgetItem(nombre);
            QTableWidgetItem* item_id_in = new QTableWidgetItem(id);
            QTableWidgetItem* item_precio_in = new QTableWidgetItem(precio);
            QTableWidgetItem* item_categoria_in = new QTableWidgetItem(familia_nombre);
            QTableWidgetItem* item_icbper_in = new QTableWidgetItem(icbper);
            QTableWidgetItem* item_tipo_impuesto_in = new QTableWidgetItem(tipo_impuesto);

            ui->tableWidget_in->setItem(i, 0, item_cantidad_in);
            ui->tableWidget_in->item(i, 0)->setFlags(Qt::ItemIsSelectable
                                                              | Qt::ItemIsEnabled
                                                              );
            ui->tableWidget_in->setItem(i, 1, item_nombre_in);
            ui->tableWidget_in->item(i, 1)->setFlags(Qt::ItemIsSelectable
                                                              | Qt::ItemIsEnabled
                                                              );
            ui->tableWidget_in->setItem(i, 2, item_id_in);
            ui->tableWidget_in->item(i, 2)->setFlags(Qt::ItemIsSelectable
                                                              | Qt::ItemIsEnabled
                                                              );
            ui->tableWidget_in->setItem(i, 3, item_precio_in);
            ui->tableWidget_in->item(i, 3)->setFlags(Qt::ItemIsSelectable
                                                              | Qt::ItemIsEnabled
                                                              );

            ui->tableWidget_in->setItem(i, 4, item_categoria_in);
            ui->tableWidget_in->item(i, 4)->setFlags(Qt::ItemIsSelectable
                                                              | Qt::ItemIsEnabled
                                                              );

            ui->tableWidget_in->setItem(i, 5, item_icbper_in);
            ui->tableWidget_in->item(i, 5)->setFlags(Qt::ItemIsSelectable
                                                              | Qt::ItemIsEnabled
                                                              );

            ui->tableWidget_in->setItem(i, 6, item_tipo_impuesto_in);
            ui->tableWidget_in->item(i, 6)->setFlags(Qt::ItemIsSelectable
                                                              | Qt::ItemIsEnabled
                                                              );

            ui->tableWidget_out->setRowCount(ui->tableWidget_out->rowCount()+1);

            QTableWidgetItem* item_cantidad_out;
            if(isAll){
                item_cantidad_out = new QTableWidgetItem(cantidad);
            }else{
                item_cantidad_out = new QTableWidgetItem("0");
            }
            QTableWidgetItem* item_nombre_out = new QTableWidgetItem(nombre);
            QTableWidgetItem* item_id_out = new QTableWidgetItem(id);
            QTableWidgetItem* item_precio_out = new QTableWidgetItem(precio);
            QTableWidgetItem* item_categoria_out = new QTableWidgetItem(familia_nombre);
            QTableWidgetItem* item_icbper_out = new QTableWidgetItem(icbper);
            QTableWidgetItem* item_tipo_impuesto_out = new QTableWidgetItem(tipo_impuesto);

            ui->tableWidget_out->setItem(i, 0, item_cantidad_out);
            ui->tableWidget_out->item(i, 0)->setFlags(Qt::ItemIsSelectable
                                                              | Qt::ItemIsEnabled
                                                              );
            ui->tableWidget_out->setItem(i, 1, item_nombre_out);
            ui->tableWidget_out->item(i, 1)->setFlags(Qt::ItemIsSelectable
                                                              | Qt::ItemIsEnabled
                                                              );
            ui->tableWidget_out->setItem(i, 2, item_id_out);
            ui->tableWidget_out->item(i, 2)->setFlags(Qt::ItemIsSelectable
                                                              | Qt::ItemIsEnabled
                                                              );
            ui->tableWidget_out->setItem(i, 3, item_precio_out);
            ui->tableWidget_out->item(i, 3)->setFlags(Qt::ItemIsSelectable
                                                              | Qt::ItemIsEnabled
                                                              );

            ui->tableWidget_out->setItem(i, 4, item_categoria_out);
            ui->tableWidget_out->item(i, 4)->setFlags(Qt::ItemIsSelectable
                                                              | Qt::ItemIsEnabled
                                                              );

            ui->tableWidget_out->setItem(i, 5, item_icbper_out);
            ui->tableWidget_out->item(i, 5)->setFlags(Qt::ItemIsSelectable
                                                              | Qt::ItemIsEnabled
                                                              );

            ui->tableWidget_out->setItem(i, 6, item_tipo_impuesto_out);
            ui->tableWidget_out->item(i, 6)->setFlags(Qt::ItemIsSelectable
                                                              | Qt::ItemIsEnabled
                                                              );
            i++;
        }        
    }
}
void FraccionarCP::on_pushButton_derecha_clicked()
{
    QTableWidgetItem* item_in = ui->tableWidget_in->currentItem();
    QTableWidgetItem* item_out = ui->tableWidget_out->currentItem();
    int row = 0;
    if(!item_in && !item_out){
        return;
    }
    if(item_in){
        row = item_in->row();
    }
    if(item_out){
        row = item_out->row();
    }
    double cantidad_in = ui->tableWidget_in->item(row, 0)->text().toDouble();
    if(cantidad_in == 0.0){
        return;
    }
    double cantidad_out = ui->tableWidget_out->item(row, 0)->text().toDouble();

    ui->tableWidget_in->item(row, 0)->setText(QString().setNum(cantidad_in-1, ' ', 0));
    ui->tableWidget_out->item(row, 0)->setText(QString().setNum(cantidad_out+1, ' ', 0));
}

void FraccionarCP::on_pushButton_izquierda_clicked()
{
    QTableWidgetItem* item_in = ui->tableWidget_in->currentItem();
    QTableWidgetItem* item_out = ui->tableWidget_out->currentItem();
    int row = 0;
    if(!item_in && !item_out){
        return;
    }
    if(item_in){
        row = item_in->row();
    }
    if(item_out){
        row = item_out->row();
    }
    double cantidad_in = ui->tableWidget_in->item(row, 0)->text().toDouble();
    double cantidad_out = ui->tableWidget_out->item(row, 0)->text().toDouble();
    if(cantidad_out == 0.0){
        return;
    }
    ui->tableWidget_in->item(row, 0)->setText(QString().setNum(cantidad_in+1, ' ', 0));
    ui->tableWidget_out->item(row, 0)->setText(QString().setNum(cantidad_out-1, ' ', 0));
}

void FraccionarCP::on_pushButton_ok_clicked()
{    
    for(int i=0; i<ui->tableWidget_out->rowCount(); i++){
        categorias.push_back(ui->tableWidget_out->item(i, 4)->text());
        cantidades.push_back(ui->tableWidget_out->item(i, 0)->text());
        nombres.push_back(ui->tableWidget_out->item(i, 1)->text());
        ids.push_back(ui->tableWidget_out->item(i, 2)->text());
        precios.push_back(ui->tableWidget_out->item(i, 3)->text());
        icbpers.push_back(ui->tableWidget_out->item(i, 5)->text());
        tipo_impuestos.push_back(ui->tableWidget_out->item(i, 6)->text());
    }
    this->close();
}

void FraccionarCP::on_pushButton_cancelar_clicked()
{
    id_doc = "";
    this->close();
}

void FraccionarCP::closeEvent(QCloseEvent *event)
{
    emit closing();
    event->accept();
}
