#include "cobranza.h"
#include "ui_cobranza.h"

Cobranza::Cobranza(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Cobranza)
{
    ui->setupUi(this);

    ui->dateTimeEdit_fechaEmision->setDateTime(QDateTime::currentDateTime());
    /*
    timer = new QTimer(this);
    connect(timer, SIGNAL(timeout()), this, SLOT(on_timer_timeout()));
    timer->start(1000);*/
    ui->pushButton_guardar->hide();
    ui->pushButton_disparar->hide();
    ui->pushButton_pararReloj->hide();

    ui->tableWidget->setColumnWidth(NOMBRE, 300);
    ui->tableWidget->setColumnWidth(SALDO, 160);
    ui->tableWidget->setColumnWidth(MONTO, 150);
    ui->tableWidget->setColumnWidth(TOTAL, 170);
    ui->tableWidget->setColumnWidth(ACUENTA, 140);
    ui->tableWidget->setColumnWidth(SALDO_MENOS_ACUENTA, 160);
    ui->tableWidget->setColumnWidth(TOTAL_2, 180);
    ui->tableWidget->setColumnWidth(ID, 0);
    ui->tableWidget->setColumnWidth(ID_COBRANZA, 0);
    ui->tableWidget->setColumnWidth(ID_PERSONA, 0);

    DoubleSpinBoxDelegate* delegate = new DoubleSpinBoxDelegate();
    delegate->setMinimum(0);
    delegate->setMaximum(10000000);
    delegate->setDecimals(2);
    ui->tableWidget->setItemDelegateForColumn(SALDO, delegate);

    delegate = new DoubleSpinBoxDelegate();
    delegate->setMinimum(0);
    delegate->setMaximum(10000000);
    delegate->setDecimals(2);
    ui->tableWidget->setItemDelegateForColumn(MONTO, delegate);

    delegate = new DoubleSpinBoxDelegate();
    delegate->setMinimum(0);
    delegate->setMaximum(10000000);
    delegate->setDecimals(2);
    ui->tableWidget->setItemDelegateForColumn(TOTAL, delegate);

    delegate = new DoubleSpinBoxDelegate();
    delegate->setMinimum(0);
    delegate->setMaximum(10000000);
    delegate->setDecimals(2);
    ui->tableWidget->setItemDelegateForColumn(ACUENTA, delegate);

    delegate = new DoubleSpinBoxDelegate();
    delegate->setMinimum(0);
    delegate->setMaximum(10000000);
    delegate->setDecimals(2);
    ui->tableWidget->setItemDelegateForColumn(TOTAL_2, delegate);

    ui->dateTimeEdit_fechaEmision->setDateTime(QDateTime::currentDateTime());

    select(ui->dateTimeEdit_fechaEmision->date());
}

Cobranza::~Cobranza()
{
    delete ui;
}
void Cobranza::on_timer_timeout()
{
    int day = ui->dateTimeEdit_fechaEmision->date().day();
    ui->dateTimeEdit_fechaEmision->setDateTime(QDateTime::currentDateTime());
    int day_after = ui->dateTimeEdit_fechaEmision->date().day();
    if(day != day_after)
        select(ui->dateTimeEdit_fechaEmision->date());
    ui->label_dia->setText(ui->dateTimeEdit_fechaEmision->date().toString("dd-ddd"));
}
void Cobranza::on_pushButton_pararReloj_clicked()
{
    disconnect(timer, SIGNAL(timeout()), this, SLOT(on_timer_timeout()));
}
void Cobranza::on_pushButton_izqCom_clicked()
{
    cobranza_id = "";
    ui->dateTimeEdit_fechaEmision->setDate(ui->dateTimeEdit_fechaEmision->date().addDays(-1));
    ui->label_dia->setText(ui->dateTimeEdit_fechaEmision->date().toString("dd-ddd"));
    select(ui->dateTimeEdit_fechaEmision->date());

}

void Cobranza::on_pushButton_derCom_clicked()
{
    cobranza_id = "";
    ui->dateTimeEdit_fechaEmision->setDate(ui->dateTimeEdit_fechaEmision->date().addDays(1));
    ui->label_dia->setText(ui->dateTimeEdit_fechaEmision->date().toString("dd-ddd"));
    select(ui->dateTimeEdit_fechaEmision->date());
}
void Cobranza::on_pushButton_disparar_clicked()
{
    ui->dateTimeEdit_fechaEmision->setDateTime(QDateTime::currentDateTime());
    connect(timer, SIGNAL(timeout()), this, SLOT(on_timer_timeout()));
    timer->start(1000);
}
void Cobranza::on_pushButton_buscarCodPer_clicked()
{
    qDebug() << "COD PER" << "\n";
    QString arg1 = ui->lineEdit_cod->text();
    if(arg1.length() == 8 || arg1.length() == 11) {
        /*
        if(!hasSunatReniec) {
            QLabel* label_captcha = new QLabel(this);

            QLineEdit* lineEdit_captcha = new QLineEdit(this);


            QTableWidget* tableWidget_establecimientos = new QTableWidget(this);


            sunat_consultaRUC.set_data(label_captcha, ui->lineEdit_codigo
                                       , lineEdit_captcha, ui->lineEdit_nombre, 0, 0
                                       , ui->lineEdit_direccion, 0, 0
                                       , tableWidget_establecimientos);

            label_captcha->hide();
            lineEdit_captcha->hide();
            tableWidget_establecimientos->hide();

            reniec_consultDNI.set_data(label_captcha, ui->lineEdit_codigo
                                       , lineEdit_captcha, ui->lineEdit_nombre
                                       , ui->lineEdit_direccion);

            hasSunatReniec = true;

            disconnect(ui->lineEdit_codigo, SIGNAL(textChanged(QString))
                       , this, SLOT(on_lineEdit_codigo_textChanged(QString)));
            ui->lineEdit_codigo->setText("");
            ui->lineEdit_codigo->setText(arg1);
            connect(ui->lineEdit_codigo, SIGNAL(textChanged(QString))
                       , this, SLOT(on_lineEdit_codigo_textChanged(QString)));
        }*/
    }

    QVector<QString> persona_tipo_items;
    persona_tipo_items.push_back(Persona::str_clienteDNI);
    persona_tipo_items.push_back(Persona::str_clienteRUC);
    QString str_query;
    str_query += "SELECT p.id, p.nombre";
    str_query += ", p.direccion";
    str_query += " FROM persona p";
    str_query += " WHERE (p.tipo_item_nombre = '" + persona_tipo_items[0] + "'";
    for(int i=1; i<persona_tipo_items.size(); i++){
        str_query += " OR p.tipo_item_nombre = '" + persona_tipo_items[i] + "'";
    }
    str_query += ")";
    str_query += " AND p.cod = '" + arg1 + "'";

    QSqlQuery query;
    qDebug()<<str_query<<"\n";
    if(query.exec(str_query)) {
        if(query.next()) {
            QString cod = query.value(0).toString();
            QString nombre = query.value(1).toString();
            QString direccion = query.value(2).toString();

            ui->lineEdit_codigo->setText(cod);
            ui->lineEdit_nombre->setText(nombre);

        }
    }else{
        QMessageBox::critical(this, "Error", "No se pudo realizar dicha acción", "Ok");
    }
}



void Cobranza::on_pushButton_buscarNomPer_clicked()
{
    ui->lineEdit_nombre->clear();

    QString arg1 = ui->lineEdit_nombre->text().simplified();
    QVector<QString> persona_tipo_items;

    persona_tipo_items.push_back(Persona::str_clienteDNI);
    persona_tipo_items.push_back(Persona::str_clienteRUC);
    QString str_query;
    str_query += "SELECT p.cod, p.nombre";
    str_query += " FROM persona p";
    str_query += " WHERE (p.tipo_item_nombre = '" + persona_tipo_items[0] + "'";
    for(int i=1; i<persona_tipo_items.size(); i++){
        str_query += " OR p.tipo_item_nombre = '" + persona_tipo_items[i] + "'";
    }
    str_query += ")";
    str_query += " AND p.nombre LIKE '%" + arg1 + "%'";
    str_query += " AND p.estado_item_nombre = 'Activo'";
    str_query += " ORDER BY p.nombre";
    //str_query += " LIMIT " + QString().setNum(pos) + ", " + QString().setNum(size_query);

    QSqlQuery query;
    qDebug() << str_query << "\n";

    if(query.exec(str_query)) {
        QStringList list;
        while(query.next()) {
            QString cod = query.value(0).toString();
            QString nombre = query.value(1).toString();

            list << nombre + " ;;;;; " + cod;

            //pos++;
        }
        //model->setStringList(list);
        QCompleter* c = new QCompleter(list);
        c->setCaseSensitivity(Qt::CaseInsensitive);
        c->setCompletionMode(QCompleter::PopupCompletion);
        c->setModelSorting(QCompleter::CaseInsensitivelySortedModel);
        c->setFilterMode(Qt::MatchContains);

        connect(c, SIGNAL(activated(QString)), this, SLOT(on_completer_buscarNombre_activated(QString)));
        //c->popup()->installEventFilter(this);

        ui->lineEdit_nombre->setCompleter(c);
        c->complete();

        ui->lineEdit_nombre->setFocus(Qt::TabFocusReason);
    }else{
        QMessageBox::critical(this, "Error", "No se pudo realizar dicha acción", "Ok");
    }
}
void Cobranza::on_completer_buscarNombre_activated(const QString& arg1)
{
    QString split_arg1 = arg1;
    QStringList list = split_arg1.split(";;;;;", Qt::SkipEmptyParts);
    QString cod;
    if(list.size() > 1) {
        cod = list[1].trimmed();
    }

    QString str_query;
    str_query += "SELECT p.id, p.nombre";
    str_query += ", p.direccion";
    str_query += " FROM persona p";
    str_query += " WHERE p.cod = '" + cod + "'";
    str_query += " AND p.estado_item_nombre = 'Activo'";
    str_query += "";

    QSqlQuery query;
    qDebug() << str_query << "\n";

    if(query.exec(str_query)) {
        if(query.next()) {
            //ui->pushButton_disparar->click();

            QString id = query.value(0).toString();
            QString nombre = query.value(1).toString();


            ui->lineEdit_codigo->setText(id);
            ui->lineEdit_cod->setText(cod);
            //connect(ui->lineEdit_codigo, SIGNAL(textChanged(QString)), this, SLOT(on_lineEdit_codigo_textChanged(QString)));
            disconnect(ui->lineEdit_nombre, SIGNAL(textChanged(QString)), this, SLOT(on_lineEdit_nombre_textChanged(QString)));
            ui->lineEdit_nombre->setText(nombre);
            connect(ui->lineEdit_nombre, SIGNAL(textChanged(QString)), this, SLOT(on_lineEdit_nombre_textChanged(QString)));

            insert_cobranza("", "", id, nombre, "0.00", "0.00", "0.00");
            select_saldo(ui->dateTimeEdit_fechaEmision->date(), id);
            select_montos(ui->dateTimeEdit_fechaEmision->date(), id);
        }
    }else{
        QMessageBox::critical(this, "Error", "No se pudo realizar dicha acción", "Ok");
    }
}

void Cobranza::select(QDate fecha)
{
    for(int i=0; i<ui->tableWidget->rowCount(); i++) ui->tableWidget->removeRow(0);
    ui->tableWidget->setRowCount(0);

    QSqlQuery query;
    QString str_query;
    str_query = "SELECT id FROM cobranza where DATE(fecha) = '"+fecha.toString("yyyy-MM-dd")+"'";
    qDebug()<<str_query<<"\n";
    if(query.exec(str_query)){
        if(query.next()){
            QString cobranza_id = query.value(0).toString();
            this->cobranza_id = cobranza_id;
            str_query = "SELECT id, cobranza_id, persona_id, nombre, saldo, monto, acuenta FROM cobranza_has_persona WHERE cobranza_id = "+cobranza_id;
            str_query += " ORDER BY orden ASC";
            qDebug()<<str_query<<"\n";
            if(query.exec(str_query)){
                ui->pushButton_showSave->setText("Guardado");
                ui->pushButton_showSave->setIcon(QIcon(":/new/Iconos/advice_accept_ok_theaction_10829.png"));

                while(query.next()){
                    QString id = query.value(0).toString();
                    QString cobranza_id = query.value(1).toString();
                    QString persona_id = query.value(2).toString();
                    QString nombre = query.value(3).toString();
                    QString saldo = query.value(4).toString();
                    QString monto = query.value(5).toString();
                    QString acuenta = query.value(6).toString();

                    insert_cobranza(id, cobranza_id, persona_id, nombre, saldo, monto, acuenta);
                }
                select_montos(ui->dateTimeEdit_fechaEmision->date());
            }else{

            }
        }else{
            str_query = "SELECT '', '', cob_per.persona_id, cob_per.nombre, cob_per.saldo, cob_per.monto, cob_per.acuenta FROM";
            str_query += " (SELECT MAX(cob.id) AS id, cob.fecha FROM cobranza cob";
            str_query += " WHERE DATE(cob.fecha) < '"+ui->dateTimeEdit_fechaEmision->date().toString("yyyy-MM-dd")+"') AS cob";
            str_query += " JOIN cobranza_has_persona cob_per ON cob.id = cob_per.cobranza_id";
            str_query += " ORDER BY cob_per.orden ASC";
            qDebug()<<str_query<<"\n";
            if(query.exec(str_query)){
                ui->pushButton_showSave->setText("Falta guardar");
                ui->pushButton_showSave->setIcon(QIcon(":/new/Iconos/uncheck.png"));
                while(query.next()){
                    QString id = query.value(0).toString();
                    QString cobranza_id = query.value(1).toString();
                    QString persona_id = query.value(2).toString();
                    QString nombre = query.value(3).toString();
                    QString saldo = query.value(4).toString();
                    QString monto = query.value(5).toString();
                    QString acuenta = query.value(6).toString();

                    insert_cobranza(id, cobranza_id, persona_id, nombre, QString().setNum(saldo.toDouble()
                                                                                          +monto.toDouble()-acuenta.toDouble(), ' ', 2), "0.00", "0.00");
                }

                select_montos(ui->dateTimeEdit_fechaEmision->date());
            }
        }
    }

}
void Cobranza::select_montos(QDate fecha)
{
    QSqlQuery query;
    QString str_query;
    str_query = "SELECT SUM(ch_prod.precio), ch_per.persona_id FROM comprobante c";
    str_query += " JOIN comprobante_has_persona ch_per ON c.id=ch_per.comprobante_id";
    str_query += " JOIN comprobante_has_producto ch_prod ON c.id=ch_prod.comprobante_id";
    str_query += " WHERE DATE(c.fecha_emision) = '"+fecha.toString("yyyy-MM-dd")+"'  GROUP BY ch_per.persona_id";

    qDebug()<<str_query<<"\n";
    if(query.exec(str_query)){
        while(query.next()){
            QString persona_id = query.value(1).toString();
            int row = search_persona_id(persona_id);
            if(row != -1){
                disconnect(ui->tableWidget, SIGNAL(itemChanged(QTableWidgetItem*)), this, SLOT(on_tableWidget_itemChanged(QTableWidgetItem*)));
                ui->tableWidget->item(row, MONTO)->setText(QString().setNum(query.value(0).toDouble(),' ',2));
                double saldo = ui->tableWidget->item(row, SALDO)->text().toDouble();
                double monto = ui->tableWidget->item(row, MONTO)->text().toDouble();
                double acuenta = ui->tableWidget->item(row, ACUENTA)->text().toDouble();

                ui->tableWidget->item(row, TOTAL)->setText(QString().setNum(saldo+monto, ' ', 2));
                ui->tableWidget->item(row, TOTAL_2)->setText(QString().setNum(saldo+monto-acuenta, ' ', 2));
                connect(ui->tableWidget, SIGNAL(itemChanged(QTableWidgetItem*)), this, SLOT(on_tableWidget_itemChanged(QTableWidgetItem*)));
            }
        }
    }
}
void Cobranza::select_montos(QDate fecha, QString persona_id)
{
    QSqlQuery query;
    QString str_query;
    str_query = "SELECT SUM(ch_prod.precio) FROM comprobante c";
    str_query += " JOIN comprobante_has_persona ch_per ON c.id=ch_per.comprobante_id";
    str_query += " JOIN comprobante_has_producto ch_prod ON c.id=ch_prod.comprobante_id";
    str_query += " WHERE DATE(c.fecha_emision) = '"+fecha.toString("yyyy-MM-dd")+"'";
    str_query += " AND ch_per.persona_id = '"+persona_id+"'";

    qDebug()<<str_query<<"\n";
    if(query.exec(str_query)){
        if(query.next()){
            int row = search_persona_id(persona_id);
            disconnect(ui->tableWidget, SIGNAL(itemChanged(QTableWidgetItem*)), this, SLOT(on_tableWidget_itemChanged(QTableWidgetItem*)));
            ui->tableWidget->item(row, MONTO)->setText(QString().setNum(query.value(0).toDouble(),' ',2));
            double saldo = ui->tableWidget->item(row, SALDO)->text().toDouble();
            double monto = ui->tableWidget->item(row, MONTO)->text().toDouble();
            double acuenta = ui->tableWidget->item(row, ACUENTA)->text().toDouble();

            ui->tableWidget->item(row, TOTAL)->setText(QString().setNum(saldo+monto, ' ', 2));
            ui->tableWidget->item(row, TOTAL_2)->setText(QString().setNum(saldo+monto-acuenta, ' ', 2));
            connect(ui->tableWidget, SIGNAL(itemChanged(QTableWidgetItem*)), this, SLOT(on_tableWidget_itemChanged(QTableWidgetItem*)));
        }
    }
}
void Cobranza::select_saldo(QDate fecha, QString persona_id)
{
    QSqlQuery query;
    QString str_query;
    str_query = "SELECT cob_per.saldo + cob_per.monto - cob_per.acuenta FROM";
    str_query += " (SELECT MAX(cob.id) AS id, cob.fecha FROM cobranza cob";
    str_query += " WHERE DATE(cob.fecha) < '"+fecha.toString("yyyy-MM-dd")+"') AS cob";
    str_query += " JOIN cobranza_has_persona cob_per ON cob.id = cob_per.cobranza_id";
    str_query += " WHERE cob_per.persona_id = "+persona_id;
    qDebug()<<str_query<<"\n";
    if(query.exec(str_query)){
        if(query.next()){
            int row = search_persona_id(persona_id);
            disconnect(ui->tableWidget, SIGNAL(itemChanged(QTableWidgetItem*)), this, SLOT(on_tableWidget_itemChanged(QTableWidgetItem*)));
            ui->tableWidget->item(row, SALDO)->setText(QString().setNum(query.value(0).toDouble(),' ',2));
            double saldo = ui->tableWidget->item(row, SALDO)->text().toDouble();
            double monto = ui->tableWidget->item(row, MONTO)->text().toDouble();
            double acuenta = ui->tableWidget->item(row, ACUENTA)->text().toDouble();

            ui->tableWidget->item(row, SALDO_MENOS_ACUENTA)->setText(QString().setNum(saldo-acuenta, ' ', 2));
            ui->tableWidget->item(row, TOTAL)->setText(QString().setNum(saldo+monto, ' ', 2));
            ui->tableWidget->item(row, TOTAL_2)->setText(QString().setNum(saldo+monto-acuenta, ' ', 2));
            connect(ui->tableWidget, SIGNAL(itemChanged(QTableWidgetItem*)), this, SLOT(on_tableWidget_itemChanged(QTableWidgetItem*)));
        }
    }
}
int Cobranza::search_persona_id(QString persona_id)
{
    for(int i=0; i<ui->tableWidget->rowCount(); i++){
        if(ui->tableWidget->item(i, ID_PERSONA)->text() == persona_id){
            return i;
        }
    }
    return -1;
}
void Cobranza::insert_cobranza(QString id, QString cobranza_id, QString persona_id, QString nombre, QString saldo, QString monto, QString acuenta)
{
    int i = search_persona_id(persona_id);
    if(i != -1)
        return;

    disconnect(ui->tableWidget, SIGNAL(itemChanged(QTableWidgetItem*)), this, SLOT(on_tableWidget_itemChanged(QTableWidgetItem*)));

    QTableWidgetItem* item_id = new QTableWidgetItem(id);
    QTableWidgetItem* item_cobranza_id = new QTableWidgetItem(cobranza_id);
    QTableWidgetItem* item_persona_id = new QTableWidgetItem(persona_id);
    QTableWidgetItem* item_nombre = new QTableWidgetItem(nombre);
    QTableWidgetItem* item_saldo = new QTableWidgetItem(QString().setNum(saldo.toDouble(), ' ', 2));
    QTableWidgetItem* item_monto = new QTableWidgetItem(QString().setNum(monto.toDouble(), ' ', 2));
    QTableWidgetItem* item_total = new QTableWidgetItem(QString().setNum(saldo.toDouble()+monto.toDouble(), ' ', 2));
    QTableWidgetItem* item_acuenta = new QTableWidgetItem(QString().setNum(acuenta.toDouble(), ' ', 2));
    QTableWidgetItem* item_s_menos_a = new QTableWidgetItem(QString().setNum(saldo.toDouble()-acuenta.toDouble(), ' ', 2));
    QTableWidgetItem* item_total_2 = new QTableWidgetItem(QString().setNum(saldo.toDouble()+monto.toDouble()-acuenta.toDouble(), ' ', 2));

    int rowCount = ui->tableWidget->rowCount();
    ui->tableWidget->setRowCount(ui->tableWidget->rowCount()+1);

    ui->tableWidget->setItem(rowCount, ID, item_id);
    ui->tableWidget->item(rowCount, ID)->setFlags(Qt::ItemIsSelectable
                                                 | Qt::ItemIsEnabled);

    ui->tableWidget->setItem(rowCount, ID_COBRANZA, item_cobranza_id);
    ui->tableWidget->item(rowCount, ID_COBRANZA)->setFlags(Qt::ItemIsSelectable
                                                 | Qt::ItemIsEnabled);

    ui->tableWidget->setItem(rowCount, ID_PERSONA, item_persona_id);
    ui->tableWidget->item(rowCount, ID_PERSONA)->setFlags(Qt::ItemIsSelectable
                                                 | Qt::ItemIsEnabled);

    ui->tableWidget->setItem(rowCount, NOMBRE, item_nombre);
    ui->tableWidget->item(rowCount, NOMBRE)->setFlags(Qt::ItemIsSelectable
                                                 | Qt::ItemIsEnabled
                                                 | Qt::ItemIsEditable);

    ui->tableWidget->setItem(rowCount, SALDO, item_saldo);
    ui->tableWidget->item(rowCount, SALDO)->setFlags(Qt::ItemIsSelectable
                                                 | Qt::ItemIsEnabled
                                                 | Qt::ItemIsEditable);

    ui->tableWidget->setItem(rowCount, MONTO, item_monto);
    ui->tableWidget->item(rowCount, MONTO)->setFlags(Qt::ItemIsSelectable
                                                 | Qt::ItemIsEnabled
                                                 | Qt::ItemIsEditable);

    ui->tableWidget->setItem(rowCount, TOTAL, item_total);
    ui->tableWidget->item(rowCount, TOTAL)->setFlags(Qt::ItemIsSelectable
                                                 | Qt::ItemIsEnabled);

    ui->tableWidget->setItem(rowCount, ACUENTA, item_acuenta);
    ui->tableWidget->item(rowCount, ACUENTA)->setFlags(Qt::ItemIsSelectable
                                                 | Qt::ItemIsEnabled
                                                 | Qt::ItemIsEditable);

    ui->tableWidget->setItem(rowCount, SALDO_MENOS_ACUENTA, item_s_menos_a);
    ui->tableWidget->item(rowCount, SALDO_MENOS_ACUENTA)->setFlags(Qt::ItemIsSelectable
                                                 | Qt::ItemIsEnabled);

    ui->tableWidget->setItem(rowCount, TOTAL_2, item_total_2);
    ui->tableWidget->item(rowCount, TOTAL_2)->setFlags(Qt::ItemIsSelectable
                                                 | Qt::ItemIsEnabled);

    connect(ui->tableWidget, SIGNAL(itemChanged(QTableWidgetItem*)), this, SLOT(on_tableWidget_itemChanged(QTableWidgetItem*)));
}
void Cobranza::on_tableWidget_itemChanged(QTableWidgetItem *item)
{
    disconnect(ui->tableWidget, SIGNAL(itemChanged(QTableWidgetItem*)), this, SLOT(on_tableWidget_itemChanged(QTableWidgetItem*)));
    if(item->column() == SALDO){
        double saldo = item->text().toDouble();
        double monto = ui->tableWidget->item(item->row(), MONTO)->text().toDouble();
        double acuenta = ui->tableWidget->item(item->row(), ACUENTA)->text().toDouble();

        ui->tableWidget->item(item->row(), SALDO_MENOS_ACUENTA)->setText(QString().setNum(saldo-acuenta, ' ', 2));
        ui->tableWidget->item(item->row(), TOTAL)->setText(QString().setNum(saldo+monto, ' ', 2));
        ui->tableWidget->item(item->row(), TOTAL_2)->setText(QString().setNum(saldo+monto-acuenta, ' ', 2));
        on_pushButton_guardar_clicked();
    }
    if(item->column() == MONTO){
        double saldo = ui->tableWidget->item(item->row(), SALDO)->text().toDouble();
        double monto = item->text().toDouble();
        double acuenta = ui->tableWidget->item(item->row(), ACUENTA)->text().toDouble();

        ui->tableWidget->item(item->row(), TOTAL)->setText(QString().setNum(saldo+monto, ' ', 2));
        ui->tableWidget->item(item->row(), TOTAL_2)->setText(QString().setNum(saldo+monto-acuenta, ' ', 2));
        on_pushButton_guardar_clicked();
    }
    if(item->column() == ACUENTA){
        double acuenta = item->text().toDouble();
        double saldo = ui->tableWidget->item(item->row(), SALDO)->text().toDouble();
        double monto = ui->tableWidget->item(item->row(), MONTO)->text().toDouble();


        ui->tableWidget->item(item->row(), SALDO_MENOS_ACUENTA)->setText(QString().setNum(saldo-acuenta, ' ', 2));
        ui->tableWidget->item(item->row(), TOTAL)->setText(QString().setNum(saldo+monto, ' ', 2));
        ui->tableWidget->item(item->row(), TOTAL_2)->setText(QString().setNum(saldo+monto-acuenta, ' ', 2));
        on_pushButton_guardar_clicked();
    }
    connect(ui->tableWidget, SIGNAL(itemChanged(QTableWidgetItem*)), this, SLOT(on_tableWidget_itemChanged(QTableWidgetItem*)));
}

void Cobranza::on_pushButton_guardar_clicked()
{
    if(!esVenta){
        AdminPass* w = new AdminPass(this);
        w->setAttribute(Qt::WA_DeleteOnClose);
        w->setWindowFlag(Qt::Dialog);
        w->setWindowModality(Qt::WindowModal);

        w->exec();

        if(!w->get_confirmado()){
            QMessageBox::critical(this, "Error", "Contraseña no válida", "Ok");
            return;
        }
    }

    if(cobranza_id.compare("") == 0){
        QSqlQuery query;
        QString str_query;
        str_query = "INSERT INTO cobranza(fecha)VALUES('"+ui->dateTimeEdit_fechaEmision->date().toString("yyyy-MM-dd")+"')";
        str_query += "&&END_QUERY&&";
        str_query += "SELECT MAX(id) FROM cobranza";
        str_query += "&&END_QUERY&&";

        SYSTEM->multiple_query(str_query);
        qDebug()<<str_query<<"\n";
        if(query.exec(str_query)){
            if(query.next()){
                cobranza_id = query.value(0).toString();
            }else{

            }
            multiple_insert_cobranzas();
        }
        if(!esVenta){
            if(!ui->checkBox_mostrarTodo->isChecked())
                mostrarTodo(false);
        }
        qDebug()<<"if"<<"\n";
    }else{
        qDebug()<<"else"<<"\n";
        multiple_insert_cobranzas();
        if(!esVenta){
            if(!ui->checkBox_mostrarTodo->isChecked())
                mostrarTodo(false);
        }
    }    
}
void Cobranza::multiple_insert_cobranzas()
{
    if(ui->tableWidget->rowCount() > 0){
        QSqlQuery query;
        QString str_query;
        str_query = "INSERT INTO cobranza_has_persona(id, cobranza_id, persona_id";
        str_query += ", nombre, saldo, monto, acuenta, orden)";
        str_query += "VALUES";
        for(int i = 0; i < ui->tableWidget->rowCount(); i++){
            if(ui->tableWidget->item(i, ID)->text().compare("") == 0)
                str_query += "(NULL";
            else
                str_query += "('" + ui->tableWidget->item(i, ID)->text() + "'";
            if(ui->tableWidget->item(i, ID_COBRANZA)->text().compare("") == 0)
                str_query += ", '" + cobranza_id + "'";
            else
                str_query += ", '" + ui->tableWidget->item(i, ID_COBRANZA)->text() + "'";
            str_query += ", '" + ui->tableWidget->item(i, ID_PERSONA)->text() + "'";
            str_query += ", '" + ui->tableWidget->item(i, NOMBRE)->text() + "'";
            str_query += ", '" + ui->tableWidget->item(i, SALDO)->text() + "'";
            str_query += ", '" + ui->tableWidget->item(i, MONTO)->text() + "'";
            str_query += ", '" + ui->tableWidget->item(i, ACUENTA)->text() + "'";
            str_query += ", '" + QString().setNum(i+1) + "'";
            str_query += "),";

        }
        str_query.remove(str_query.length()-1, 1);
        str_query += " ON DUPLICATE KEY UPDATE id = VALUES(id)";
        str_query += ", cobranza_id = VALUES(cobranza_id)";
        str_query += ", persona_id = VALUES(persona_id)";
        str_query += ", nombre = VALUES(nombre)";
        str_query += ", saldo = VALUES(saldo)";
        str_query += ", monto = VALUES(monto)";
        str_query += ", acuenta = VALUES(acuenta)";
        str_query += ", orden = VALUES(orden)";
        str_query += "&&END_QUERY&&";

        SYSTEM->multiple_query(str_query);
        qDebug()<<str_query<<"\n";
        if(query.exec(str_query)){
            select(ui->dateTimeEdit_fechaEmision->date());
        }
    }
}

void Cobranza::on_pushButton_subir_clicked()
{
    disconnect(ui->tableWidget, SIGNAL(itemChanged(QTableWidgetItem*))
               , this, SLOT(on_tableWidget_itemChanged(QTableWidgetItem*)));

    SYSTEM->table_button_up(ui->tableWidget);

    connect(ui->tableWidget, SIGNAL(itemChanged(QTableWidgetItem*))
               , this, SLOT(on_tableWidget_itemChanged(QTableWidgetItem*)));
}

void Cobranza::on_pushButton_bajar_clicked()
{
    disconnect(ui->tableWidget, SIGNAL(itemChanged(QTableWidgetItem*))
               , this, SLOT(on_tableWidget_itemChanged(QTableWidgetItem*)));

    SYSTEM->table_button_down(ui->tableWidget);

    connect(ui->tableWidget, SIGNAL(itemChanged(QTableWidgetItem*))
               , this, SLOT(on_tableWidget_itemChanged(QTableWidgetItem*)));
}

void Cobranza::on_dateTimeEdit_fechaEmision_dateTimeChanged(const QDateTime &dateTime)
{

}

void Cobranza::on_pushButton_quitar_clicked()
{
    AdminPass* w = new AdminPass(this);
    w->setAttribute(Qt::WA_DeleteOnClose);
    w->setWindowFlag(Qt::Dialog);
    w->setWindowModality(Qt::WindowModal);

    w->exec();

    if(!w->get_confirmado()){
        QMessageBox::critical(this, "Error", "Contraseña no válida", "Ok");
        return;
    }
    QTableWidgetItem* item = ui->tableWidget->currentItem();
    int row = item->row();
    if(item){
        if(ui->tableWidget->item(row, ID)->text().compare("") != 0){
            QSqlQuery query;
            QString str_query;
            str_query = "DELETE FROM cobranza_has_persona WHERE id="+ui->tableWidget->item(row, ID)->text();
            if(query.exec(str_query)){
                disconnect(ui->tableWidget, SIGNAL(itemChanged(QTableWidgetItem*))
                           , this, SLOT(on_tableWidget_itemChanged(QTableWidgetItem*)));
                SYSTEM->table_button_borrar(ui->tableWidget);
                connect(ui->tableWidget, SIGNAL(itemChanged(QTableWidgetItem*))
                           , this, SLOT(on_tableWidget_itemChanged(QTableWidgetItem*)));
            }
        }else{
            disconnect(ui->tableWidget, SIGNAL(itemChanged(QTableWidgetItem*))
                       , this, SLOT(on_tableWidget_itemChanged(QTableWidgetItem*)));
            SYSTEM->table_button_borrar(ui->tableWidget);
            connect(ui->tableWidget, SIGNAL(itemChanged(QTableWidgetItem*))
                       , this, SLOT(on_tableWidget_itemChanged(QTableWidgetItem*)));
        }
    }
}

void Cobranza::on_pushButton_imprimir_clicked()
{
    system("taskkill /F /IM Acrobat.exe /T");

    QString fileName = "ventas.pdf";
    QPrinter printer(QPrinter::HighResolution);

    printer.setOutputFormat(QPrinter::PdfFormat);
    printer.setOutputFileName(fileName);
    //printer.setResolution(524);
    printer.setPageSize(QPageSize(QPageSize::A4));

    //printer.setFullPage(true);
    printer.setPageMargins(QMarginsF(0, 0, 0, 0));

    QPainter painter;
    painter.begin(&printer);
    //painter.setPen(Qt::blue);
    QFont font("Arial", 24);
    font.setUnderline(true);
    painter.setFont(font);
    //painter.
    float posX = 450.0F;
    float posY = 450.0F;
    painter.drawText(QRectF(posX, posY, 9000.0f, 500.0f),
                     Qt::AlignCenter, "DEUDA AL "+ui->dateTimeEdit_fechaEmision->date().toString("dd-MM"));

    font.setFamily("Arial");
    font.setPointSize(20);
    font.setUnderline(false);
    painter.setFont(font);

    painter.drawText(QRectF(posX, posY += 500.0F, 9000.0f, 500.0f),
                     Qt::AlignHCenter, "---------------------------------------"
                                      "---------------------------------------"
                                      "-----------");
    posY += 150.0F;

    font.setFamily("MS Shell Dlg 2");
    font.setPointSize(10);
    font.setUnderline(false);
    font.setBold(true);
    painter.setFont(font);

    painter.drawText(QRectF(posX, posY += 200.0F, 500.0f, 200.0f),
                     Qt::AlignLeft, "ITEM");
    painter.drawRect(QRectF(posX, posY, 500.0f, 200.0f));

    font.setFamily("MS Shell Dlg 2");
    font.setPointSize(10);
    font.setUnderline(false);
    font.setBold(true);
    painter.setFont(font);

    posX+=500.0F;
    painter.drawText(QRectF(posX, posY, 3000.0f, 200.0f),
                     Qt::AlignLeft, "CLIENTE");
    painter.drawRect(QRectF(posX, posY, 3000.0f, 200.0f));


    font.setFamily("MS Shell Dlg 2");
    font.setPointSize(10);
    font.setUnderline(false);
    font.setBold(true);
    painter.setFont(font);
    painter.drawText(QRectF(posX+3000.0F, posY, 1000.0f, 200.0f),
                    Qt::AlignLeft, "SALDO");
    painter.drawRect(QRectF(posX+3000.0F, posY, 1000.0f, 200.0f));


    font.setFamily("MS Shell Dlg 2");
    font.setPointSize(10);
    font.setUnderline(false);
    font.setBold(true);
    painter.setFont(font);
    painter.drawText(QRectF(posX+4000.0F, posY, 1000.0f, 200.0f),
                    Qt::AlignLeft, "MONTO");
    painter.drawRect(QRectF(posX+4000.0F, posY, 1000.0f, 200.0f));

    font.setFamily("MS Shell Dlg 2");
    font.setPointSize(10);
    font.setUnderline(false);
    font.setBold(true);
    painter.setFont(font);
    painter.drawText(QRectF(posX+5000.0F, posY, 1000.0f, 200.0f),
                    Qt::AlignLeft, "TOTAL");
    painter.drawRect(QRectF(posX+5000.0F, posY, 1000.0f, 200.0f));

    font.setFamily("MS Shell Dlg 2");
    font.setPointSize(10);
    font.setUnderline(false);
    font.setBold(true);
    painter.setFont(font);
    painter.drawText(QRectF(posX+6000.0F, posY, 1000.0f, 200.0f),
                    Qt::AlignLeft, "ACUENTA");
    painter.drawRect(QRectF(posX+6000.0F, posY, 1000.0f, 200.0f));

    font.setFamily("MS Shell Dlg 2");
    font.setPointSize(10);
    font.setUnderline(false);
    font.setBold(true);
    painter.setFont(font);
    painter.drawText(QRectF(posX+7000.0F, posY, 1000.0f, 200.0f),
                    Qt::AlignLeft, "TOTAL_2");
    painter.drawRect(QRectF(posX+7000.0F, posY, 1000.0f, 200.0f));

    QVector<QString> montos;
    double suma_total_2 = 0.0, suma_monto=0.0;
    for(int i=0; i<ui->tableWidget->rowCount(); i++){        
        QString saldo = QString().setNum(ui->tableWidget->item(i, SALDO_MENOS_ACUENTA)->text().toDouble(), ' ', 2);
        QString monto = QString().setNum(ui->tableWidget->item(i, MONTO)->text().toDouble(), ' ', 2);

        double d_saldo = saldo.toDouble(), d_monto = monto.toDouble();
        if(d_saldo == 0.0 && d_monto == 0.0)
            continue;
        QString nombre = ui->tableWidget->item(i, NOMBRE)->text();
        QString total = QString().setNum(ui->tableWidget->item(i, TOTAL)->text().toDouble(), ' ', 2);
        QString acuenta = QString().setNum(ui->tableWidget->item(i, ACUENTA)->text().toDouble(), ' ', 2);
        QString total_2 = QString().setNum(ui->tableWidget->item(i, TOTAL_2)->text().toDouble(), ' ', 2);

        double d_total_2 = total_2.toDouble();
        suma_monto += d_monto;
        suma_total_2 += d_total_2;
        montos.push_back(monto);

        font.setFamily("MS Shell Dlg 2");
        font.setPointSize(10);
        font.setUnderline(false);
        font.setBold(false);
        painter.setFont(font);
        posX=450.0F;
        painter.drawText(QRectF(posX, posY += 200.0F, 500.0f, 200.0f),
                         Qt::AlignLeft, QString().setNum(i+1));
        painter.drawRect(QRectF(posX, posY, 500.0f, 200.0f));
        posX+=500.0f;
        font.setFamily("MS Shell Dlg 2");
        font.setPointSize(10);
        font.setUnderline(false);
        font.setBold(false);
        painter.setFont(font);
        painter.drawText(QRectF(posX, posY, 3000.0f, 200.0f),
                         Qt::AlignLeft, nombre);
        painter.drawRect(QRectF(posX, posY, 3000.0f, 200.0f));

        font.setFamily("MS Shell Dlg 2");
        font.setPointSize(10);
        font.setUnderline(false);
        font.setBold(false);
        painter.setFont(font);

        painter.drawText(QRectF(posX+3000.0F, posY, 1000.0f, 200.0f),
                         Qt::AlignLeft, saldo);
        painter.drawRect(QRectF(posX+3000.0F, posY, 1000.0f, 200.0f));


        font.setFamily("MS Shell Dlg 2");
        font.setPointSize(10);
        font.setUnderline(false);
        font.setBold(false);
        painter.setFont(font);
        painter.drawText(QRectF(posX+4000.0F, posY, 1000.0f, 200.0f),
                        Qt::AlignRight, monto);
        painter.drawRect(QRectF(posX+4000.0F, posY, 1000.0f, 200.0f));


        font.setFamily("MS Shell Dlg 2");
        font.setPointSize(10);
        font.setUnderline(false);
        font.setBold(false);
        painter.setFont(font);
        painter.drawText(QRectF(posX+5000.0F, posY, 1000.0f, 200.0f),
                        Qt::AlignRight, total);
        painter.drawRect(QRectF(posX+5000.0F, posY, 1000.0f, 200.0f));

        font.setFamily("MS Shell Dlg 2");
        font.setPointSize(10);
        font.setUnderline(false);
        font.setBold(false);
        painter.setFont(font);
        painter.drawText(QRectF(posX+6000.0F, posY, 1000.0f, 200.0f),
                        Qt::AlignRight, acuenta);
        painter.drawRect(QRectF(posX+6000.0F, posY, 1000.0f, 200.0f));

        font.setFamily("MS Shell Dlg 2");
        font.setPointSize(10);
        font.setUnderline(false);
        font.setBold(false);
        painter.setFont(font);
        painter.drawText(QRectF(posX+7000.0F, posY, 1000.0f, 200.0f),
                        Qt::AlignRight, total_2);
        painter.drawRect(QRectF(posX+7000.0F, posY, 1000.0f, 200.0f));
    }
    posY += 200.0F;
    font.setFamily("MS Shell Dlg 2");
    font.setPointSize(10);
    font.setUnderline(false);
    font.setBold(false);
    painter.setFont(font);
    painter.drawText(QRectF(posX+4000.0F, posY, 1000.0f, 200.0f),
                    Qt::AlignRight, QString().setNum(suma_monto, ' ', 2));
    painter.drawRect(QRectF(posX+4000.0F, posY, 1000.0f, 200.0f));

    font.setFamily("MS Shell Dlg 2");
    font.setPointSize(10);
    font.setUnderline(false);
    font.setBold(false);
    painter.setFont(font);
    painter.drawText(QRectF(posX+7000.0F, posY, 1000.0f, 200.0f),
                    Qt::AlignRight, QString().setNum(suma_total_2, ' ', 2));
    painter.drawRect(QRectF(posX+7000.0F, posY, 1000.0f, 200.0f));

    painter.end();

    QString app_dir = QCoreApplication::applicationDirPath();

    QString cmp_release = app_dir.mid(app_dir.length()-8, 9);
    QString str_rel = "";
    //qDebug() << cmp_release << "\n";
    if(cmp_release.compare("/release") == 0){
        str_rel = "/release";
        //qDebug() << str_rel << "\n";
    }

    app_dir = app_dir.mid(0, app_dir.length() - str_rel.length());
    app_dir.replace("/","\\");
    app_dir = "\"" + app_dir + "\\" + fileName + "\"";

    //QString command = "\"C:\\Program Files\\SumatraPDF\\SumatraPDF.exe\" -print-to-default -silent " + app_dir;

    QString command = "\"C:\\Program Files\\Adobe\\Acrobat DC\\Acrobat\\Acrobat.exe\""
                      //" /h /s /o /p " + app_dir;
                    + QString(" ") + app_dir;

    qDebug() << command << "\n";
    QProcess::startDetached(command.toStdString().c_str());
/*
    {
        QString app_dir = QCoreApplication::applicationDirPath();

        QString cmp_release = app_dir.mid(app_dir.length()-8, 9);
        QString str_rel = "";
        //qDebug() << cmp_release << "\n";
        if(cmp_release.compare("/release") == 0){
            str_rel = "/release";
            //qDebug() << str_rel << "\n";
        }

        app_dir = app_dir.mid(0, app_dir.length() - str_rel.length());
        //app_dir = "\""+ app_dir + "\"/chp.exe cmd /c ";
        command = app_dir + command;
    }*/

    //QProcess::execute(command);
}
void Cobranza::mostrarTodo(bool flag)
{
    if(flag == false){
        int i = 0;
        while(i < ui->tableWidget->rowCount()){
            double saldo = ui->tableWidget->item(i, 1)->text().toDouble();
            double monto = ui->tableWidget->item(i, 2)->text().toDouble();
            if(saldo == 0.0 && monto == 0.0)
                ui->tableWidget->removeRow(i);
            else
                ++i;
        }
    }
}
void Cobranza::on_checkBox_mostrarTodo_stateChanged(int arg1)
{
    if(arg1 == Qt::Checked){
        if(esVenta){

        }else{
            esVenta = true;
            on_pushButton_guardar_clicked();
            esVenta = false;


        }

    }else{
        if(esVenta){

        }else{
            esVenta = true;
            on_pushButton_guardar_clicked();
            esVenta = false;

            mostrarTodo(false);
        }
    }
}
