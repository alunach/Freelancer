#include "comprobantepagos.h"
#include "ui_comprobantepagos.h"

ComprobantePagos::ComprobantePagos(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::ComprobantePagos)
{
    ui->setupUi(this);

    ui->lineEdit_codigo->hide();

    firstShow = false;

    this->installEventFilter(this);
    //ui->lineEdit_nombre->installEventFilter(this);
}

ComprobantePagos::~ComprobantePagos()
{
    delete ui;
}

void ComprobantePagos::on_tableWidget_nombres_itemDoubleClicked(QTableWidgetItem *item)
{

}
void ComprobantePagos::on_lineEdit_nombre_textChanged(const QString &arg1)
{
    
}
void ComprobantePagos::on_pushButton_buscarNombre_clicked()
{
    QString arg1 = ui->lineEdit_nombre->text().simplified();
    QVector<QString> persona_tipo_items;
    if(str_operacion_item.compare(Comprobante::str_compra) == 0){
        if(str_tipo_item.compare(Comprobante::str_npedido) == 0){
            persona_tipo_items.push_back(Persona::str_proveedor);
        }
        if(str_tipo_item.compare(Comprobante::str_factura) == 0){
            persona_tipo_items.push_back(Persona::str_proveedor);
        }
    }
    if(str_operacion_item.compare(Comprobante::str_venta) == 0){
        if(str_tipo_item.compare(Comprobante::str_salida) == 0){
            persona_tipo_items.push_back(Persona::str_almacenero);
        }
        if(str_tipo_item.compare(Comprobante::str_factura) == 0){
            persona_tipo_items.push_back(Persona::str_clienteRUC);
        }
        if(str_tipo_item.compare(Comprobante::str_boleta) == 0){
            persona_tipo_items.push_back(Persona::str_clienteDNI);
            persona_tipo_items.push_back(Persona::str_clienteRUC);
        }
        if(str_tipo_item.compare(Comprobante::str_npedido) == 0){
            persona_tipo_items.push_back(Persona::str_clienteDNI);
            persona_tipo_items.push_back(Persona::str_clienteRUC);
        }
    }
    QString str_query;
    str_query += "SELECT p.cod, p.nombre";
    str_query += " FROM persona p";
    str_query += " WHERE p.tipo_item_nombre = '" + persona_tipo_items[0] + "'";
    for(int i=1; i<persona_tipo_items.size(); i++){
        str_query += " OR p.tipo_item_nombre = '" + persona_tipo_items[i] + "'";
    }
    str_query += " AND p.nombre LIKE '%" + arg1 + "%'";
    str_query += " ORDER BY p.nombre";
    //str_query += " LIMIT " + QString().setNum(pos) + ", " + QString().setNum(size_query);
/*
    QSqlQuery query;
    qDebug() << str_query << "\n";

    if(query.exec(str_query)) {        
        while(query.next()) {
            QString cod = query.value(0).toString();
            QString nombre = query.value(1).toString();

            int rowCount = ui->tableWidget_nombres->rowCount();
            
            ui->tableWidgetget_nombres->setRowCount(rowCount+1);
            
            QTableWidgetItem* item_codigo = new QTableWidgetItem(cod);
            QTableWidgetItem* item_nombre = new QTableWidgetItem(nombre);
            
            ui->tableWidget_nombres->setItem(rowCount, 0, item_codigo);
            ui->tableWidget_nombres->setItem(rowCount, 1, item_nombre);
        }
    }else{
        QMessageBox::critical(this, "Error", "No se pudo realizar dicha acción", "Ok");
    }
    */
}

void ComprobantePagos::on_pushButton_pagar_clicked()
{

}

void ComprobantePagos::on_pushButton_cuotas_clicked()
{

}

void ComprobantePagos::on_pushButton_masDoc_clicked()
{

}

void ComprobantePagos::on_pushButton_salir_clicked()
{

}
bool ComprobantePagos::eventFilter(QObject *watched, QEvent *event)
{
    QWidget* w_temp;

    w_temp = this;
    if(watched == w_temp){
        if (event->type() == QEvent::Resize)
        {
            QResizeEvent* resizeEv = static_cast<QResizeEvent*>(event);
            resizeEv->size();
            //qDebug() << resizeEv->size()<<"\n";
            //qDebug()<<this->size().height()<<"\n";
            return true;
        }
        if (event->type() == QEvent::MouseButtonPress)
        {
            QMouseEvent* mousePress = static_cast<QMouseEvent*>(event);
            mousePress->pos();
            return true;
        }
        if (event->type() == QEvent::MouseButtonRelease)
        {
            QMouseEvent* mouseRelease = static_cast<QMouseEvent*>(event);
            mouseRelease->pos();
            return true;
        }

        if(event->type() == QEvent::Paint){
            if(focusWidget()){
                focusWidget()->setFocus();
            }
            if(afterShow) {
                afterShow = false;
            }
            if(!firstShow) {
                firstShow = true;

            }

            return true;
        }
        if(event->type() == QEvent::KeyPress){
            QKeyEvent *KeyEvent = (QKeyEvent*)event;
            switch(KeyEvent->key())
            {
            case Qt::Key_Escape:{

                return true;
            }break;
            }
        }
        return false;
    }

    if(watched && watched == ui->lineEdit_nombre->completer()->popup()) {

        if(event->type() == QEvent::KeyPress){
            QKeyEvent *KeyEvent = (QKeyEvent*)event;
            switch(KeyEvent->key())
            {
            case Qt::Key_Down:{
                qDebug() << "key down" << "\n";
                return false;
            }break;
            }
        }
        return false;
    }

    return eventFilter(watched, event);
}
