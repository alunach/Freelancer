#include "mesawidget.h"
#include "ui_mesawidget.h"

MesaWidget::MesaWidget(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::MesaWidget)
{
    ui->setupUi(this);

}

MesaWidget::~MesaWidget()
{
    delete ui;
}
void MesaWidget::set_idComprobante(QString str){
    ui->label_id_comprobante->setText(str);
    //ui->label_id_comprobante->hide();
}
void MesaWidget::set_mesaTitulo(QString str){
    ui->label_mesaTitulo->setText(str);    
}
void MesaWidget::set_mesaTituloStyleSheet(QString styleSheet){
    ui->label_mesaTitulo->setStyleSheet(styleSheet);
}
void MesaWidget::set_nombreZona(QString str){
    ui->label_nombreZona->setText(str);
}
void MesaWidget::set_numeroMesa(QString str){
    ui->label_numeroMesa->setText(str);
}

void MesaWidget::set_nombreCliente(QString str){
    ui->label_nombreCliente->setText(str);
}
void MesaWidget::set_nombreMozo(QString str){
    ui->comboBox_mozo_mesa->setCurrentText(str);
}
void MesaWidget::set_nombreMozos(QVector<QString> v_str)
{
    ui->comboBox_mozo_mesa->clear();
    for(int i=0; i<v_str.size(); i++)
        ui->comboBox_mozo_mesa->addItem(v_str[i]);
    ui->comboBox_mozo_mesa->model()->sort(0, Qt::AscendingOrder);
    //ui->comboBox_mozo_mesa->setCurrentIndex(0);
}
void MesaWidget::set_montoTotal(QString str){
    ui->label_montoTotal->setText(str);
}
void MesaWidget::set_documentos_mesas()
{
    QString str_query = "SELECT c.mesa, c.nombre, c.mozo, SUM(ch.precio) FROM comprobante c";
    str_query += " JOIN comprobante_has_producto ch ON c.id = ch.comprobante_id";
    str_query += " WHERE c.operacion_item_nombre = 'Venta' AND c.estado_item_nombre = 'Activo' AND c.zona = '";
    str_query += " GROUP BY c.id, c.mesa ORDER BY ";
}
void MesaWidget::cancelVenta()
{
    if(ui->label_id_comprobante->text().compare("") != 0){
        QWidget* parent = this->parentWidget();
        while(parent->objectName().compare("tabWidget_comprobante") != 0)
            parent = parent->parentWidget();

        QTabWidget* tabWidget = static_cast<QTabWidget*>(parent);
        QString separator = "&&SEPARATOR&&";
        tabWidget->setStatusTip("MesaWidget"+separator+"Efectivo"+separator+ui->label_nombreZona->text()+separator
                                +ui->label_numeroMesa->text()+separator+ui->comboBox_mozo_mesa->currentText()
                                +separator+ui->label_id_comprobante->text());
        tabWidget->setCurrentIndex(0);
    }
}
void MesaWidget::on_pushButton_addMozo_clicked()
{
    QString str_query = "INSERT INTO item(nombre, grupo_nombre)VALUES(";
    str_query += "'"+ui->comboBox_mozo_mesa->currentText()+"', 'Mozo')";
    QSqlQuery query;
    qDebug()<<str_query<<endl;

    if(query.exec(str_query)){
        ui->comboBox_mozo_mesa->addItem(ui->comboBox_mozo_mesa->currentText());
    }
}

void MesaWidget::on_pushButton_minusMozo_clicked()
{
    QString str_query = "DELETE FROM item";
    str_query += " WHERE nombre = '"+ui->comboBox_mozo_mesa->currentText()+"'";
    QSqlQuery query;
    qDebug()<<str_query<<endl;

    if(query.exec(str_query)){
        ui->comboBox_mozo_mesa->removeItem(ui->comboBox_mozo_mesa->findText(ui->comboBox_mozo_mesa->currentText()));
    }
}



void MesaWidget::on_pushButton_nuevo_mesa_clicked()
{
    qDebug()<<"nuevo"<<endl;
    if(ui->label_id_comprobante->text().compare("") != 0) return;

    QWidget* parent = this->parentWidget();
    while(parent->objectName().compare("tabWidget_comprobante") != 0)
        parent = parent->parentWidget();

    QTabWidget* tabWidget = static_cast<QTabWidget*>(parent);
    QString separator = "&&SEPARATOR&&";
    tabWidget->setStatusTip("MesaWidget"+separator+"Nuevo"+separator+ui->label_nombreZona->text()+separator
                            +ui->label_numeroMesa->text()+separator+ui->comboBox_mozo_mesa->currentText()
                            );
    tabWidget->setCurrentIndex(0); 
}
void MesaWidget::on_pushButton_imprimir_mesa_clicked()
{
    if(ui->label_id_comprobante->text().compare("") == 0) return;
    QWidget* parent = this->parentWidget();
    while(parent->objectName().compare("tabWidget_comprobante") != 0)
        parent = parent->parentWidget();

    QTabWidget* tabWidget = static_cast<QTabWidget*>(parent);
    QString separator = "&&SEPARATOR&&";
    tabWidget->setStatusTip("MesaWidget"+separator+"Imprimir"+separator+ui->label_nombreZona->text()+separator
                            +ui->label_numeroMesa->text()+separator+ui->comboBox_mozo_mesa->currentText()
                            +separator+ui->label_id_comprobante->text());
    tabWidget->setCurrentIndex(0);    
}
void MesaWidget::on_pushButton_efectivo_mesa_clicked()
{
    if(ui->label_id_comprobante->text().compare("") == 0) return;
    QMessageBox msgBox(this);
    msgBox.setIcon(QMessageBox::Warning);
    QFont font;
    font.setFamily("MS Shell Dlg 2");
    font.setBold(false);
    font.setPointSize(11);
    msgBox.setFont(font);
    QPushButton* bt_guardar = new QPushButton("Pagar(Enter) en Efectivo");
    QPushButton* bt_cancelar = new QPushButton("Cancelar(Esc)");
    bt_guardar->setFont(font);
    bt_cancelar->setFont(font);
    msgBox.addButton(bt_guardar, QMessageBox::NoRole);
    msgBox.addButton(bt_cancelar, QMessageBox::RejectRole);
    msgBox.setDefaultButton(bt_guardar);
    msgBox.setEscapeButton(bt_cancelar);
    msgBox.setWindowTitle("Advertencia");
    msgBox.setText("¿Esta Ud. seguro de terminar esta venta 1?");
    int ret = msgBox.exec();

    switch(ret){
    case 0:{
        ret = msgBox.exec();
        switch(ret){
        case 0:{
            QWidget* parent = this->parentWidget();
            while(parent->objectName().compare("tabWidget_comprobante") != 0)
                parent = parent->parentWidget();

            QTabWidget* tabWidget = static_cast<QTabWidget*>(parent);
            QString separator = "&&SEPARATOR&&";
            tabWidget->setStatusTip("MesaWidget"+separator+"Efectivo"+separator+ui->label_nombreZona->text()+separator
                                    +ui->label_numeroMesa->text()+separator+ui->comboBox_mozo_mesa->currentText()
                                    +separator+ui->label_id_comprobante->text());
            tabWidget->setCurrentIndex(0);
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
void MesaWidget::on_pushButton_editar_mesa_clicked()
{
    if(ui->label_id_comprobante->text().compare("") == 0) return;
    QWidget* parent = this->parentWidget();
    while(parent->objectName().compare("tabWidget_comprobante") != 0)
        parent = parent->parentWidget();

    QTabWidget* tabWidget = static_cast<QTabWidget*>(parent);
    QString separator = "&&SEPARATOR&&";
    tabWidget->setStatusTip("MesaWidget"+separator+"Editar"+separator+ui->label_nombreZona->text()+separator
                            +ui->label_numeroMesa->text()+separator+ui->comboBox_mozo_mesa->currentText()
                            +separator+ui->label_id_comprobante->text());
    tabWidget->setCurrentIndex(0);

    /*
    parent = this->parentWidget();
    while(parent->objectName().compare("comprobante") != 0)
        parent = parent->parentWidget();*/    

}


