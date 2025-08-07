#include "croquis.h"
#include "ui_croquis.h"


Croquis::Croquis(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Croquis)
{
    ui->setupUi(this);

    tb_currentPiso = NULL;
    tb_currentMesa = NULL;

}

Croquis::~Croquis()
{
    delete ui;
}
void Croquis::setBus(QDate fviaje, QTime hviaje, QString placa)
{
    ui->dateEdit_fviaje->setDate(fviaje);
    ui->timeEdit_hviaje->setTime(hviaje);
    ui->lineEdit_placa->setText(placa);
}
void Croquis::clean_mesas()
{
    for(int i = 0; i < 99; i++){
        for(int j = 0; j < 99; j++){
            SYSTEM->remove(ui->gridLayout_mesas, i, j, true);
        }
    }
}
void Croquis::clean_pisos()
{
    for(int i = 0; i < 99; i++){
        for(int j = 0; j < 99; j++){
            SYSTEM->remove(ui->gridLayout_pisos, i, j, true);
        }
    }
}
void Croquis::clean_void_mesas()
{
    for(int i = 0; i < ui->spinBox_fil_mesas->value(); i++){
        for(int j = 0; j < ui->spinBox_col_mesas->value(); j++){
            QToolButton* pb = (QToolButton*)ui->gridLayout_mesas->itemAtPosition(i, j)->widget();
            if(pb && pb->text().compare("____") == 0) {
                delete pb;
            }
        }
    }
}
void Croquis::clean_void_pisos()
{
    for(int i = 0; i < ui->spinBox_fil_pisos->value(); i++){
        for(int j = 0; j < ui->spinBox_col_pisos->value(); j++){

            QToolButton* pb = (QToolButton*)ui->gridLayout_pisos->itemAtPosition(i, j)->widget();
            if(pb && pb->text().compare("____") == 0) {
                delete pb;
            }
        }
    }
}
void Croquis::fill_pisos()
{
    int x = ui->spinBox_fil_pisos->value();
    int y = ui->spinBox_col_pisos->value();

    for(int i = 0; i < x; i++){
        for(int j = 0; j < y; j++){
            QToolButton* tb = new QToolButton;
            tb->setText("____");
            tb->setObjectName("Piso "+QString().setNum(i)+" "+QString().setNum(j));

            QFont font;
            font.setFamily("MS Shell Dlg 2");
            font.setBold(true);
            font.setPointSize(12);
            tb->setFont(font);

            tb->setPopupMode(QToolButton::InstantPopup);

            tb->setArrowType(Qt::NoArrow);

            QAction* escogerAct = new QAction(tr("&Escoger"), this);
            tb->addAction(escogerAct);

            connect(tb, SIGNAL(triggered(QAction*)), this, SLOT(on_piso_escogerAct_triggered(QAction*)));

            QAction* nuevoAct = new QAction(tr("&Nuevo"), this);
            tb->addAction(nuevoAct);

            connect(tb, SIGNAL(triggered(QAction*)), this, SLOT(on_piso_nuevoAct_triggered(QAction*)));

            ui->gridLayout_pisos->addWidget(tb, i, j);
        }
    }
    QString str_query = "SELECT placa, x, y FROM bus";
    //str_query += " WHERE DATE(fecha_viaje) = '"+ui->dateEdit_fviaje->date().toString("yyyy-MM-dd")+"'";
    //str_query += " AND TIME_FORMAT(hora_viaje, '%H:%i') = '"+ui->timeEdit_hviaje->time().toString("hh:mm")+"'";
    QSqlQuery query;
    qDebug()<<ui->spinBox_fil_pisos->value()<<endl;
    qDebug()<<ui->spinBox_col_pisos->value()<<endl;

    qDebug()<<str_query<<endl;
    if(query.exec(str_query)){
        if(query.next()){
            query.seek(-1);
            while(query.next()){
                QString placa = query.value(0).toString();
                QString x = query.value(1).toString();
                QString y = query.value(2).toString();
                qDebug()<<x<<endl;
                qDebug()<<y<<endl;
                QToolButton* tb = (QToolButton*)ui->gridLayout_pisos->itemAtPosition(x.toInt(), y.toInt())->widget();
                tb->setObjectName("Piso "+x+" "+y);
                tb->setText(placa);
            }
        }else{
/*
            QString buses;

            buses += " (SELECT b.placa, b.fecha_viaje, b.hora_viaje, b.x, b.y FROM (SELECT MAX(id), placa, '"+ui->dateEdit_fviaje->date().toString("yyyy-MM-dd")+"' AS fecha_viaje, '"+ui->timeEdit_hviaje->time().toString("hh:mm:00")+"' AS hora_viaje, x, y FROM bus";
            buses += " GROUP BY placa, x, y) b)";

            str_query = "INSERT INTO bus(placa, fecha_viaje, hora_viaje, x, y) ";
            str_query += buses;
            str_query += "&&END_QUERY&&";
            str_query += "INSERT INTO asiento(bus_id, numero, x, y) ";
            str_query += " (SELECT MAX(b.id)+(SELECT COUNT(*) FROM bus bb";
            str_query += " WHERE DATE(bb.fecha_vi"
                         "aje) = '"+ui->dateEdit_fviaje->date().toString("yyyy-MM-dd")+"'";
            str_query += " AND TIME_FORMAT(bb.hora_viaje, '%H:%i') = '"+ui->timeEdit_hviaje->time().toString("hh:mm")+"'";
            str_query +="), a.numero, a.x, a.y FROM asiento a JOIN bus b ON b.id = a.bus_id GROUP BY b.id, a.numero, a.x, a.y)";
            str_query += "&&END_QUERY&&";

            SYSTEM->multiple_query(str_query);
            qDebug()<<str_query<<endl;
            if(query.exec(str_query)){

            }*/
        }

        //clean_void_pisos();
    }
}
void Croquis::fill_mesas()
{
    int x = ui->spinBox_fil_mesas->value();
    int y = ui->spinBox_col_mesas->value();

    for(int i = 0; i < x; i++){
        for(int j = 0; j < y; j++){
            QToolButton* tb = new QToolButton;
            tb->setMinimumWidth(80);
            tb->setMinimumHeight(64);
            tb->setText("__");
            tb->setObjectName("Mesa "+QString().setNum(i)+" "+QString().setNum(j));

            QFont font;
            font.setFamily("Helvetica [Cronyx]");
            font.setBold(true);
            font.setPointSize(18);
            tb->setFont(font);

            QMenu* menu = new QMenu;
            menu->setFont(font);
            tb->setMenu(menu);
            tb->setPopupMode(QToolButton::InstantPopup);

            tb->setArrowType(Qt::NoArrow);


            QWidgetAction* venderAct = new QWidgetAction(this);
            QLabel *text = new QLabel(QString("  Vender"));
            text->setFont(font);
            text->setAlignment(Qt::AlignLeft);
            text->setStyleSheet("background-color: rgb(170, 255, 127);");
            venderAct->setDefaultWidget(text);
            menu->addAction(venderAct);

            QWidgetAction* reservarAct = new QWidgetAction(this);
            text = new QLabel(QString("  Reservar"));
            text->setFont(font);
            text->setAlignment(Qt::AlignLeft);
            text->setStyleSheet("background-color: rgb(255, 170, 255);");
            reservarAct->setDefaultWidget(text);
            menu->addAction(reservarAct);

            QWidgetAction* anularAct = new QWidgetAction(this);
            text = new QLabel(QString("  Anular"));
            text->setFont(font);
            text->setAlignment(Qt::AlignLeft);
            text->setStyleSheet("color: rgb(255, 255, 255); background-color: rgb(255, 0, 0);");
            anularAct->setDefaultWidget(text);
            menu->addAction(anularAct);

            QWidgetAction* nuevoAct = new QWidgetAction(this);
            text = new QLabel(QString("  Nuevo"));
            text->setFont(font);
            text->setAlignment(Qt::AlignLeft);
            text->setStyleSheet("background-color: rgb(170, 255, 255);");
            nuevoAct->setDefaultWidget(text);
            menu->addAction(nuevoAct);

            connect(tb, SIGNAL(triggered(QAction*)), this, SLOT(on_mesa_venderAct_triggered(QAction*)));
            connect(tb, SIGNAL(triggered(QAction*)), this, SLOT(on_mesa_reservarAct_triggered(QAction*)));
            connect(tb, SIGNAL(triggered(QAction*)), this, SLOT(on_mesa_anularAct_triggered(QAction*)));
            connect(tb, SIGNAL(triggered(QAction*)), this, SLOT(on_mesa_nuevoAct_triggered(QAction*)));


            ui->gridLayout_mesas->addWidget(tb, i, j);
        }
    }
}
void Croquis::on_spinBox_fil_pisos_valueChanged(int arg1)
{
    clean_pisos();

    fill_pisos();
}

void Croquis::on_spinBox_col_pisos_valueChanged(int arg1)
{
    clean_pisos();

    fill_pisos();
}

void Croquis::on_spinBox_fil_mesas_valueChanged(int arg1)
{
    clean_mesas();

    fill_mesas();
}

void Croquis::on_spinBox_col_mesas_valueChanged(int arg1)
{
    clean_mesas();

    fill_mesas();
}
void Croquis::on_piso_escogerAct_triggered(QAction* action)
{
    if(action->text().compare("&Escoger") == 0){
        QToolButton* tb = (QToolButton*)sender();
        if(tb->text().compare("____") == 0) return;

        int x = ui->spinBox_fil_pisos->value();
        int y = ui->spinBox_col_pisos->value();

        for(int i = 0; i < x; i++){
            for(int j = 0; j < y; j++){
                QToolButton* tb = (QToolButton*)ui->gridLayout_pisos->itemAtPosition(i, j)->widget();
                tb->setStyleSheet("");
            }
        }

        tb->setStyleSheet("background-color: rgb(170, 255, 255)");
        tb_currentPiso = tb;

        QString str_query = "SELECT a.numero, a.x, a.y FROM asiento a";
        str_query += " JOIN bus b ON a.bus_id = b.id";
        str_query += " WHERE b.placa = '"+tb->text()+"'";
        //str_query += " AND DATE(b.fecha_viaje)='"+ui->dateEdit_fviaje->date().toString("yyyy-MM-dd")+"'";
        //str_query += " AND TIME_FORMAT(b.hora_viaje, '%H:%i')='"+ui->timeEdit_hviaje->time().toString("hh:mm")+"'";

        QSqlQuery query;
        qDebug()<<str_query<<endl;

        if(query.exec(str_query)){
            clean_mesas();
            fill_mesas();
            while(query.next()){
                QString num = query.value(0).toString();
                QString x = query.value(1).toString();
                QString y = query.value(2).toString();

                QToolButton* tb = (QToolButton*)ui->gridLayout_mesas->itemAtPosition(x.toInt(), y.toInt())->widget();
                tb->setObjectName("Mesa "+x+" "+y);
                tb->setText(num);
            }
        }
    }
}
void Croquis::on_piso_nuevoAct_triggered(QAction* action)
{
    if(action->text().compare("&Nuevo") == 0){
        Piso* p = new Piso(this);
        p->setAttribute(Qt::WA_DeleteOnClose);
        p->setWindowFlag(Qt::Dialog);
        p->setWindowModality(Qt::WindowModal);
        p->setWindowTitle("ESCRIBIR BUS");

        connect(p, SIGNAL(closing()), this, SLOT(on_closing_piso()));

        QToolButton* tb = (QToolButton*)sender();
        tb_currentPiso = tb;

        QString objectName = tb->objectName();
        QStringList list = objectName.split(" ", QString::SkipEmptyParts);

        p->set_x_y_fviaje_hviaje(list[1].toInt(), list[2].toInt(), ui->dateEdit_fviaje->date(), ui->timeEdit_hviaje->time());

        p->show();
    }
}
void Croquis::on_mesa_venderAct_triggered(QAction* action)
{
    if(action->text().compare("&Vender") == 0){
        QToolButton* tb = (QToolButton*)sender();
        if(tb->text().compare("__") == 0) return;
        //if(tb->styleSheet().compare("") == 0)
        tb->setStyleSheet("background-color: rgb(138, 255, 105)");
        tb_currentMesa = tb;
    }
}
void Croquis::on_mesa_reservarAct_triggered(QAction* action)
{
    if(action->text().compare("&Reservar") == 0){
        QToolButton* tb = (QToolButton*)sender();
        if(tb->text().compare("__") == 0) return;
        if(tb->styleSheet().compare("background-color: rgb(138, 255, 105)") != 0)
            tb->setStyleSheet("background-color: rgb(247, 131, 255)");
        tb_currentMesa = tb;
    }
}
void Croquis::on_mesa_anularAct_triggered(QAction* action)
{
    if(action->text().compare("&Anular") == 0){
        QToolButton* tb = (QToolButton*)sender();
        if(tb->text().compare("__") == 0) return;
        if(tb->styleSheet().compare("background-color: rgb(138, 255, 105)") != 0)
            tb->setStyleSheet("background-color: rgb(247, 131, 255)");
        tb_currentMesa = tb;
    }
}
void Croquis::on_mesa_nuevoAct_triggered(QAction* action)
{
    if(action->text().compare("&Nuevo") == 0){
        if(!tb_currentPiso) return;
        Mesa* m = new Mesa(this);
        m->setAttribute(Qt::WA_DeleteOnClose);
        m->setWindowFlag(Qt::Dialog);
        m->setWindowModality(Qt::WindowModal);
        m->setWindowTitle("ESCRIBIR ASIENTO");

        connect(m, SIGNAL(closing()), this, SLOT(on_closing_mesa()));

        QToolButton* tb = (QToolButton*)sender();
        tb_currentMesa = tb;

        QString objectName = tb->objectName();
        QStringList list = objectName.split(" ", QString::SkipEmptyParts);
        QString x = list[1], y = list[2];
        QString text = tb_currentPiso->text();

        QString placa = text;

        m->set_placa_x_y_fviaje_hviaje(placa, x.toInt(), y.toInt(), ui->dateEdit_fviaje->date(), ui->timeEdit_hviaje->time());

        m->show();
    }
}

void Croquis::on_closing_piso()
{
    if(tb_currentPiso){
        Piso* p = (Piso*)sender();
        if(p->get_placa().compare("____") != 0){
            for(int i = 0; i < ui->spinBox_fil_pisos->value(); i++){
                for(int j = 0; j < ui->spinBox_col_pisos->value(); j++){
                    QString placa = p->get_placa();
                    QToolButton* tb = (QToolButton*)ui->gridLayout_pisos->itemAtPosition(i, j)->widget();
                    if(placa.compare(tb->text()) == 0){
                        tb->setText("____");
                        tb->setStyleSheet("");
                    }

                }
            }

            tb_currentPiso->setText(p->get_placa());
        }
    }
}
void Croquis::on_closing_mesa()
{
    if(tb_currentMesa){
        Mesa* m = (Mesa*)sender();
        if(m->get_numero().compare("__") != 0){
            for(int i = 0; i < ui->spinBox_fil_mesas->value(); i++){
                for(int j = 0; j < ui->spinBox_col_mesas->value(); j++){
                    QString numero = m->get_numero();
                    QToolButton* tb = (QToolButton*)ui->gridLayout_mesas->itemAtPosition(i, j)->widget();
                    if(numero.compare(tb->text()) == 0){
                        tb->setText("__");
                        tb->setStyleSheet("");
                    }
                }
            }
            tb_currentMesa->setText(m->get_numero());
        }
    }
}
void Croquis::on_pushButton_edit_conductor1_clicked()
{
    PersonaBuscar* w = new PersonaBuscar(this);
    w->setWindowFlag(Qt::Dialog);
    w->setAttribute(Qt::WA_DeleteOnClose);
    w->setWindowModality(Qt::WindowModal);

    w->setOpcPersona(Persona::opc_clientes);
    w->setTipoPersona(Persona::cliente_conductor);

    connect(w, SIGNAL(closing()), this, SLOT(on_cliente_closing()));

    w->show();

}

void Croquis::on_pushButton_edit_conductor2_clicked()
{
    PersonaBuscar* w = new PersonaBuscar(this);
    w->setWindowFlag(Qt::Dialog);
    w->setAttribute(Qt::WA_DeleteOnClose);
    w->setWindowModality(Qt::WindowModal);

    w->setOpcPersona(Persona::opc_clientes);
    w->setTipoPersona(Persona::cliente_conductor);

    connect(w, SIGNAL(closing()), this, SLOT(on_cliente_closing()));

    w->show();

}
void Croquis::showEvent(QShowEvent *event)
{
    event->accept();

    ui->spinBox_fil_pisos->setValue(1);
    ui->spinBox_col_pisos->setValue(3);
    disconnect(ui->spinBox_fil_mesas, SIGNAL(valueChanged(int)), this, SLOT(on_spinBox_col_mesas_valueChanged(int)));
    ui->spinBox_fil_mesas->setValue(5);
    connect(ui->spinBox_fil_mesas, SIGNAL(valueChanged(int)), this, SLOT(on_spinBox_col_mesas_valueChanged(int)));
    ui->spinBox_col_mesas->setValue(10);
}
