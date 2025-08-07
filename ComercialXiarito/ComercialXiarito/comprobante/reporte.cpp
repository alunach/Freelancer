#include "reporte.h"
#include "ui_reporte.h"

Reporte::Reporte(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Reporte)
{
    ui->setupUi(this);

    ui->tableWidget->setColumnWidth(0, 240);
    ui->tableWidget->setColumnWidth(1, 240);
    ui->tableWidget->setColumnWidth(2, 250);


}

Reporte::~Reporte()
{
    delete ui;
}
void Reporte::setNombreCajero(QString cajero)
{
    nombreCajero = cajero;

    QString str_query = "SELECT MIN(c.fecha_emision), MAX(c.fecha_emision), c.cajero FROM comprobante c";
    str_query += " WHERE c.cajero_usuario_id = '"+SYSTEM->id_usuario+"'";
    str_query += " AND c.estado_item_nombre='Activo'";
    str_query += " GROUP BY c.cajero_usuario_id, DATE(c.fecha_emision) ORDER BY DATE(c.fecha_emision) DESC";

    QSqlQuery query;
    qDebug()<<str_query<<endl;
    if(query.exec(str_query)){

        while(query.next()){
            int rowCount = ui->tableWidget->rowCount();
            ui->tableWidget->setRowCount(rowCount+1);

            QDateTime dt_ini = query.value(0).toDateTime();
            QDateTime dt_fin = query.value(1).toDateTime();
            QString cajero = query.value(2).toString();

            QTableWidgetItem* item_ini = new QTableWidgetItem;
            QTableWidgetItem* item_fin = new QTableWidgetItem;
            QTableWidgetItem* item_cajero = new QTableWidgetItem;

            item_ini->setText(dt_ini.toString("dd/MM/yyyy hh:mm:ss"));
            item_ini->setFlags(Qt::ItemIsSelectable
                                 | Qt::ItemIsEnabled);
            item_fin->setText(dt_fin.toString("dd/MM/yyyy hh:mm:ss"));
            item_fin->setFlags(Qt::ItemIsSelectable
                                 | Qt::ItemIsEnabled);
            item_cajero->setText(cajero);
            item_cajero->setFlags(Qt::ItemIsSelectable
                                 | Qt::ItemIsEnabled);

            ui->tableWidget->setItem(rowCount, 0, item_ini);
            ui->tableWidget->setItem(rowCount, 1, item_fin);
            ui->tableWidget->setItem(rowCount, 2, item_cajero);
        }
    }
}
void Reporte::on_pushButton_imprimir_clicked()
{
    AdminPass* ap = new AdminPass(this);
    ap->setModalidad(AdminPass::ADMIN_PASS);
    //ap->setAttribute(Qt::WA_DeleteOnClose);
    ap->exec();
    bool confirmado = ap->get_confirmado();

    if(!confirmado){
        delete ap;
        return;
    }
    delete ap;

    if(!ui->tableWidget->currentItem()) return;

    SYSTEM->generatePDF_epson(this, QDateTime::fromString(ui->tableWidget->item(ui->tableWidget->currentItem()->row(), 0)->text(), "dd/MM/yyyy hh:mm:ss")
                              , QDateTime::fromString(ui->tableWidget->item(ui->tableWidget->currentItem()->row(), 1)->text(), "dd/MM/yyyy hh:mm:ss")
                              , ui->tableWidget->item(ui->tableWidget->currentItem()->row(), 2)->text(), 50);
    //SYSTEM->epson_directCut();
}

void Reporte::on_pushButton_cortar_clicked()
{
    SYSTEM->epson_directCut();
}
