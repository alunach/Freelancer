#include "persona.h"
#include "ui_persona.h"

const QString Persona::str_transportista = "Transportista";
const QString Persona::str_proveedor = "Proveedor";
const QString Persona::str_clienteDNI = "Cliente_DNI";
const QString Persona::str_clienteRUC = "Cliente_RUC";
const QString Persona::str_empleado = "Empleado";
const QString Persona::str_almacenero = "Almacenero";

Persona::Persona(QWidget *parent) :
    WidgetEvents(parent),
    ui(new Ui::Persona)
{
    ui->setupUi(this);

    ui->lineEdit_id->hide();

    hasSunatReniec = false;

    pos = 0;
    size_query = 10;

    QRegularExpression regExp_ruc("[0-9]{11,11}");
    ui->lineEdit_cod->setValidator(new QRegularExpressionValidator(regExp_ruc));

    QString str_query;
    str_query = "(SELECT IFNULL(MAX(t.cod), 0) + 1 FROM (SELECT IFNULL(CAST(cod AS DECIMAL(11, 0)), 0) AS cod FROM persona";
    str_query += " WHERE LENGTH(cod) <> 8 AND LENGTH(cod) <> 11 AND cod <> '') AS t";
    str_query += " ORDER BY t.cod";
    str_query += ")";
    str_query += " UNION ALL";
    str_query += " (SELECT nombre FROM item";
    str_query += " WHERE grupo_nombre = 'Estado')";

    QSqlQuery query;
    qDebug() << str_query << "\n";
    if(query.exec(str_query)){
        query.next();
        QString cod = query.value(0).toString();
        ui->lineEdit_cod->setText(cod);
        while(query.next()){
            QString nombre = query.value(0).toString();

            ui->comboBox_estado->addItem(nombre);
        }
    }else{
        QMessageBox::critical(this, "Error", "No se pudo realizar dicha acción", "Ok");
    }



    this->installEventFilter(this);
    ui->lineEdit_nombre->installEventFilter(this);
}

Persona::~Persona()
{
    qDebug()<<"delete persona";
    delete ui;
}

void Persona::setTipoPersona(QString transaccion, QString tipo)
{
    this->str_transaccion_item = transaccion;
    this->str_tipo_item = tipo;

    ui->pushButton_buscarNombre->click();
    //ui->lineEdit_nombre->completer()->complete();
}

void Persona::on_pushButton_mostrarContrasenia_clicked()
{
    int echoMode = ui->lineEdit_usuarioContrasenia->echoMode();

    if(echoMode == QLineEdit::Normal) {
        ui->lineEdit_usuarioContrasenia->setEchoMode(QLineEdit::Password);
    } else {
        ui->lineEdit_usuarioContrasenia->setEchoMode(QLineEdit::Normal);
    }
}

void Persona::on_pushButton_guardar_clicked()
{
    int ret = QMessageBox::warning(this, "Advertencia", "¿Esta seguro de los cambios?", "Si", "No");

    switch(ret) {
    case 0: {
        if(ui->comboBox_estado->currentText().compare("") == 0) {
            QMessageBox::warning(this, "Advertencia", "Ingrese estado.", "Ya");
            return;
        }
        QSqlQuery query;

        QString str_query = "SELECT per.id, u.id FROM persona per";
        str_query += " LEFT JOIN persona_has_usuario per_h_u ON per_h_u.persona_id = per.id";
        str_query += " LEFT JOIN usuario u ON per_h_u.usuario_id = u.id";
        str_query += " WHERE per.cod = '" + ui->lineEdit_cod->text() + "'";

        QString persona_id, usuario_id;

        bool isModificar = false;
        qDebug()<<str_query;
        if(query.exec(str_query)){
            if(query.next()){
                int ret = QMessageBox::warning(this, "Advertencia", "Esta modificando el colaborador."
                                                          "\n¿Desea modificar de todos modos?", "No, paso", "Modificar");

                switch(ret){
                case 0:{

                    return;
                }break;
                case 1:{
                    AdminPass* w = new AdminPass(this);
                    w->setAttribute(Qt::WA_DeleteOnClose);
                    w->setWindowFlag(Qt::Dialog);
                    w->setWindowModality(Qt::WindowModal);

                    w->exec();

                    if(!w->get_confirmado()){
                        QMessageBox::critical(this, "Error", "Contraseña no válida", "Ok");
                        return;
                    }
                    persona_id = query.value(0).toString();                   
                    usuario_id = query.value(1).toString();
                    if(usuario_id.compare("0") == 0){
                        usuario_id = "(SELECT IFNULL(MAX(t.id), 0) + 1 FROM usuario AS t)";
                    }

                    isModificar = true;
                }break;
                }


            }else{
                persona_id = "(SELECT IFNULL(MAX(t.id), 0) + 1 FROM persona AS t)";
                usuario_id = "(SELECT IFNULL(MAX(t.id), 0) + 1 FROM usuario AS t)";
            }
        }

        QString usuarioNombre = SYSTEM->replace_quotes(ui->lineEdit_usuarioNombre->text().simplified());
        QString usuarioContrasenia = SYSTEM->replace_quotes(ui->lineEdit_usuarioContrasenia->text().simplified());
        str_query = "INSERT INTO usuario(id, nombre, pass)VALUES(";
        str_query += "" + usuario_id + "";
        str_query += ", '" + usuarioNombre + "'";
        str_query += ", '" + usuarioContrasenia + "')";
        str_query += " ON DUPLICATE KEY UPDATE";
        str_query += " id = VALUES(id)";
        str_query += ", nombre = VALUES(nombre)";
        str_query += ", pass = VALUES(pass)";
        str_query += "&&END_QUERY&&";

        QString codigo = SYSTEM->replace_quotes(ui->lineEdit_cod->text().simplified());
        QString nombre = SYSTEM->replace_quotes(ui->lineEdit_nombre->text().simplified());
        QString nombreCorto = SYSTEM->replace_quotes(ui->lineEdit_nombreCorto->text().simplified());
        QString fechaNacimiento = ui->dateEdit_fechaNacimiento->date().toString("yyyy-MM-dd");
        QString telefono = SYSTEM->replace_quotes(ui->lineEdit_telefono->text().simplified());
        QString celular = SYSTEM->replace_quotes(ui->lineEdit_celular->text().simplified());
        QString direccion = SYSTEM->replace_quotes(ui->lineEdit_direccion->text().simplified());

        str_query += "INSERT INTO persona(id, cod, nombre, nombre_corto";
        str_query += ", fecha_nacimiento, telefono, celular";
        str_query += ", estado_item_nombre, tipo_item_nombre, direccion)";
        str_query += "VALUES(";
        str_query += "" + persona_id + "";
        str_query += ", '" + codigo + "'";
        str_query += ", '" + nombre + "'";
        str_query += ", '" + nombreCorto + "'";
        str_query += ", '" + fechaNacimiento + "'";
        str_query += ", '" + telefono + "'";
        str_query += ", '" + celular + "'";
        str_query += ", '" + ui->comboBox_estado->currentText() + "'";
        str_query += ", '" + str_tipo_item + "'";
        str_query += ", '" + direccion + "')";
        str_query += " ON DUPLICATE KEY UPDATE";
        str_query += " id = VALUES(id)";
        str_query += ", cod = VALUES(cod)";
        str_query += ", nombre = VALUES(nombre)";
        str_query += ", nombre_corto = VALUES(nombre_corto)";
        str_query += ", fecha_nacimiento = VALUES(fecha_nacimiento)";
        str_query += ", nombre = VALUES(nombre)";
        str_query += ", telefono = VALUES(telefono)";
        str_query += ", celular = VALUES(celular)";
        str_query += ", estado_item_nombre = VALUES(estado_item_nombre)";
        str_query += ", tipo_item_nombre = VALUES(tipo_item_nombre)";
        str_query += ", direccion = VALUES(direccion)";
        str_query += "&&END_QUERY&&";

        if(isModificar == false){
            persona_id = "(SELECT IFNULL(MAX(t.id), 0) FROM persona AS t)";
            usuario_id = "(SELECT IFNULL(MAX(t.id), 0) FROM usuario AS t)";
        }else{
            str_query += "DELETE FROM persona_has_usuario WHERE persona_id = "+persona_id;
            str_query += "&&END_QUERY&&";
            if(usuario_id.compare("(SELECT IFNULL(MAX(t.id), 0) + 1 FROM usuario AS t)") == 0){
                usuario_id = "(SELECT IFNULL(MAX(t.id), 0) FROM usuario AS t)";
            }
        }
        str_query += "INSERT INTO persona_has_usuario(persona_id, usuario_id)VALUES(";

        str_query += ""+persona_id+", "+usuario_id+")";
        str_query += "&&END_QUERY&&";

        SYSTEM->multiple_query(str_query);

        if(!SYSTEM->start_transaction()){
            return;
        }

        qDebug() << str_query;

        if(query.exec(str_query)) {
            if(SYSTEM->commit()){
                qDebug()<<"commit";
            }
            QMessageBox::information(this, "Informacion", "Se realizo la operacion con éxito.", "Aceptar");
        }else{
            if(SYSTEM->rollback()){
                qDebug()<<"rollback";
            }
            QMessageBox::critical(this, "Error", "No se pudo realizar dicha acción", "Ok");
        }
    }break;
    case 1: {

    }break;
    }
}

void Persona::on_pushButton_eliminar_clicked()
{
    int ret = QMessageBox::warning(this, "Advertencia", "¿Esta completamente seguro de eliminar el registro?", "Si", "No");

    switch(ret) {
    case 0: {
        AdminPass* w = new AdminPass(this);
        w->setAttribute(Qt::WA_DeleteOnClose);
        w->setWindowFlag(Qt::Dialog);
        w->setWindowModality(Qt::WindowModal);

        w->exec();

        if(!w->get_confirmado()){
            QMessageBox::critical(this, "Error", "Contraseña no válida", "Ok");
            return;
        }

        QString str_query;

        QString usuario = ui->lineEdit_usuarioNombre->text();
        str_query += "DELETE FROM usuario";
        str_query += " WHERE nombre = '" + usuario + "'";
        str_query += "&&END_QUERY&&";
        QString cod = ui->lineEdit_cod->text();
        str_query += "UPDATE persona SET estado_item_nombre = 'Inactivo'";
        str_query += " WHERE cod = '" + cod + "'";
        str_query += "&&END_QUERY&&";

        SYSTEM->multiple_query(str_query);

        if(!SYSTEM->start_transaction()){
            return;
        }

        QSqlQuery query;
        qDebug() << str_query << "\n";
        if(query.exec(str_query)) {
            if(SYSTEM->commit()){
                qDebug()<<"commit";
            }
            QMessageBox::information(this, "Informacion", "Se realizo la operacion con éxito.", "Aceptar");
        }else{
            if(SYSTEM->rollback()){
                qDebug()<<"rollback";
            }
            QMessageBox::critical(this, "Error", "No se pudo realizar dicha acción", "Ok");
        }
    }break;
    case 1: {

    }break;
    }
}

void Persona::on_pushButton_salir_clicked()
{
    this->close();
}

void Persona::on_lineEdit_codigo_textChanged(const QString &arg1)
{
    if(arg1.length() == 8 || arg1.length() == 11) {
        if(!hasSunatReniec) {
            QLabel* label_captcha = new QLabel(this);

            QLineEdit* lineEdit_captcha = new QLineEdit(this);


            QTableWidget* tableWidget_establecimientos = new QTableWidget(this);


            sunat_consultaRUC.set_data(label_captcha, ui->lineEdit_cod
                                       , lineEdit_captcha, ui->lineEdit_nombre, 0, 0
                                       , ui->lineEdit_direccion, 0, 0
                                       , tableWidget_establecimientos);

            label_captcha->hide();
            lineEdit_captcha->hide();
            tableWidget_establecimientos->hide();

            reniec_consultDNI.set_data(label_captcha, ui->lineEdit_cod
                                       , lineEdit_captcha, ui->lineEdit_nombre
                                       , ui->lineEdit_direccion);

            hasSunatReniec = true;

            disconnect(ui->lineEdit_cod, SIGNAL(textChanged(QString))
                       , this, SLOT(on_lineEdit_codigo_textChanged(QString)));
            ui->lineEdit_cod->setText("");
            ui->lineEdit_cod->setText(arg1);
            connect(ui->lineEdit_cod, SIGNAL(textChanged(QString))
                       , this, SLOT(on_lineEdit_codigo_textChanged(QString)));
        }
    }
}

void Persona::on_lineEdit_nombre_textChanged(const QString &arg1)
{
    QString split_arg1 = arg1;
    QStringList list = split_arg1.split(";;;;;", Qt::SkipEmptyParts);
    QString nombre;
    if(list.size() == 2) {
        nombre = list[0].trimmed();
        disconnect(ui->lineEdit_nombre, SIGNAL(textChanged(QString))
                   , this, SLOT(on_lineEdit_nombre_textChanged(QString)));
        ui->lineEdit_nombre->setText(nombre);
        connect(ui->lineEdit_nombre, SIGNAL(textChanged(QString))
                       , this, SLOT(on_lineEdit_nombre_textChanged(QString)));
    }
}

void Persona::on_pushButton_buscarCodigo_clicked()
{
    QString arg1 = ui->lineEdit_cod->text();

    if(arg1.length() == 8 || arg1.length() == 11) {

    }else{

    }

    QString str_query;
    str_query += "SELECT per.id, per.nombre, per.nombre_corto";
    str_query += ", per.fecha_nacimiento, per.telefono, per.celular";
    str_query += ", per.estado_item_nombre, u.nombre, u.pass";
    str_query += ", per.direccion";
    str_query += " FROM persona per";
    str_query += " LEFT JOIN persona_has_usuario per_h_u ON per.id = per_h_u.persona_id";
    str_query += " LEFT JOIN usuario u ON per_h_u.usuario_id = u.id";
    str_query += " WHERE per.cod = '" + ui->lineEdit_cod->text() + "'";

    QSqlQuery query;
    qDebug()<<str_query;
    if(query.exec(str_query)) {
        if(query.next()) {
            QString id = query.value(0).toString();
            QString nombre = query.value(1).toString();
            QString nombre_corto = query.value(2).toString();
            QString fecha_nacimiento = query.value(3).toString();
            QString telefono = query.value(4).toString();
            QString celular = query.value(5).toString();
            QString estado = query.value(6).toString();
            QString usuario = query.value(7).toString();
            QString pass = query.value(8).toString();
            QString direccion = query.value(9).toString();

            ui->lineEdit_id->setText(id);
            ui->lineEdit_cod->setText(arg1);
            ui->lineEdit_nombre->setText(nombre);
            ui->lineEdit_nombreCorto->setText(nombre_corto);
            ui->dateEdit_fechaNacimiento->setDate(QDate::fromString(fecha_nacimiento));
            ui->lineEdit_telefono->setText(telefono);
            ui->lineEdit_celular->setText(celular);
            ui->comboBox_estado->setCurrentText(estado);
            ui->lineEdit_usuarioNombre->setText(usuario);
            ui->lineEdit_usuarioContrasenia->setText(pass);
            ui->lineEdit_direccion->setText(direccion);
        }
    }else{
        QMessageBox::critical(this, "Error", "No se pudo realizar dicha acción", "Ok");
    }
}

void Persona::on_pushButton_buscarNombre_clicked()
{
    /*
    if(ui->lineEdit_nombre->text().compare("") == 0) {
        QMessageBox::warning(this, "Advertencia", "Escriba nombre", "Ya");
        return;
    }*/
    ui->lineEdit_nombre->clear();
    pos = 0;

    QString arg1 = ui->lineEdit_nombre->text().simplified();

    QString str_query;
    str_query += "SELECT per.cod, per.nombre";
    str_query += " FROM persona per";
    str_query += " LEFT JOIN persona_has_usuario per_h_u ON per.id = per_h_u.persona_id";
    str_query += " LEFT JOIN usuario u ON per_h_u.usuario_id = u.id";
    str_query += " WHERE per.tipo_item_nombre = '" + str_tipo_item + "'";
    str_query += " AND per.nombre LIKE '%" + arg1 + "%'";
    str_query += " ORDER BY per.nombre";
    //str_query += " LIMIT " + QString().setNum(pos) + ", " + QString().setNum(size_query);

    QSqlQuery query;
    qDebug() << str_query << "\n";

    if(query.exec(str_query)) {
        QStringList list;
        while(query.next()) {
            QString cod = query.value(0).toString();
            QString nombre = query.value(1).toString();

            list << nombre + " ;;;;; " + cod;

            pos++;
        }
        //model->setStringList(list);
        QCompleter* c = new QCompleter(list);
        c->setCaseSensitivity(Qt::CaseInsensitive);
        c->setCompletionMode(QCompleter::PopupCompletion);
        c->setModelSorting(QCompleter::QCompleter::CaseInsensitivelySortedModel);
        c->setFilterMode(Qt::MatchContains);

        connect(c, SIGNAL(activated(QString)), this, SLOT(on_completer_buscarNombre_activated(QString)));
        //c->popup()->installEventFilter(this);

        ui->lineEdit_nombre->setCompleter(c);
        c->complete();
    }else{
        QMessageBox::critical(this, "Error", "No se pudo realizar dicha acción", "Ok");
    }
}

void Persona::on_completer_buscarNombre_activated(const QString& arg1)
{
    QString split_arg1 = arg1;
    QStringList list = split_arg1.split(";;;;;", Qt::SkipEmptyParts);
    QString cod;
    if(list.size() > 1) {
        cod = list[1].trimmed();
    }
    QString str_query;
    str_query += "SELECT per.id, per.nombre, per.nombre_corto";
    str_query += ", per.fecha_nacimiento, per.telefono, per.celular";
    str_query += ", per.estado_item_nombre, u.nombre, u.pass";
    str_query += ", per.direccion";
    str_query += " FROM persona per";
    str_query += " LEFT JOIN persona_has_usuario per_h_u ON per.id = per_h_u.persona_id";
    str_query += " LEFT JOIN usuario u ON per_h_u.usuario_id = u.id";
    str_query += " WHERE per.cod = '" + cod + "'";

    QSqlQuery query;
    qDebug() << str_query << "\n";

    if(query.exec(str_query)) {
        if(query.next()) {
            QString id = query.value(0).toString();
            QString nombre = query.value(1).toString();
            QString nombre_corto = query.value(2).toString();
            QDate fecha_nacimiento = query.value(3).toDate();
            QString telefono = query.value(4).toString();
            QString celular = query.value(5).toString();
            QString estado = query.value(6).toString();
            QString usuario = query.value(7).toString();
            QString pass = query.value(8).toString();
            QString direccion = query.value(9).toString();

            ui->lineEdit_id->setText(id);
            ui->lineEdit_cod->setText(cod);
            ui->lineEdit_nombre->setText(nombre);
            ui->lineEdit_nombreCorto->setText(nombre_corto);
            ui->dateEdit_fechaNacimiento->setDate(fecha_nacimiento);
            ui->lineEdit_telefono->setText(telefono);
            ui->lineEdit_celular->setText(celular);
            ui->comboBox_estado->setCurrentText(estado);
            ui->lineEdit_usuarioNombre->setText(usuario);
            ui->lineEdit_usuarioContrasenia->setText(pass);
            ui->lineEdit_direccion->setText(direccion);
        }
    }else{
        QMessageBox::critical(this, "Error", "No se pudo realizar dicha acción", "Ok");
    }
}

bool Persona::eventFilter(QObject *watched, QEvent *event)
{
    if(watched == this) {
        return false;
    }
    if(watched == ui->lineEdit_nombre) {
        if(event->type() == QEvent::KeyPress){
            QKeyEvent *KeyEvent = (QKeyEvent*)event;
            switch(KeyEvent->key())
            {
            case Qt::Key_Down:{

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
