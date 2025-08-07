#include "gridzone.h"
#include "ui_gridzone.h"

GridZone::GridZone(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::GridZone)
{
    ui->setupUi(this);    

    QString str_query = "SELECT i.nombre FROM item i";
    str_query += " WHERE i.grupo_nombre = 'Zona'";
    str_query += " ORDER BY i.nombre";
    QSqlQuery query;
    qDebug()<<str_query<<endl;

    if(query.exec(str_query)){
        while(query.next()){
            ui->comboBox_tituloZona->addItem(query.value(0).toString());
        }
        ui->comboBox_tituloZona->setCurrentIndex(0);
    }

    str_query = "SELECT i.nombre FROM item i";
    str_query += " WHERE i.grupo_nombre = 'Mozo'";
    str_query += " ORDER BY i.nombre";

    qDebug()<<str_query<<endl;

    if(query.exec(str_query)){
        while(query.next()){
            ui->comboBox_nombreMozo->addItem(query.value(0).toString());
        }
        ui->comboBox_nombreMozo->setCurrentIndex(0);
    }

    ui->spinBox_filas->setValue(5);
    ui->spinBox_columnas->setValue(6);
    ui->spinBox_filas->setReadOnly(true);
    ui->spinBox_columnas->setReadOnly(true);
    on_comboBox_tituloZona_activated(ui->comboBox_tituloZona->currentText());
}

GridZone::~GridZone()
{
    delete ui;
}

void GridZone::showEvent(QShowEvent *event)
{
    event->accept();

}
void GridZone::setTituloZona(QString str)
{
    ui->comboBox_tituloZona->setCurrentText(str);
}

void GridZone::set_filas_columnas(int filas, int columnas)
{
    ui->spinBox_filas->setValue(filas);
    ui->spinBox_columnas->setValue(columnas);
}
void GridZone::setMozos_eco()
{
    QVector<QString> v_mozos;
    //qDebug()<<"ini set mozos eco"<<endl;
    for(int i=0; i < ui->comboBox_nombreMozo->count(); i++){
        v_mozos.push_back(ui->comboBox_nombreMozo->itemText(i));
    }
    //qDebug()<<"set mozos eco 2"<<endl;
    for(int i = 0; i < ui->spinBox_filas->value(); i++){
        for(int j = 0; j < ui->spinBox_columnas->value(); j++){

            MesaWidget* w = static_cast<MesaWidget*>(ui->gridLayout_mesas->itemAtPosition(i, j)->widget());
            w->set_nombreMozos(v_mozos);
        }
        //qDebug()<<"fin set mozos eco"<<endl;
    }
}
void GridZone::select_comprobantes()
{
    QString str_query = "SELECT c.id FROM comprobante";
    str_query += " JOIN zona_mesa";
}
void GridZone::updateZone()
{
    /*ui->spinBox_filas->setValue(5);
    ui->spinBox_columnas->setValue(6);*/

    on_comboBox_tituloZona_activated(ui->comboBox_tituloZona->currentText());
}
void GridZone::setComprobantes_eco()
{

}
void GridZone::insert_mesa(int fila, int columna)
{

}

void GridZone::clean_mesas()
{
    QLayoutItem *child; //replace with widget
    while ((child = ui->gridLayout_mesas->takeAt(0)) != 0) {
        QWidget* w = child->widget();
        delete child;
        w->setParent(nullptr);
        //qDebug()<<w<<endl;
        w->close();
        /*
        if(w->objectName().compare("Mesa_1_1") != 0)
            delete w;
        else
            w->show();*/
    }
    /*
    for(int i = 0; i < ui->spinBox_filas->value(); i++){
        for(int j = 0; j < ui->spinBox_columnas->value(); j++){
            SYSTEM->remove(ui->gridLayout_mesas, i, j, true);
        }
    }*/
}
void GridZone::clean_void_mesas()
{
    for(int i = 0; i < ui->spinBox_filas->value(); i++){
        for(int j = 0; j < ui->spinBox_columnas->value(); j++){

            MesaWidget* w = (MesaWidget*)ui->gridLayout_mesas->itemAtPosition(i, j)->widget();
            if(w && w->objectName().compare("Mesa", Qt::CaseInsensitive) == 0) {
                delete w;
            }
        }
    }
}

void GridZone::on_spinBox_filas_valueChanged(int arg1)
{
    set_mesaWidget(arg1, ui->spinBox_columnas->value(), ui->comboBox_tituloZona->currentText());
    setMozos_eco();
}

void GridZone::on_spinBox_columnas_valueChanged(int arg1)
{
    set_mesaWidget(ui->spinBox_filas->value(), arg1, ui->comboBox_tituloZona->currentText());
    setMozos_eco();
}

void GridZone::set_mesaWidget(int x, int y, QString zona)
{
    qDebug()<<"1"<<endl;
    clean_mesas();
    qDebug()<<"2"<<endl;
    int count = 1;
    for(int i = 0; i < x; i++){
        for(int j = 0; j < y; j++){
            MesaWidget* w = new MesaWidget();
            w->setAttribute(Qt::WA_DeleteOnClose);
            w->setObjectName("Mesa_"+QString().setNum(i+1)+"_"+QString().setNum(j+1));
            w->set_mesaTitulo("Mesa_"+QString().setNum(i+1)+"_"+QString().setNum(j+1));

            w->set_nombreZona(zona);
            w->set_numeroMesa(QString().setNum(count++));
            //connect(w, SIGNAL(clicked()), this, SLOT(on_toolButton_plato_clicked()));

            ui->gridLayout_mesas->addWidget(w, i, j);
        }
    }
    qDebug()<<"3"<<endl;
    //clean_void_mesas();
    qDebug()<<"4"<<endl;
}

void GridZone::on_pushButton_addZona_clicked()
{    
    QString str_query = "INSERT INTO item(nombre, grupo_nombre)VALUES(";
    str_query += "'"+ui->comboBox_tituloZona->currentText()+"', 'Zona')";
    QSqlQuery query;
    qDebug()<<str_query<<endl;

    if(query.exec(str_query)){
        ui->comboBox_tituloZona->addItem(ui->comboBox_tituloZona->currentText());
    }
}

void GridZone::on_pushButton_minusZona_clicked()
{
    QMessageBox msgBox(this);
    msgBox.setIcon(QMessageBox::Warning);
    QFont font;
    font.setFamily("MS Shell Dlg 2");
    font.setBold(false);
    font.setPointSize(11);
    msgBox.setFont(font);
    QPushButton* bt_guardar = new QPushButton("Eliminar(Enter) en "+ui->comboBox_tituloZona->currentText());
    QPushButton* bt_cancelar = new QPushButton("Cancelar(Esc)");
    bt_guardar->setFont(font);
    bt_cancelar->setFont(font);
    msgBox.addButton(bt_guardar, QMessageBox::NoRole);
    msgBox.addButton(bt_cancelar, QMessageBox::RejectRole);
    msgBox.setDefaultButton(bt_guardar);
    msgBox.setEscapeButton(bt_cancelar);
    msgBox.setWindowTitle("Advertencia");
    msgBox.setText("¿Esta Ud. seguro de querer eliminar esta zona?");
    int ret = msgBox.exec();

    switch(ret){
    case 0:{
        ret = msgBox.exec();
        switch(ret){
        case 0:{
            QString str_query = "DELETE FROM item";
            str_query += " WHERE nombre = '"+ui->comboBox_tituloZona->currentText()+"'";
            QSqlQuery query;
            qDebug()<<str_query<<endl;

            if(query.exec(str_query)){
                ui->comboBox_tituloZona->removeItem(ui->comboBox_tituloZona->findText(ui->comboBox_tituloZona->currentText()));
            }
        }break;
        case 1:{

            return;
        }break;
        }
    }break;
    case 1:{

        return;
    }break;
    }
}

void GridZone::on_pushButton_addMozo_clicked()
{    
    QString str_query = "INSERT INTO item(nombre, grupo_nombre)VALUES(";
    str_query += "'"+ui->comboBox_nombreMozo->currentText()+"', 'Mozo')";
    QSqlQuery query;
    qDebug()<<str_query<<endl;

    if(query.exec(str_query)){
        ui->comboBox_nombreMozo->addItem(ui->comboBox_nombreMozo->currentText());
        setMozos_eco();
    }
}

void GridZone::on_pushButton_minusMozo_clicked()
{
    QMessageBox msgBox(this);
    msgBox.setIcon(QMessageBox::Warning);
    QFont font;
    font.setFamily("MS Shell Dlg 2");
    font.setBold(false);
    font.setPointSize(11);
    msgBox.setFont(font);
    QPushButton* bt_guardar = new QPushButton("Eliminar(Enter) en "+ui->comboBox_nombreMozo->currentText());
    QPushButton* bt_cancelar = new QPushButton("Cancelar(Esc)");
    bt_guardar->setFont(font);
    bt_cancelar->setFont(font);
    msgBox.addButton(bt_guardar, QMessageBox::NoRole);
    msgBox.addButton(bt_cancelar, QMessageBox::RejectRole);
    msgBox.setDefaultButton(bt_guardar);
    msgBox.setEscapeButton(bt_cancelar);
    msgBox.setWindowTitle("Advertencia");
    msgBox.setText("¿Esta Ud. seguro de querer eliminar este mozo?");
    int ret = msgBox.exec();

    switch(ret){
    case 0:{

        ret = msgBox.exec();
        switch(ret){
        case 0:{
            QString str_query = "DELETE FROM item";
            str_query += " WHERE nombre = '"+ui->comboBox_nombreMozo->currentText()+"'";
            QSqlQuery query;
            qDebug()<<str_query<<endl;

            if(query.exec(str_query)){
                ui->comboBox_nombreMozo->removeItem(ui->comboBox_nombreMozo->findText(ui->comboBox_nombreMozo->currentText()));
                setMozos_eco();
            }
        }break;
        case 1:{

            return;
        }break;
        }
    }break;
    case 1:{

        return;
    }break;
    }

}

void GridZone::on_comboBox_tituloZona_currentTextChanged(const QString &arg1)
{


}

void GridZone::on_comboBox_tituloZona_activated(const QString &arg1)
{
    qDebug()<<"1"<<endl;
    set_mesaWidget(ui->spinBox_filas->value(), ui->spinBox_columnas->value(), arg1);
    qDebug()<<"2"<<endl;
    setMozos_eco();
    qDebug()<<"3"<<endl;

    QString str_query = "SELECT MAX(c.id), c.mesa, c.nombre, c.mozo, SUM(ch.precio) FROM";
    str_query += " comprobante c";
    str_query += " JOIN comprobante_has_producto ch ON c.id = ch.comprobante_id";
    str_query += " WHERE c.operacion_item_nombre = 'Venta' AND c.estado_item_nombre = 'Pendiente' AND c.zona = '"+arg1+"'";
    str_query += " GROUP BY c.zona, c.mesa";
    QSqlQuery query;

    qDebug()<<str_query<<endl;
    if(query.exec(str_query)){

        while(query.next()){
            QString id = query.value(0).toString();
            QString mesa = query.value(1).toString();
            QString nombre = query.value(2).toString();
            QString mozo = query.value(3).toString();
            QString precio = query.value(4).toString();
            int count = mesa.toInt();
            int filas = (count-1)/ui->spinBox_filas->value();
            int columnas = (count-1)%(ui->spinBox_columnas->value());
            qDebug()<<count<<" "<<filas<<" "<<columnas<<endl;
            MesaWidget* w = static_cast<MesaWidget*>(ui->gridLayout_mesas->itemAtPosition(filas, columnas)->widget());
            qDebug()<<"hola"<<endl;
            w->set_idComprobante(id);
            w->set_mesaTituloStyleSheet("background-color: rgb(255, 0, 100);\ncolor: rgb(255, 255, 255);");
            w->set_nombreCliente(nombre);
            w->set_nombreMozo(mozo);
            w->set_montoTotal(QString().setNum(precio.toDouble(), ' ', 2));
            qDebug()<<"?"<<endl;
        }
    }
    qDebug()<<"4"<<endl;

}

void GridZone::on_pushButton_cancelarVentas_clicked()
{
    QMessageBox msgBox(this);
    msgBox.setIcon(QMessageBox::Warning);
    QFont font;
    font.setFamily("MS Shell Dlg 2");
    font.setBold(false);
    font.setPointSize(11);
    msgBox.setFont(font);
    QPushButton* bt_guardar = new QPushButton("Cancelar Ventas(Enter) en "+ui->comboBox_tituloZona->currentText());
    QPushButton* bt_cancelar = new QPushButton("Cancelar(Esc)");
    bt_guardar->setFont(font);
    bt_cancelar->setFont(font);
    msgBox.addButton(bt_guardar, QMessageBox::NoRole);
    msgBox.addButton(bt_cancelar, QMessageBox::RejectRole);
    msgBox.setDefaultButton(bt_guardar);
    msgBox.setEscapeButton(bt_cancelar);
    msgBox.setWindowTitle("Advertencia");
    msgBox.setText("¿Esta Ud. seguro de querer cancelar las ventas?. Este proceso puede demorar un poco.");
    int ret = msgBox.exec();

    switch(ret){
    case 0:{
        ret = msgBox.exec();
        switch(ret){
        case 0:{
            for(int i = 0; i < ui->spinBox_filas->value(); i++){
                for(int j = 0; j < ui->spinBox_columnas->value(); j++){

                    MesaWidget* w = (MesaWidget*)ui->gridLayout_mesas->itemAtPosition(i, j)->widget();
                    w->cancelVenta();
                }
            }
        }break;
        case 1:{

            return;
        }break;
        }
    }break;
    case 1:{

        return;
    }break;
    }
}
