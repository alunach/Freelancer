#include "productocomprobante.h"
#include "ui_productocomprobante.h"

ProductoComprobante::ProductoComprobante(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::ProductoComprobante)
{
    ui->setupUi(this);

    ui->label_codigo->hide();
    ui->label_codigoCheck->hide();
    ui->comboBox_codigo->hide();
    ui->horizontalSpacer_codigo->changeSize(0,0);
    ui->horizontalSpacer_codigo2->changeSize(0,0);
    ui->label_unidad->hide();
    ui->label_unidadCheck->hide();
    ui->comboBox_unidad->hide();
    ui->horizontalSpacer_unidad->changeSize(0,0);
    ui->horizontalSpacer_unidad2->changeSize(0,0);
    QRegExp regExp_codigo("[a-zA-Z0-9]{11,11}");
    ui->comboBox_codigo->setValidator(new QRegExpValidator(regExp_codigo));
    QRegExp regExp_marca("[a-zA-Z0-9 ]{145,145}");
    ui->comboBox_marca->setValidator(new QRegExpValidator(regExp_marca));

    QString str_query = "SELECT fam.nombre FROM familia fam";
    str_query += " WHERE fam.estado_item_nombre = 'Activo'";
    str_query += " ORDER BY fam.nombre";
    QSqlQuery query;
    qDebug()<<str_query<<endl;

    if(query.exec(str_query)){
        while(query.next()){
            ui->comboBox_marca->addItem(query.value(0).toString());
        }
        ui->comboBox_marca->model()->sort(0, Qt::AscendingOrder);
    }
    str_query = "SELECT prod.codigo FROM producto prod";
    str_query += " WHERE prod.estado_item_nombre = 'Activo'";
    str_query += " ORDER BY prod.codigo";
    qDebug()<<str_query<<endl;
    if(query.exec(str_query)){
        while(query.next()){
            ui->comboBox_codigo->addItem(query.value(0).toString());
        }
        ui->comboBox_codigo->model()->sort(0, Qt::AscendingOrder);
        ui->comboBox_codigo->setCurrentText("");
    }
    str_query = "SELECT unid.nombre FROM unidad unid";
    str_query += " WHERE unid.estado_item_nombre = 'Activo'";
    str_query += " ORDER BY unid.nombre";
    qDebug()<<str_query<<endl;
    if(query.exec(str_query)){
        while(query.next()){
            ui->comboBox_unidad->addItem(query.value(0).toString());
        }
        ui->comboBox_unidad->model()->sort(0, Qt::AscendingOrder);
        ui->comboBox_unidad->setCurrentText("");
    }
}
ProductoComprobante::~ProductoComprobante()
{
    delete ui;
}
void ProductoComprobante::setDatos(const QString& id, const QString& codigo, const QString& unidad, const QString& marca, const QString &nombre, const QString &descripcion)
{
    this->id = id;
    if(codigo.compare("") == 0)
        ui->comboBox_codigo->setCurrentText(id);
    else
        ui->comboBox_codigo->setCurrentText(codigo);
    ui->comboBox_unidad->setCurrentText(unidad);
    ui->comboBox_marca->setCurrentText(marca);
    ui->textEdit_nombre->setText(nombre);
    ui->textEdit_descripcion->setText(descripcion);

}
QString ProductoComprobante::getCodigo() const
{
    QString codigo = ui->comboBox_codigo->currentText();
    codigo = codigo.simplified();
    return codigo;
}
QString ProductoComprobante::getUnidad() const
{
    QString unidad = ui->comboBox_unidad->currentText();
    unidad = unidad.simplified();
    return unidad;
}
QString ProductoComprobante::getMarca() const
{
    QString marca = ui->comboBox_marca->currentText();
    marca = marca.simplified();
    return marca;
}
QString ProductoComprobante::getNombre() const
{
    ui->textEdit_nombre->setText(ui->textEdit_nombre->toPlainText()
                                 .replace("\n", " ")
                                 .simplified());
    QTextCursor tc = ui->textEdit_nombre->textCursor();
    int length = ui->textEdit_nombre->toPlainText().length();
    int position = 65;
    int sizeLine = position + 8;
    tc.setPosition(position);
    while(position < length) {
        /*if((position+sizeLine) > length)
            tc.movePosition(QTextCursor::WordRight);
        else*/
            tc.movePosition(QTextCursor::WordLeft);
        position = tc.position();
        tc.insertText("\n");
        ++position;
        ++length;

        tc.setPosition(position += sizeLine);
    }

    QString nombre = ui->textEdit_nombre->toPlainText().replace("\n", "<br>");
    return nombre;
}

QString ProductoComprobante::getDescripcion() const
{
    ui->textEdit_descripcion->setText(ui->textEdit_descripcion->toPlainText()
                                 .replace("\n", " ")
                                 .simplified());
    QTextCursor tc = ui->textEdit_descripcion->textCursor();
    int length = ui->textEdit_descripcion->toPlainText().length();
    int position = 60;
    int sizeLine = position + 13;
    tc.setPosition(position);

    while(position < length) {
        /*if((position+sizeLine) > length)
            tc.movePosition(QTextCursor::WordRight);
        else*/
            tc.movePosition(QTextCursor::WordLeft);
        position = tc.position();
        tc.insertText("\n");
        ++position;
        ++length;

        tc.setPosition(position += sizeLine);
    }

    QString descripcion = ui->textEdit_descripcion->toPlainText().replace("\n", "<br>");

    return descripcion;
}
void ProductoComprobante::closeEvent(QCloseEvent *event)
{    

    emit closing();
    event->accept();
}

void ProductoComprobante::on_textEdit_nombre_textChanged()
{
    disconnect(ui->textEdit_nombre, SIGNAL(textChanged()), this, SLOT(on_textEdit_nombre_textChanged()));
    int position = ui->textEdit_nombre->textCursor().position();
    ui->textEdit_nombre->setText(ui->textEdit_nombre->toPlainText().toUpper().mid(0, 200));
    QTextCursor tc = ui->textEdit_nombre->textCursor();
    tc.setPosition(position);
    ui->textEdit_nombre->setTextCursor(tc);
    connect(ui->textEdit_nombre, SIGNAL(textChanged()), this, SLOT(on_textEdit_nombre_textChanged()));
}

void ProductoComprobante::on_textEdit_descripcion_textChanged()
{
    disconnect(ui->textEdit_descripcion, SIGNAL(textChanged()), this, SLOT(on_textEdit_descripcion_textChanged()));
    int position = ui->textEdit_descripcion->textCursor().position();
    ui->textEdit_descripcion->setText(ui->textEdit_descripcion->toPlainText().toUpper().mid(0, 500));
    QTextCursor tc = ui->textEdit_descripcion->textCursor();
    tc.setPosition(position);
    ui->textEdit_descripcion->setTextCursor(tc);
    connect(ui->textEdit_descripcion, SIGNAL(textChanged()), this, SLOT(on_textEdit_descripcion_textChanged()));
}

void ProductoComprobante::on_pushButton_add_marca_clicked()
{
    /*
    QMessageBox msgBox(this);
    msgBox.setIcon(QMessageBox::Warning);
    QFont font;
    font.setFamily("MS Shell Dlg 2");
    font.setBold(false);
    font.setPointSize(11);
    msgBox.setFont(font);
    QPushButton* bt_guardar = new QPushButton("Eliminar(Enter) en "+ui->comboBox_marca->currentText());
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
        QString str_query = "INSERT INTO familia(nombre, estado_item_nombre)VALUES(";
        str_query += "'"+ui->comboBox_marca->currentText()+"', 'Activo')";
        QSqlQuery query;
        qDebug()<<str_query<<endl;

        if(query.exec(str_query)){
            ui->comboBox_marca->addItem(ui->comboBox_marca->currentText());
            ui->comboBox_marca->model()->sort(0, Qt::AscendingOrder);
        }
    }break;
    case 1:{

        return;
    }break;
    }*/

}

void ProductoComprobante::on_pushButton_minus_marca_clicked()
{
    /*
    QMessageBox msgBox(this);
    msgBox.setIcon(QMessageBox::Warning);
    QFont font;
    font.setFamily("MS Shell Dlg 2");
    font.setBold(false);
    font.setPointSize(11);
    msgBox.setFont(font);
    QPushButton* bt_guardar = new QPushButton("Eliminar(Enter) en "+ui->comboBox_marca->currentText());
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
        QString str_query = "DELETE FROM familia";
        str_query += " WHERE nombre = '"+ui->comboBox_marca->currentText()+"'";
        QSqlQuery query;
        qDebug()<<str_query<<endl;

        if(query.exec(str_query)){
            ui->comboBox_marca->removeItem(ui->comboBox_marca->findText(ui->comboBox_marca->currentText()));
        }
    }break;
    case 1:{

        return;
    }break;
    }*/
}

void ProductoComprobante::on_comboBox_codigo_currentTextChanged(const QString &arg1)
{
    //int position = ui->comboBox_codigo->lineEdit()->cursorPosition();
    disconnect(ui->comboBox_codigo, SIGNAL(currentTextChanged(QString)), this, SLOT(on_comboBox_codigo_currentTextChanged(QString)));
    ui->comboBox_codigo->setCurrentText(arg1.toUpper());
    ui->comboBox_codigo->lineEdit()->setCursorPosition(arg1.length());

    QString str_query;
    str_query += "SELECT prod.id, prod.codigo, unid.nombre, prod.descripcion, prod.nombre, fam.nombre";
    str_query += " FROM producto prod";
    str_query += " JOIN unidad unid ON unid.id = prod.unidad_id";
    str_query += " JOIN familia fam ON fam.id = prod.familia_id";
    str_query += " WHERE prod.operacion_item_nombre = 'Venta'";
    str_query += " AND prod.codigo = '" + arg1 + "'";
    str_query += " AND prod.estado_item_nombre = 'Activo'";
    str_query += " LIMIT 1";

    QSqlQuery query;
    qDebug() << str_query << Qt::endl;

    if(query.exec(str_query)) {
        if(query.size() == 0){
            connect(ui->comboBox_codigo, SIGNAL(currentTextChanged(QString)), this, SLOT(on_comboBox_codigo_currentTextChanged(QString)));
            return;
        }
        while(query.next()) {
            QString id = query.value(0).toString();
            QString codigo = query.value(1).toString();
            QString unidad = query.value(2).toString();
            QString descripcion = query.value(3).toString();
            QString nombre = query.value(4).toString();
            QString marca = query.value(5).toString();

            this->id = id;
            ui->comboBox_marca->setCurrentText(marca);
            ui->comboBox_unidad->setCurrentText(unidad);
            ui->textEdit_nombre->setText(nombre);
            ui->textEdit_descripcion->setText(descripcion);
        }
    }else{
        QMessageBox::critical(this, "Error", "No se pudo realizar dicha acción", "Ok");
    }

    connect(ui->comboBox_codigo, SIGNAL(currentTextChanged(QString)), this, SLOT(on_comboBox_codigo_currentTextChanged(QString)));

    if(ui->comboBox_codigo->findText(arg1) == -1){
        ui->label_codigoCheck->setPixmap(QPixmap::fromImage(QImage(":/new/Iconos/check.jpg")));
    }else{
        ui->label_codigoCheck->setPixmap(QPixmap::fromImage(QImage(":/new/Iconos/uncheck.png")));
    }
}


void ProductoComprobante::on_comboBox_unidad_currentTextChanged(const QString &arg1)
{
    disconnect(ui->comboBox_unidad, SIGNAL(currentTextChanged(QString)), this, SLOT(on_comboBox_unidad_currentTextChanged(QString)));
    ui->comboBox_unidad->setCurrentText(arg1.toUpper());
    ui->comboBox_unidad->lineEdit()->setCursorPosition(arg1.length());
    connect(ui->comboBox_unidad, SIGNAL(currentTextChanged(QString)), this, SLOT(on_comboBox_unidad_currentTextChanged(QString)));

    if(ui->comboBox_unidad->findText(arg1) == -1){
        ui->label_unidadCheck->setPixmap(QPixmap::fromImage(QImage(":/new/Iconos/check.jpg")));
    }else{
        ui->label_unidadCheck->setPixmap(QPixmap::fromImage(QImage(":/new/Iconos/uncheck.png")));
    }
}

void ProductoComprobante::on_comboBox_marca_currentTextChanged(const QString &arg1)
{
    disconnect(ui->comboBox_marca, SIGNAL(currentTextChanged(QString)), this, SLOT(on_comboBox_marca_currentTextChanged(QString)));
    ui->comboBox_marca->setCurrentText(arg1.toUpper());
    ui->comboBox_marca->lineEdit()->setCursorPosition(arg1.length());
    connect(ui->comboBox_marca, SIGNAL(currentTextChanged(QString)), this, SLOT(on_comboBox_marca_currentTextChanged(QString)));

    if(ui->comboBox_marca->findText(arg1) == -1){
        ui->label_marcaCheck->setPixmap(QPixmap::fromImage(QImage(":/new/Iconos/check.jpg")));
    }else{
        ui->label_marcaCheck->setPixmap(QPixmap::fromImage(QImage(":/new/Iconos/uncheck.png")));
    }
}

void ProductoComprobante::on_pushButton_guardar_clicked()
{
    QString nombre = ui->textEdit_nombre->toPlainText();
    if(nombre.length() < 5){
        close();
        return;
    }
    // ////////////////////// DATA
    QString codigo = ui->comboBox_codigo->currentText();
    codigo = codigo.trimmed();
    if(codigo.length() == 0){
        codigo = id;
        ui->comboBox_codigo->setCurrentText(codigo);
    }else{
        codigo = codigo.replace("'", "\\\\'");
    }
    qDebug()<<"Código: "<<codigo;
    QString unidad = ui->comboBox_unidad->currentText();
    unidad.trimmed();
    if(unidad.compare("") == 0){
        unidad = "NO ESP.";
        ui->comboBox_unidad->setCurrentText(unidad);
    }else
        unidad = unidad.replace("'", "\\\\'");
    qDebug()<<"Unidad: "<<unidad;
    QString marca = ui->comboBox_marca->currentText();
    marca.trimmed();
    if(marca.compare("") == 0){
        marca = "NO ESP.";
        ui->comboBox_marca->setCurrentText(marca);
    }else
        marca = marca.replace("'", "\\\\'");

    qDebug()<<"Marca: "<<marca;

    nombre.trimmed();
    if(nombre.compare("") == 0){
        nombre = "NO ESP.";
        ui->textEdit_nombre->setText(nombre);
    }else
        nombre = nombre.replace("'", "\\\\'");
    qDebug()<<"Nombre: "<<nombre;
    QString descripcion = ui->textEdit_descripcion->toPlainText();
    descripcion.trimmed();
    if(descripcion.compare("") == 0){
        descripcion = "NO ESP.";
        ui->textEdit_descripcion->setText(descripcion);
    }else
        descripcion = descripcion.replace("'", "\\\\'");
    qDebug()<<"Descripción: "<<descripcion;

    // /////////////////// SELECTS
    QString str_query = "SELECT id FROM familia";
    str_query += " WHERE nombre = '"+marca+"'";
    str_query += " AND estado_item_nombre = 'Activo'";
    QSqlQuery query;
    QString familiaID;
    qDebug()<<str_query;
    if(query.exec(str_query)){
        query.next();
        familiaID = query.value(0).toString();
    }
    if(familiaID.compare("") == 0){
        str_query = "INSERT INTO familia(nombre, operacion_item_nombre, estado_item_nombre)VALUES(";
        str_query += "'"+marca+"'";
        str_query += ", 'Venta'";
        str_query += ", 'Activo')";
        str_query += "&&END_QUERY&&";
        str_query += "SELECT MAX(id) FROM familia";
        str_query += "&&END_QUERY&&";

        SYSTEM->multiple_query(str_query);
        qDebug()<<str_query;

        if(query.exec(str_query)){
            query.next();
            familiaID = query.value(0).toString();
        }
    }
    str_query = "SELECT id FROM unidad";
    str_query += " WHERE nombre = '"+unidad+"'";
    str_query += " AND estado_item_nombre = 'Activo'";
    QString unidadID;
    qDebug()<<str_query;
    if(query.exec(str_query)){
        query.next();
        unidadID = query.value(0).toString();
    }
    if(unidadID.compare("") == 0){
        str_query = "INSERT INTO unidad(nombre, estado_item_nombre)VALUES(";
        str_query += "'"+unidad+"'";
        str_query += ", 'Activo')";
        str_query += "&&END_QUERY&&";
        str_query += "SELECT MAX(id) FROM unidad";
        str_query += "&&END_QUERY&&";

        SYSTEM->multiple_query(str_query);
        qDebug()<<str_query;

        if(query.exec(str_query)){
            query.next();
            unidadID = query.value(0).toString();
        }
    }
    if(ui->comboBox_codigo->findText(ui->comboBox_codigo->currentText()) == -1){
        str_query = "INSERT INTO producto(codigo, nombre, descripcion, unidad_id, familia_id"
                    ", operacion_item_nombre, estado_item_nombre)VALUES(";
        if(codigo.length() == 0){
            str_query += "NULL";
        }else{
            str_query += "'"+codigo+"'";
        }

        str_query += ", '"+nombre+"'";
        str_query += ", '"+descripcion+"'";
        str_query += ", '"+unidadID+"'";
        str_query += ", '"+familiaID+"'";
        str_query += ", 'Venta'";
        str_query += ", 'Activo')";
        str_query += "&&END_QUERY&&";
        str_query += "SELECT MAX(id) FROM producto";
        str_query += "&&END_QUERY&&";

        SYSTEM->multiple_query(str_query);
        qDebug()<<str_query;

        if(query.exec(str_query)){
            query.next();
            QString temp_id = query.value(0).toString();
            str_query = "UPDATE producto SET";
            str_query += " codigo = '"+temp_id+"'";
            str_query += " WHERE id = "+temp_id;

            qDebug()<<str_query;

            if(query.exec(str_query)){
                id = temp_id;
                codigo = id;
                ui->comboBox_codigo->setCurrentText(codigo);
            }
        }
        /*
        if(id.length() == 0){
            if(familiaID.length() != 0 && unidadID.length() != 0){

            }
        }else{
            if(familiaID.length() != 0 && unidadID.length() != 0){

            }
        }*/


    }else{
        str_query = "SELECT COUNT(*) FROM comprobante_has_producto WHERE producto_id="+id;
        qDebug()<<str_query;
        int count = 0;
        if(query.exec(str_query)){
            if(query.next()){
                count = query.value(0).toInt();
            }

        }
        if(count == 0){
            str_query = "UPDATE producto SET";
            str_query += " codigo = '"+codigo+"'";
            str_query += ", nombre = '"+nombre+"'";
            str_query += ", descripcion = '"+descripcion+"'";
            str_query += ", unidad_id = '"+unidadID+"'";
            str_query += ", familia_id = '"+familiaID+"'";
            str_query += ", operacion_item_nombre = 'Venta'";
            str_query += ", estado_item_nombre = 'Activo'";
            str_query += " WHERE id = "+id;
        }else{
            str_query = "UPDATE producto SET";
            str_query += " descripcion = '"+descripcion+"'";
            str_query += " WHERE id = "+id;
        }

        qDebug()<<str_query;

        if(query.exec(str_query)){

        }
    }
    close();
}
