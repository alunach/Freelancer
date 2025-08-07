#include "configgeneral.h"
#include "ui_configgeneral.h"

ConfigGeneral::ConfigGeneral(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::ConfigGeneral)
{
    ui->setupUi(this);

    afterShow = false;

    firstShow = false;

    this->installEventFilter(this);
    ui->comboBox_categoria->installEventFilter(this);
}

ConfigGeneral::~ConfigGeneral()
{
    delete ui;
}

void ConfigGeneral::setFondoTapiz(QString fondoTapiz)
{
    this->fondoTapiz = fondoTapiz;
}

QString ConfigGeneral::getClave()
{
    return ui->lineEdit_clave->text();
}

int ConfigGeneral::getCategoriaFilas()
{
    return ui->spinBox_categoria_filas->value();
}

int ConfigGeneral::getCategoriaColumnas()
{
    return ui->spinBox_categoria_columnas->value();
}

int ConfigGeneral::getProductoFilas()
{
    return ui->spinBox_producto_filas->value();
}

int ConfigGeneral::getProductoColumnas()
{
    return ui->spinBox_producto_columnas->value();
}

QString ConfigGeneral::getFondoTapiz()
{
    return fondoTapiz;
}

void ConfigGeneral::clean_categorias()
{
    for(int i = 0; i < 99; i++){
        for(int j = 0; j < 99; j++){
            SYSTEM->remove(ui->gridLayout_categorias, i, j, true);
        }
    }
}
void ConfigGeneral::clean_productos()
{
    for(int i = 0; i < 99; i++){
        for(int j = 0; j < 99; j++){
            SYSTEM->remove(ui->gridLayout_productos, i, j, true);
        }
    }
}
void ConfigGeneral::select_categorias()
{
    QSqlQuery query;
    QString str_query = "";
    str_query += "SELECT item_nombre, x, y";
    str_query += ", font , color, background_color";
    str_query += " FROM categoria";

    if(query.exec(str_query)){
        QString categorita = ui->comboBox_categoria->currentText();
        ui->comboBox_categoria->clear();

        while(query.next()){
            QString nombre = query.value(0).toString();
            int x = query.value(1).toInt() - 1;
            int y = query.value(2).toInt() - 1;
            QString str_font = query.value(3).toString();
            QFont font;
            font.fromString(str_font);
            QString color = query.value(4).toString();
            QString background_color = query.value(5).toString();

            int val_x = ui->spinBox_categoria_filas->value();
            int val_y = ui->spinBox_categoria_columnas->value();

            if (x < val_x && x >= 0 && y < val_y && y >= 0){
                ui->comboBox_categoria->addItem(nombre);

                SYSTEM->set_toolButton_css(ui->gridLayout_categorias, nombre
                                           , x, y, font
                                           , color, background_color);

                //QToolButton* tb = (QToolButton*)ui->gridLayout_familias->itemAtPosition(x, y)->widget();

            }


            //delete tb->menu()->actions()[3];
        }

        ui->comboBox_categoria->setCurrentText(categorita);
    }
}
void ConfigGeneral::select_productos(QString categoria)
{
    QSqlQuery query;
    QString str_query = "";
    str_query += "SELECT producto.item_nombre, producto.x, producto.y";
    str_query += ", producto.font , producto.color, producto.background_color";
    str_query += ", producto.descripcion";
    str_query += " FROM producto";
    str_query += " JOIN categoria ON categoria.item_nombre = producto.categoria_item_nombre";
    str_query += " WHERE categoria.item_nombre = '"+categoria+"'";
    str_query += " AND producto.estado_item_nombre = 'Activo'";

    if(query.exec(str_query)){
        ui->comboBox_producto->clear();

        while(query.next()){
            QString nombre = query.value(0).toString();
            int x = query.value(1).toInt() - 1;
            int y = query.value(2).toInt() - 1;
            QString str_font = query.value(3).toString();
            QFont font;
            font.fromString(str_font);
            QString color = query.value(4).toString();
            QString background_color = query.value(5).toString();
            QString descripcion = query.value(6).toString();

            int val_x = ui->spinBox_producto_filas->value();
            int val_y = ui->spinBox_producto_columnas->value();

            if(x < val_x && x >= 0 && y < val_y && y >= 0) {
                ui->comboBox_producto->addItem(nombre);

                SYSTEM->set_toolButton_css(ui->gridLayout_productos, nombre
                                           , x, y, font
                                           , color, background_color);


                //QToolButton* tb = (QToolButton*)ui->gridLayout_productos->itemAtPosition(x, y)->widget();
                //if(tb){
                    //disconnect(tb, SIGNAL(triggered(QAction*)), this, SLOT(on_producto_nuevoAct_triggered(QAction*)));
                //}
            }
        }

        if(ui->comboBox_producto->count() > 0){

        }else{
            ui->comboBox_producto->clear();
            ui->comboBox_producto->clearEditText();
        }
    }
}

void ConfigGeneral::on_categoria_closing()
{
    Categoria* w = (Categoria*) sender();
    /*
    if(w->isEliminar()) {

    }*/

    qDebug()<<"categoria_closing"<<"\n";
    disconnect(ui->spinBox_categoria_filas, SIGNAL(valueChanged(int))
               , this, SLOT(on_spinBox_categoria_filas_valueChanged()));
    ui->spinBox_categoria_filas->setValue(ui->spinBox_categoria_filas->value()+1);
    connect(ui->spinBox_categoria_filas, SIGNAL(valueChanged(int))
               , this, SLOT(on_spinBox_categoria_filas_valueChanged()));
    ui->spinBox_categoria_filas->setValue(ui->spinBox_categoria_filas->value()-1);
    select_categorias();
}
void ConfigGeneral::on_producto_closing()
{
    Producto* w = (Producto*) sender();
    if(w->isEliminar()){

    }

    disconnect(ui->spinBox_producto_filas, SIGNAL(valueChanged(int))
               , this, SLOT(on_spinBox_producto_filas_valueChanged()));
    ui->spinBox_producto_filas->setValue(ui->spinBox_producto_filas->value()+1);
    connect(ui->spinBox_producto_filas, SIGNAL(valueChanged(int))
               , this, SLOT(on_spinBox_producto_filas_valueChanged()));
    ui->spinBox_producto_filas->setValue(ui->spinBox_producto_filas->value()-1);
    select_productos(ui->comboBox_categoria->currentText());
}
void ConfigGeneral::on_categoria_fontAct_triggered(QAction* act)
{
    if(act->text().compare("&Fuente") == 0){
        bool ok;
        QFont font = QFontDialog::getFont(
                      &ok, QFont("MS Shell Dlg 2", 8, -1, false), this);
        if (ok) {
            QToolButton* tButton = (QToolButton*)sender();
            tButton->setFont(font);

            QString str_query = "";
            QSqlQuery query;
            str_query += "UPDATE categoria";
            str_query += " SET font = '" + font.toString() + "'";
            str_query += " WHERE item_nombre = '" + tButton->text() + "'";

            qDebug()<<str_query<<"\n";
            if(query.exec(str_query)){
                qDebug()<<"query ok"<<"\n";
            }
        } else {

        }
    }
}
void ConfigGeneral::on_categoria_colorAct_triggered(QAction* act)
{
    if(act->text().compare("&Color") == 0){
        QColor color = QColorDialog::getColor(Qt::black, this, "Pick Color");

        QToolButton* tButton = (QToolButton*)sender();

        QString bg_color = SYSTEM->extract_background_color(tButton->styleSheet());
        QString str_color = color.name();

        QString ss = "QToolButton{ color: "+str_color+"; background-color: "+bg_color+"; }";
        tButton->setStyleSheet(ss);

        QString str_query = "";
        QSqlQuery query;
        str_query += "UPDATE categoria";
        str_query += " SET color = '" + color.name() + "'";
        str_query += " WHERE item_nombre = '" + tButton->text() + "'";

        qDebug()<<str_query<<"\n";
        if(query.exec(str_query)){
            qDebug()<<"query ok"<<"\n";
        }
    }
}
void ConfigGeneral::on_categoria_color_de_fondo_Act_triggered(QAction* act)
{
    if(act->text().compare("&Color de Fondo") == 0){
        QColor color = QColorDialog::getColor(Qt::black, this, "Pick Color");

        QToolButton* tButton = (QToolButton*)sender();

        QString bg_color = color.name();
        QString str_color = SYSTEM->extract_color(tButton->styleSheet());

        QString ss = "QToolButton{ color: "+str_color+"; background-color: "+bg_color+"; }";
        tButton->setStyleSheet(ss);

        QString str_query = "";
        QSqlQuery query;
        str_query += "UPDATE categoria";
        str_query += " SET background_color = '" + color.name() + "'";
        str_query += " WHERE item_nombre = '" + tButton->text() + "'";

        qDebug()<<str_query<<"\n";
        if(query.exec(str_query)){
            qDebug()<<"query ok"<<"\n";
        }
    }
}

void ConfigGeneral::on_categoria_categoriaAct_triggered(QAction* act)
{
    if(act->text().compare("&Categoria") == 0){
        QToolButton* tb = (QToolButton*)sender();
        QString nombre;
        if(tb->text().compare("____") != 0){
            nombre = tb->text();
        }

        /*
        AdminPass* ap = new AdminPass(this);
        //ap->setAttribute(Qt::WA_DeleteOnClose);
        ap->exec();
        bool confirmado = ap->get_confirmado();

        if(!confirmado){
            return;
        }*/

        Categoria* cat = new Categoria(this);
        cat->setWindowFlag(Qt::Dialog);
        cat->setAttribute(Qt::WA_DeleteOnClose);
        cat->setWindowModality(Qt::WindowModal);                

        int x = 0;
        int y = 0;
        for(int i = 0; i < ui->gridLayout_categorias->rowCount(); i++){
            bool flag = false;
            for(int j = 0; j < ui->gridLayout_categorias->columnCount(); j++){
                if(ui->gridLayout_categorias->itemAtPosition(i, j)->widget() == tb){
                    x = i+1;
                    y = j+1;
                    flag = true;
                    break;
                }
            }
            if(flag)break;
        }
        cat->setCategoria(tb->text(), x, y);

        connect(cat, SIGNAL(closing()), this, SLOT(on_categoria_closing()));

        cat->show();
    }
}

void ConfigGeneral::on_producto_fontAct_triggered(QAction* act)
{
    if(act->text().compare("&Fuente") == 0){
        bool ok;
        QFont font = QFontDialog::getFont(
                      &ok, QFont("MS Shell Dlg 2", 8, -1, false), this);
        if (ok) {
            QToolButton* tButton = (QToolButton*)sender();
            tButton->setFont(font);

            QString str_query = "";
            QSqlQuery query;
            str_query += "UPDATE producto";
            str_query += " SET font = '" + font.toString() + "'";
            str_query += " WHERE item_nombre = '" + tButton->text() + "'";

            qDebug()<<str_query<<"\n";
            if(query.exec(str_query)){
                qDebug()<<"query ok"<<"\n";
            }
        } else {

        }
    }
}
void ConfigGeneral::on_producto_colorAct_triggered(QAction* act)
{
    if(act->text().compare("&Color") == 0){
        QColor color = QColorDialog::getColor(Qt::black, this, "Pick Color");

        QToolButton* tButton = (QToolButton*)sender();

        QString bg_color = SYSTEM->extract_background_color(tButton->styleSheet());
        QString str_color = color.name();

        QString ss = "QToolButton{ color: "+str_color+"; background-color: "+bg_color+"; }";
        tButton->setStyleSheet(ss);

        QString str_query = "";
        QSqlQuery query;
        str_query += "UPDATE producto";
        str_query += " SET color = '" + color.name() + "'";
        str_query += " WHERE item_nombre = '" + tButton->text() + "'";

        qDebug()<<str_query<<"\n";
        if(query.exec(str_query)){
            qDebug()<<"query ok"<<"\n";
        }
    }
}
void ConfigGeneral::on_producto_color_de_fondo_Act_triggered(QAction* act)
{
    if(act->text().compare("&Color de Fondo") == 0){
        QColor color = QColorDialog::getColor(Qt::black, this, "Pick Color");

        QToolButton* tButton = (QToolButton*)sender();

        QString bg_color = color.name();
        QString str_color = SYSTEM->extract_color(tButton->styleSheet());

        QString ss = "QToolButton{ color: "+str_color+"; background-color: "+bg_color+"; }";
        tButton->setStyleSheet(ss);

        QString str_query = "";
        QSqlQuery query;
        str_query += "UPDATE producto";
        str_query += " SET background_color = '" + color.name() + "'";
        str_query += " WHERE item_nombre = '" + tButton->text() + "'";

        qDebug()<<str_query<<"\n";
        if(query.exec(str_query)){
            qDebug()<<"query ok"<<"\n";
        }
    }
}
void ConfigGeneral::on_producto_insumoAct_triggered(QAction* act)
{
    if(act->text().compare("&Insumo") == 0){
        /*
        AdminPass* ap = new AdminPass(this);
        //ap->setAttribute(Qt::WA_DeleteOnClose);
        ap->exec();
        bool confirmado = ap->get_confirmado();

        if(!confirmado){
            return;
        }
        delete ap;*/

        Producto* producto = new Producto(this);
        producto->setWindowFlag(Qt::Dialog);
        producto->setAttribute(Qt::WA_DeleteOnClose);
        producto->setWindowModality(Qt::WindowModal);

        QToolButton* tb = (QToolButton*)sender();

        int x = 0;
        int y = 0;
        for(int i = 0; i < ui->gridLayout_productos->rowCount(); i++){
            bool flag = false;
            for(int j = 0; j < ui->gridLayout_productos->columnCount(); j++){
                if(ui->gridLayout_productos->itemAtPosition(i, j)->widget() == tb){
                    x = i+1;
                    y = j+1;
                    flag = true;
                    break;
                }
            }
            if(flag)break;
        }
        producto->setTipoProducto("", Producto::str_insumo);
        producto->set_categoria(ui->comboBox_categoria->currentText(), tb->text());
        producto->setPos(x, y);
        //producto->modo_ingresar(ui->comboBox_familia->currentText(), x, y);

        //plato->set_familia_(ui->comboBox_familia->currentText());

        connect(producto, SIGNAL(closing()), this, SLOT(on_producto_closing()));

        producto->show();
    }

}
void ConfigGeneral::on_producto_productoAct_triggered(QAction* act)
{
    if(act->text().compare("&Producto") == 0){
        /*
        AdminPass* ap = new AdminPass(this);
        //ap->setAttribute(Qt::WA_DeleteOnClose);
        ap->exec();
        bool confirmado = ap->get_confirmado();

        if(!confirmado){
            return;
        }
        delete ap;*/

        Producto* producto = new Producto(this);
        producto->setWindowFlag(Qt::Dialog);
        producto->setAttribute(Qt::WA_DeleteOnClose);
        producto->setWindowModality(Qt::WindowModal);

        QToolButton* tb = (QToolButton*)sender();

        int x = 0;
        int y = 0;
        for(int i = 0; i < ui->gridLayout_productos->rowCount(); i++){
            bool flag = false;
            for(int j = 0; j < ui->gridLayout_productos->columnCount(); j++){
                if(ui->gridLayout_productos->itemAtPosition(i, j)->widget() == tb){
                    x = i+1;
                    y = j+1;
                    flag = true;
                    break;
                }
            }
            if(flag)break;
        }
        producto->setTipoProducto("", Producto::str_producto);
        producto->set_categoria(ui->comboBox_categoria->currentText(), tb->text());
        producto->setPos(x, y);
        //producto->modo_ingresar(ui->comboBox_familia->currentText(), x, y);

        //plato->set_familia_(ui->comboBox_familia->currentText());

        connect(producto, SIGNAL(closing()), this, SLOT(on_producto_closing()));

        producto->show();
    }

}

void ConfigGeneral::on_comboBox_categoria_activated(const QString &arg1)
{
    disconnect(ui->spinBox_producto_filas, SIGNAL(valueChanged(int))
               , this, SLOT(on_spinBox_producto_filas_valueChanged()));
    ui->spinBox_producto_filas->setValue(ui->spinBox_producto_filas->value()+1);
    connect(ui->spinBox_producto_filas, SIGNAL(valueChanged(int))
               , this, SLOT(on_spinBox_producto_filas_valueChanged()));
    ui->spinBox_producto_filas->setValue(ui->spinBox_producto_filas->value()-1);
    select_productos(arg1);
}

void ConfigGeneral::on_comboBox_producto_activated(const QString &arg1)
{
    QString str_query = "";
    QSqlQuery query;
    str_query += "SELECT precio, descripcion FROM producto";
    str_query += " WHERE item_nombre = '"+arg1+"'";
    if(query.exec(str_query)){
        if(query.next()){

        }
    }

}
void ConfigGeneral::on_spinBox_categoria_filas_valueChanged(int arg1)
{
    clean_categorias();

    int x = arg1;
    int y = ui->spinBox_categoria_columnas->value();
    for(int i = 0; i < x; i++){
        for(int j = 0; j < y; j++){
            QToolButton* tb = new QToolButton;
            tb->setText("____");

            tb->setPopupMode(QToolButton::MenuButtonPopup);

            tb->setArrowType(Qt::NoArrow);
            QAction* fontAct = new QAction(tr("&Fuente"), this);
            //fontAct->setCheckable(true);
            //fontAct->setShortcut(QKeySequence(tr("ctrl+f","&Fuente")));
            fontAct->setStatusTip(tr("Cambiar fuente..."));
            tb->addAction(fontAct);


            QAction* colorAct = new QAction(tr("&Color"), this);
            //fontAct->setCheckable(true);
            //colorAct->setShortcut(QKeySequence(tr("ctrl+c","Color")));
            colorAct->setStatusTip(tr("Cambiar color..."));
            tb->addAction(colorAct);


            QAction* colorFondoAct = new QAction(tr("&Color de Fondo"), this);
            //fontAct->setCheckable(true);
            //colorFondoAct->setShortcutContext(Qt::WidgetWithChildrenShortcut);
            //colorFondoAct->setShortcut(QKeySequence(tr("ctrl+d","Color de Fon&do")));
            colorFondoAct->setStatusTip(tr("Cambiar color de fondo..."));
            tb->addAction(colorFondoAct);


            QAction* categoriaAct = new QAction(tr("&Categoria"), this);
            //fontAct->setCheckable(true);
            //colorAct->setShortcut(QKeySequence(tr("ctrl+c","Color")));
            categoriaAct->setStatusTip(tr("Familia"));
            tb->addAction(categoriaAct);

            connect(tb, SIGNAL(triggered(QAction*)), this, SLOT(on_categoria_categoriaAct_triggered(QAction*)));

            connect(tb, SIGNAL(triggered(QAction*)), this, SLOT(on_categoria_fontAct_triggered(QAction*)));
            connect(tb, SIGNAL(triggered(QAction*)), this, SLOT(on_categoria_colorAct_triggered(QAction*)));
            connect(tb, SIGNAL(triggered(QAction*)), this, SLOT(on_categoria_color_de_fondo_Act_triggered(QAction*)));

            connect(tb, SIGNAL(clicked()), this, SLOT(on_toolButton_categoria_clicked()));

            ui->gridLayout_categorias->addWidget(tb, i, j);
        }
    }
    select_categorias();
}

void ConfigGeneral::on_spinBox_categoria_columnas_valueChanged(int arg1)
{
    arg1 = 0;
    on_spinBox_categoria_filas_valueChanged(ui->spinBox_categoria_filas->value());
}

void ConfigGeneral::on_spinBox_producto_filas_valueChanged(int arg1)
{
    clean_productos();

    int x = arg1;
    int y = ui->spinBox_producto_columnas->value();
    for(int i = 0; i < x; i++){
        for(int j = 0; j < y; j++){
            QToolButton* tb = new QToolButton;
            tb->setText("____");

            tb->setPopupMode(QToolButton::MenuButtonPopup);

            tb->setArrowType(Qt::NoArrow);
            QAction* fontAct = new QAction(tr("&Fuente"), this);
            //fontAct->setCheckable(true);
            //fontAct->setShortcut(QKeySequence(tr("ctrl+f","Fuente")));
            fontAct->setStatusTip(tr("Cambiar fuente..."));
            tb->addAction(fontAct);


            QAction* colorAct = new QAction(tr("&Color"), this);
            //fontAct->setCheckable(true);
            //colorAct->setShortcut(QKeySequence(tr("ctrl+c","Color")));
            colorAct->setStatusTip(tr("Cambiar color..."));
            tb->addAction(colorAct);

            QAction* colorFondoAct = new QAction(tr("&Color de Fondo"), this);
            //fontAct->setCheckable(true);
            //colorFondoAct->setShortcutContext(Qt::WidgetWithChildrenShortcut);
            //colorFondoAct->setShortcut(QKeySequence(tr("ctrl+d","Color de Fon&do")));
            colorFondoAct->setStatusTip(tr("Cambiar color de fondo..."));
            tb->addAction(colorFondoAct);


            QAction* insumoAct = new QAction(tr("&Insumo"), this);
            //fontAct->setCheckable(true);
            //colorAct->setShortcut(QKeySequence(tr("ctrl+c","Color")));
            insumoAct->setStatusTip(tr("Insumo"));
            tb->addAction(insumoAct);

            QAction* productoAct = new QAction(tr("&Producto"), this);
            //fontAct->setCheckable(true);
            //colorAct->setShortcut(QKeySequence(tr("ctrl+c","Color")));
            productoAct->setStatusTip(tr("Producto"));
            tb->addAction(productoAct);

            connect(tb, SIGNAL(triggered(QAction*)), this, SLOT(on_producto_insumoAct_triggered(QAction*)));
            connect(tb, SIGNAL(triggered(QAction*)), this, SLOT(on_producto_productoAct_triggered(QAction*)));


            connect(tb, SIGNAL(triggered(QAction*)), this, SLOT(on_producto_fontAct_triggered(QAction*)));
            connect(tb, SIGNAL(triggered(QAction*)), this, SLOT(on_producto_colorAct_triggered(QAction*)));
            connect(tb, SIGNAL(triggered(QAction*)), this, SLOT(on_producto_color_de_fondo_Act_triggered(QAction*)));

            connect(tb, SIGNAL(clicked()), this, SLOT(on_toolButton_producto_clicked()));

            ui->gridLayout_productos->addWidget(tb, i, j);
        }
    }
    select_productos(ui->comboBox_categoria->currentText());
}

void ConfigGeneral::on_spinBox_producto_columnas_valueChanged(int arg1)
{
    arg1 = 0;
    on_spinBox_producto_filas_valueChanged(ui->spinBox_producto_filas->value());
}
void ConfigGeneral::showEvent(QShowEvent *event)
{
    event->accept();

    afterShow = true;

    //if(isMaximized()){
        qDebug()<<"isMaximized"<<"\n";

        QString str_query = "";
        QSqlQuery query;

        str_query += "SELECT splitter_1, splitter_2, splitter_3";
        str_query += ", categoria_filas, categoria_columnas";
        str_query += ", producto_filas, producto_columnas, clave_wifi FROM datos";

        qDebug()<<str_query<<"\n";
        if(query.exec(str_query)){
            qDebug()<<"query ok config general"<<"\n";
            if(!query.next()){
                return;
            }

            int splitter_1_val = query.value(0).toInt();
            int splitter_2_val = query.value(1).toInt();
            //int splitter_3_val = query.value(2).toInt();
            int categoria_filas = query.value(3).toInt();
            int categoria_columnas = query.value(4).toInt();
            int producto_filas = query.value(5).toInt();
            int producto_columnas = query.value(6).toInt();
            QString clave_wifi = query.value(7).toString();
            //QString fondoTapiz = query.value(8).toString();

            //const QRect mainScreenSize = this->rect();
            ui->splitter_mid->setSizes(QList<int>() << splitter_1_val << splitter_2_val);

            disconnect(ui->spinBox_categoria_filas, SIGNAL(valueChanged(int))
                       , this, SLOT(on_spinBox_categoria_filas_valueChanged()));
            disconnect(ui->spinBox_categoria_columnas, SIGNAL(valueChanged(int))
                       , this, SLOT(on_spinBox_categoria_columnas_valueChanged()));

            disconnect(ui->spinBox_producto_filas, SIGNAL(valueChanged(int))
                       , this, SLOT(on_spinBox_producto_filas_valueChanged()));
            disconnect(ui->spinBox_producto_columnas, SIGNAL(valueChanged(int))
                       , this, SLOT(on_spinBox_producto_columnas_valueChanged()));

            ui->spinBox_categoria_filas->setValue(categoria_filas);
            ui->spinBox_categoria_columnas->setValue(categoria_columnas);
            ui->spinBox_producto_filas->setValue(producto_filas);
            ui->spinBox_producto_columnas->setValue(producto_columnas);

            ui->spinBox_categoria_filas->setValue(ui->spinBox_categoria_filas->value()+1);
            connect(ui->spinBox_categoria_filas, SIGNAL(valueChanged(int))
                       , this, SLOT(on_spinBox_categoria_filas_valueChanged()));
            ui->spinBox_categoria_filas->setValue(ui->spinBox_categoria_filas->value()-1);

            ui->spinBox_producto_filas->setValue(ui->spinBox_producto_filas->value()+1);
            connect(ui->spinBox_producto_filas, SIGNAL(valueChanged(int))
                       , this, SLOT(on_spinBox_producto_filas_valueChanged()));
            ui->spinBox_producto_filas->setValue(ui->spinBox_producto_filas->value()-1);

            connect(ui->spinBox_categoria_columnas, SIGNAL(valueChanged(int))
                       , this, SLOT(on_spinBox_categoria_columnas_valueChanged()));

            connect(ui->spinBox_producto_columnas, SIGNAL(valueChanged(int))
                       , this, SLOT(on_spinBox_producto_columnas_valueChanged()));

            //this->fondoTapiz = fondoTapiz;
            ui->lineEdit_clave->setText(clave_wifi);

            qDebug() << "config general show: " << fondoTapiz << "\n";
            QString ss;
            ss = "QSplitter::handle{ background-color: black }\n"
                 "QWidget{ background-color: " + fondoTapiz +" }\n"
                 "QLineEdit{ background-color: rgb(255, 255, 255) }\n"
                 "QLineEdit{ color: rgb(0, 0, 0) }\n"
                 "QTableWidget{ background-color: rgb(255, 255, 255) }\n"
                 "QComboBox{ background-color: rgb(255, 255, 255) }\n"
                 "QSpinBox{ background-color: rgb(255, 255, 255) }\n"
                 "QDoubleSpinBox{ background-color: rgb(255, 255, 255) }\n"
                 "QHeaderView{ background-color: rgb(255, 255, 255) }\n"
                 "QScrollBar{ background-color: rgb(255, 255, 255) }\n"
                 "QPushButton{ background-color: rgb(255, 255, 255) }\n"
                 "QToolButton{ background-color: rgb(255, 255, 255) }\n"
                 "QMenu{ background-color: rgb(255, 255, 255) }\n"
                 "QDateEdit{ background-color: rgb(255, 255, 255) }\n"
                 "QDateTimeEdit{ background-color: rgb(255, 255, 255) }";
            this->setStyleSheet(ss);
        }else{
            qDebug()<<"query bad"<<"\n";

        }
    //}
}
void ConfigGeneral::closeEvent(QCloseEvent *event)
{
    event->accept();

    emit closing();    
}

bool ConfigGeneral::eventFilter(QObject *watched, QEvent *event)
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
    if(watched == ui->comboBox_categoria){
        QKeyEvent* ke = (QKeyEvent*)event;
        switch(ke->key()){
        case Qt::Key_Return:{
            qDebug()<<"return comboBox"<<"\n";

            return false;
        }break;
        }
        return false;
    }

    return eventFilter(watched, event);
}

void ConfigGeneral::on_toolButton_categoria_clicked()
{
    QToolButton* toolB = (QToolButton*)sender();

    ui->comboBox_categoria->setCurrentText(toolB->text());

    select_productos(toolB->text());
}

void ConfigGeneral::on_toolButton_producto_clicked()
{
    QToolButton* toolB = (QToolButton*)sender();
    on_comboBox_producto_activated(toolB->text());
}

void ConfigGeneral::on_pushButton_guardar_clave_clicked()
{
    QSqlQuery query;
    QString str_query = "";

    str_query += "UPDATE datos SET";
    str_query += " clave_wifi = \"" + ui->lineEdit_clave->text() + "\"";

    if(query.exec(str_query)){        
        QMessageBox::information(this, "Información", "Clave cambiada.", "Ya");
    }else{
        QMessageBox::critical(this, "Error", "!", "Ok");
    }
}

void ConfigGeneral::on_comboBox_categoria_currentTextChanged(const QString &arg1)
{
    on_comboBox_categoria_activated(arg1);
}

void ConfigGeneral::on_pushButton_fondoTapiz_clicked()
{
    QColor color = QColorDialog::getColor(Qt::black, this, "Pick Color");

    QString bg_color = color.name();
    //QString str_color = SYSTEM->extract_color(tButton->styleSheet());

    fondoTapiz = bg_color;
    QString ss;
    ss = "QSplitter::handle{ background-color: black }\n"
         "QWidget{ background-color: " + bg_color +" }\n"
         "QLineEdit{ background-color: rgb(255, 255, 255) }\n"
         "QLineEdit{ color: rgb(0, 0, 0) }\n"
         "QTableWidget{ background-color: rgb(255, 255, 255) }\n"
         "QComboBox{ background-color: rgb(255, 255, 255) }\n"
         "QSpinBox{ background-color: rgb(255, 255, 255) }\n"
         "QDoubleSpinBox{ background-color: rgb(255, 255, 255) }\n"
         "QHeaderView{ background-color: rgb(255, 255, 255) }\n"
         "QScrollBar{ background-color: rgb(255, 255, 255) }\n"
         "QPushButton{ background-color: rgb(255, 255, 255) }\n"
         "QToolButton{ background-color: rgb(255, 255, 255) }\n"
         "QMenu{ background-color: rgb(255, 255, 255) }"
         "QDateEdit{ background-color: rgb(255, 255, 255) }"
         "QDateTimeEdit{ background-color: rgb(255, 255, 255) }";
    this->setStyleSheet(ss);
}

void ConfigGeneral::on_pushButton_formatoCategoria_clicked()
{
    bool ok = false;
    QFont font = QFontDialog::getFont(
                  &ok, QFont("MS Shell Dlg 2", 8, -1, false), this);

    QString str_query = "";
    QSqlQuery query;
    str_query += "UPDATE categoria";
    str_query += " SET font = '" + font.toString() + "'";

    qDebug()<<str_query<<"\n";
    if(query.exec(str_query)){
        qDebug()<<"query ok"<<"\n";
        QMessageBox::information(this, "Información", "Se hicieron los cambios correctamente.", "Ok");
        disconnect(ui->spinBox_categoria_filas, SIGNAL(valueChanged(int))
                   , this, SLOT(on_spinBox_categoria_filas_valueChanged()));
        ui->spinBox_categoria_filas->setValue(ui->spinBox_categoria_filas->value()+1);
        connect(ui->spinBox_categoria_filas, SIGNAL(valueChanged(int))
                   , this, SLOT(on_spinBox_categoria_filas_valueChanged()));
        ui->spinBox_categoria_filas->setValue(ui->spinBox_categoria_filas->value()-1);
    }
}

void ConfigGeneral::on_pushButton_colorCategoria_clicked()
{
    QColor color = QColorDialog::getColor(Qt::black, this, "Pick Color");

    QString bg_color = color.name();

    QString str_query = "";
    QSqlQuery query;
    str_query += "UPDATE categoria";
    str_query += " SET color = '" + color.name() + "'";

    qDebug()<<str_query<<"\n";
    if(query.exec(str_query)){
        qDebug()<<"query ok"<<"\n";
        QMessageBox::information(this, "Información", "Se hicieron los cambios correctamente.", "Ok");

        disconnect(ui->spinBox_categoria_filas, SIGNAL(valueChanged(int))
                   , this, SLOT(on_spinBox_categoria_filas_valueChanged()));
        ui->spinBox_categoria_filas->setValue(ui->spinBox_categoria_filas->value()+1);
        connect(ui->spinBox_categoria_filas, SIGNAL(valueChanged(int))
                   , this, SLOT(on_spinBox_categoria_filas_valueChanged()));
        ui->spinBox_categoria_filas->setValue(ui->spinBox_categoria_filas->value()-1);
    }
}

void ConfigGeneral::on_pushButton_fondoCategoria_clicked()
{
    QColor color = QColorDialog::getColor(Qt::black, this, "Pick Color");

    QString bg_color = color.name();

    QString str_query = "";
    QSqlQuery query;
    str_query += "UPDATE categoria";
    str_query += " SET background_color = '" + color.name() + "'";

    qDebug()<<str_query<<"\n";
    if(query.exec(str_query)){
        qDebug()<<"query ok"<<"\n";
        QMessageBox::information(this, "Información", "Se hicieron los cambios correctamente.", "Ok");

        disconnect(ui->spinBox_categoria_filas, SIGNAL(valueChanged(int))
                   , this, SLOT(on_spinBox_categoria_filas_valueChanged()));
        ui->spinBox_categoria_filas->setValue(ui->spinBox_categoria_filas->value()+1);
        connect(ui->spinBox_categoria_filas, SIGNAL(valueChanged(int))
                   , this, SLOT(on_spinBox_categoria_filas_valueChanged()));
        ui->spinBox_categoria_filas->setValue(ui->spinBox_categoria_filas->value()-1);
    }
}

void ConfigGeneral::on_pushButton_formatoProducto_clicked()
{
    bool ok = false;
    QFont font = QFontDialog::getFont(
                  &ok, QFont("MS Shell Dlg 2", 8, -1, false), this);

    QString str_query = "";
    QSqlQuery query;
    str_query += "UPDATE producto";
    str_query += " SET font = '" + font.toString() + "'";
    str_query += " WHERE categoria_item_nombre = '" + ui->comboBox_categoria->currentText() + "'";

    qDebug()<<str_query<<"\n";
    if(query.exec(str_query)){
        qDebug()<<"query ok"<<"\n";
        QMessageBox::information(this, "Información", "Se hicieron los cambios correctamente.", "Ok");

        disconnect(ui->spinBox_producto_filas, SIGNAL(valueChanged(int))
                   , this, SLOT(on_spinBox_producto_filas_valueChanged()));
        ui->spinBox_producto_filas->setValue(ui->spinBox_producto_filas->value()+1);
        connect(ui->spinBox_producto_filas, SIGNAL(valueChanged(int))
                   , this, SLOT(on_spinBox_producto_filas_valueChanged()));
        ui->spinBox_producto_filas->setValue(ui->spinBox_producto_filas->value()-1);
    }
}

void ConfigGeneral::on_pushButton_colorProducto_clicked()
{
    QColor color = QColorDialog::getColor(Qt::black, this, "Pick Color");

    QString bg_color = color.name();

    QString str_query = "";
    QSqlQuery query;
    str_query += "UPDATE producto";
    str_query += " SET color = '" + color.name() + "'";
    str_query += " WHERE categoria_item_nombre = '" + ui->comboBox_categoria->currentText() + "'";

    qDebug()<<str_query<<"\n";
    if(query.exec(str_query)){
        qDebug()<<"query ok"<<"\n";
        QMessageBox::information(this, "Información", "Se hicieron los cambios correctamente.", "Ok");

        disconnect(ui->spinBox_producto_filas, SIGNAL(valueChanged(int))
                   , this, SLOT(on_spinBox_producto_filas_valueChanged()));
        ui->spinBox_producto_filas->setValue(ui->spinBox_producto_filas->value()+1);
        connect(ui->spinBox_producto_filas, SIGNAL(valueChanged(int))
                   , this, SLOT(on_spinBox_producto_filas_valueChanged()));
        ui->spinBox_producto_filas->setValue(ui->spinBox_producto_filas->value()-1);
    }
}

void ConfigGeneral::on_pushButton_fondoProducto_clicked()
{
    QColor color = QColorDialog::getColor(Qt::black, this, "Pick Color");

    QString bg_color = color.name();

    QString str_query = "";
    QSqlQuery query;
    str_query += "UPDATE producto";
    str_query += " SET background_color = '" + color.name() + "'";
    str_query += " WHERE categoria_item_nombre = '" + ui->comboBox_categoria->currentText() + "'";

    qDebug()<<str_query<<"\n";
    if(query.exec(str_query)){
        qDebug()<<"query ok"<<"\n";
        QMessageBox::information(this, "Información", "Se hicieron los cambios correctamente.", "Ok");

        disconnect(ui->spinBox_producto_filas, SIGNAL(valueChanged(int))
                   , this, SLOT(on_spinBox_producto_filas_valueChanged()));
        ui->spinBox_producto_filas->setValue(ui->spinBox_producto_filas->value()+1);
        connect(ui->spinBox_producto_filas, SIGNAL(valueChanged(int))
                   , this, SLOT(on_spinBox_producto_filas_valueChanged()));
        ui->spinBox_producto_filas->setValue(ui->spinBox_producto_filas->value()-1);
    }
}
