#include "producto.h"
#include "ui_producto.h"

const QString Producto::str_insumo = "Insumo";
const QString Producto::str_producto = "Producto";

Producto::Producto(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Producto)
{
    ui->setupUi(this);
    is_eliminar = false;
    ui->pushButton_buscarNombre->hide();
    /*
    QString str_regExp_ruc = "[a-zA-Z "+QString(char(160))
            +QString(QChar(130))
            +QString(QChar(161))
            +QString(QChar(162))
            +QString(QChar(163))
            +QString(QChar(181))
            +QString(QChar(144))
            +QString(QChar(214))
            +QString(QChar(224))
            +QString(QChar(233))
            +"]{0,45}";
    QRegExp regExp_ruc(str_regExp_ruc);*/

    //qDebug()<<str_regExp_ruc<<"\n";


    //ui->lineEdit_nombre->setValidator(new QRegExpValidator(regExp_ruc));

    //ui->pushButton_guardar->setDisabled(true);
    //ui->pushButton_eliminar->setDisabled(true);
    //ui->comboBox_buscar->hide();
    //ui->label_buscar->hide();
    //ui->pushButton_eliminar->hide();
}

Producto::~Producto()
{
    qDebug()<<"delete producto"<<"\n";
    delete ui;
}

void Producto::setTipoProducto(QString transaccion, QString tipo)
{
    this->str_transaccion_item = transaccion;
    this->str_tipo_item = tipo;

    setWindowTitle(tipo);

    ui->label_titulo->setText(tipo);
}

void Producto::set_categoria(QString categoria, QString producto)
{
    this->categoria = categoria;
    this->current_producto = producto;
    ui->lineEdit_categoria->setText(categoria);
    ui->label_titulo->setText(str_tipo_item + " - " + producto);

    ui->lineEdit_categoria->setReadOnly(true);
}

void Producto::closeEvent(QCloseEvent *event)
{
    emit closing();
    event->accept();
}

void Producto::on_pushButton_eliminar_clicked()
{
    int ret = QMessageBox::warning(this, "Advertencia", "¿Esta seguro de eliminar?", "Si", "Cancelar");
    switch(ret){
    case 0:{
        AdminPass* ap = new AdminPass(this);
        //ap->setAttribute(Qt::WA_DeleteOnClose);
        ap->exec();
        bool confirmado = ap->get_confirmado();

        if(!confirmado){
            return;
        }
        delete ap;

        is_eliminar = true;

        //QString nombre = ui->lineEdit_nombre->text();

        QString str_query = "";
        QSqlQuery query;
        str_query += "UPDATE producto";
        str_query += " SET estado_item_nombre = 'Suspendido'";
        str_query += " WHERE item_nombre = '"+current_producto+"'";

        qDebug()<<str_query<<"\n";
        if(query.exec(str_query)){
            QMessageBox::information(this, "Info", "Se elimino.", "ok");
            //select_all();
        }else{
            QMessageBox::warning(this, "Advertencia", "Ingrese correctamente los datos.", "ok");
        }

        this->close();
    }break;
    case 1:{

    }break;
    }
}

void Producto::on_pushButton_guardar_clicked()
{
    int ret = QMessageBox::warning(this, "Advertencia", "¿Esta seguro de guardar?", "Si", "Cancelar");
    switch(ret){
    case 0:{
        QString categoria = ui->lineEdit_categoria->text();
        QString nombre = ui->lineEdit_nombre->text();
        int x = val_x;
        int y = val_y;
        QString descripcion = ui->lineEdit_descripcion->text();
        QString str_query = "";
        QSqlQuery query;
        str_query += "INSERT INTO producto(item_nombre, tipo_item_nombre";
        str_query += ", categoria_item_nombre, marca_item_nombre, unidad_item_nombre, x, y";
        str_query += ", descripcion)";
        str_query += "VALUES(";
        str_query += "'"+nombre+"'";
        str_query += ", '"+str_tipo_item+"'";
        str_query += ", '"+categoria+"'";
        str_query += ", 'General'";
        str_query += ", 'KG'";
        str_query += ", "+QString().setNum(x)+"";
        str_query += ", "+QString().setNum(y)+"";
        str_query += ", '"+descripcion+"'";
        str_query += ")";
        str_query += "&&END_QUERY&&";

        SYSTEM->multiple_query(str_query);
        qDebug()<<str_query<<"\n";
        if(query.exec(str_query)){
            QMessageBox::information(this, "Info", "Se guardo.", "ok");
            this->close();
        }else{
            QMessageBox::warning(this, "Advertencia", "Ingrese correctamente los datos.", "ok");
        }

    }break;
    case 1:{

    }break;
    }
}

void Producto::on_pushButton_salir_clicked()
{
    this->close();
}

void Producto::on_pushButton_buscarNombre_clicked()
{
    if(ui->lineEdit_nombre->text().compare("") == 0) {
        QMessageBox::warning(this, "Advertencia", "Escriba nombre", "Ya");
        return;
    }
    //pos = 0;

    QString arg1 = ui->lineEdit_nombre->text().simplified();

    QString str_query;
    str_query += "SELECT prod.item_nombre";
    str_query += " FROM producto prod";
    str_query += " WHERE prod.tipo_item_nombre = '" + str_tipo_item + "'";
    str_query += " AND prod.item_nombre LIKE '%" + arg1 + "%'";
    //str_query += " ORDER BY prod.item_nombre";
    //str_query += " LIMIT " + QString().setNum(pos) + ", " + QString().setNum(size_query);

    QSqlQuery query;
    qDebug() << str_query << "\n";

    if(query.exec(str_query)) {
        QStringList list;
        while(query.next()) {
            QString item_nombre = query.value(0).toString();

            list << item_nombre;

            //pos++;
        }
        //model->setStringList(list);
        QCompleter* c = new QCompleter(list);
        c->setCaseSensitivity(Qt::CaseInsensitive);
        c->setCompletionMode(QCompleter::UnfilteredPopupCompletion);
        c->setModelSorting(QCompleter::UnsortedModel);
        c->setFilterMode(Qt::MatchContains);

        connect(c, SIGNAL(activated(QString)), this, SLOT(on_completer_buscarNombre_activated(QString)));
        c->popup()->installEventFilter(this);

        ui->lineEdit_nombre->setCompleter(c);
        c->complete();
    }else{
        QMessageBox::critical(this, "Error", "No se pudo realizar dicha acción", "Ok");
    }
}

void Producto::on_completer_buscarNombre_activated(const QString& arg1)
{
    QString item_nombre = arg1;

    QString str_query;
    str_query += "SELECT prod.familia_item_nombre, prod.item_nombre, prod.descripcion";
    str_query += ", x, y";
    str_query += " FROM producto prod";
    str_query += " WHERE prod.item_nombre = '" + item_nombre + "'";

    QSqlQuery query;
    qDebug() << str_query << "\n";

    if(query.exec(str_query)) {
        if(query.next()) {
            QString categoria_item_nombre = query.value(0).toString();
            QString item_nombre = query.value(1).toString();
            QString descripcion = query.value(2).toString();
            int x = query.value(3).toInt();
            int y = query.value(4).toInt();

            ui->lineEdit_categoria->setText(categoria_item_nombre);
            ui->lineEdit_nombre->setText(item_nombre);
            ui->lineEdit_descripcion->setText(descripcion);
            val_x = x;
            val_y = y;
        }
    }else{
        QMessageBox::critical(this, "Error", "No se pudo realizar dicha acción", "Ok");
    }
}
