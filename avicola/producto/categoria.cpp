#include "categoria.h"
#include "ui_categoria.h"

Categoria::Categoria(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Categoria)
{
    ui->setupUi(this);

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
    QRegExp regExp_ruc(str_regExp_ruc);

    qDebug()<<str_regExp_ruc<<"\n";*/

    is_eliminar = false;
    //select_all();

    //ui->lineEdit_nombre->setValidator(new QRegExpValidator(regExp_ruc));

    //ui->pushButton_eliminar->hide();
    ui->lineEdit_nombre->setFocus();
    //ui->pushButton_guardar->setDisabled(true);
    //ui->pushButton_eliminar->setDisabled(true);
    //ui->comboBox_buscar->hide();
    //ui->label_buscar->hide();
    //ui->pushButton_nuevo->hide();
}

Categoria::~Categoria()
{
    qDebug()<<"delete categoria"<<"\n";
    delete ui;
}
void Categoria::setCategoria(QString nombre, int x, int y)
{
    current_categoria = nombre;
    qDebug()<<current_categoria<<"\n";
    //ui->lineEdit_nombre->setText(nombre);
    val_x = x;
    val_y = y;
}

void Categoria::closeEvent(QCloseEvent *event)
{
    emit closing();
    event->accept();
}

void Categoria::on_pushButton_guardar_clicked()
{
    int ret = QMessageBox::warning(this, "Advertencia", "¿Esta seguro de guardar?", "Si", "Cancelar");
    switch(ret){
    case 0:{
        QString nombre = ui->lineEdit_nombre->text();
        int x = val_x;
        int y = val_y;

        QString str_query = "";
        QSqlQuery query;
        if(current_categoria.compare("____") == 0){
            str_query  = "INSERT INTO categoria(item_nombre, x, y)VALUES(";
            str_query += "'"+ui->lineEdit_nombre->text()+"'";
            str_query += ", '"+QString().setNum(x)+"'";
            str_query += ", '"+QString().setNum(y)+"'";
            str_query += ")";
        }else{
            str_query  = "UPDATE categoria SET";
            str_query += " item_nombre = '"+ui->lineEdit_nombre->text()+"'";
            str_query += ", x = '"+QString().setNum(x)+"'";
            str_query += ", y = '"+QString().setNum(y)+"'";
            str_query += " WHERE item_nombre = '"+current_categoria+"'";
        }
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

void Categoria::on_pushButton_salir_clicked()
{
    this->close();
}

void Categoria::on_pushButton_eliminar_clicked()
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
        str_query += "UPDATE categoria";
        str_query += " SET estado_item_nombre = 'Inactivo'";
        str_query += " WHERE item_nombre = '"+current_categoria+"'";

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
void Categoria::on_pushButton_buscarNombre_clicked()
{
    if(ui->lineEdit_nombre->text().compare("") == 0) {
        QMessageBox::warning(this, "Advertencia", "Escriba nombre", "Ya");
        return;
    }
    //pos = 0;

    QString arg1 = ui->lineEdit_nombre->text().simplified();

    QString str_query;
    str_query += "SELECT cat.item_nombre";
    str_query += " FROM categoria cat";
    str_query += " WHERE cat.item_nombre LIKE '%" + arg1 + "%'";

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
void Categoria::on_completer_buscarNombre_activated(const QString& arg1)
{
    QString item_nombre = arg1;

    QString str_query;
    str_query += "SELECT cat.item_nombre";
    str_query += ", x, y";
    str_query += " FROM categoria cat";
    str_query += " WHERE cat.item_nombre = '" + item_nombre + "'";

    QSqlQuery query;
    qDebug() << str_query << "\n";

    if(query.exec(str_query)) {
        if(query.next()) {
            QString categoria_item_nombre = query.value(0).toString();
            int x = query.value(1).toInt();
            int y = query.value(2).toInt();

            ui->lineEdit_nombre->setText(categoria_item_nombre);
            val_x = x;
            val_y = y;
        }
    }else{
        QMessageBox::critical(this, "Error", "No se pudo realizar dicha acción", "Ok");
    }
}
