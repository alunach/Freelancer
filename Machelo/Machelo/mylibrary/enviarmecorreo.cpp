#include "enviarmecorreo.h"
#include "ui_enviarmecorreo.h"

EnviarmeCorreo::EnviarmeCorreo(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::EnviarmeCorreo)
{
    ui->setupUi(this);
}

EnviarmeCorreo::~EnviarmeCorreo()
{
    delete ui;
}

void EnviarmeCorreo::on_pushButton_enviar_clicked()
{

}

void EnviarmeCorreo::on_pushButton_salir_clicked()
{
    this->close();
}

void EnviarmeCorreo::on_lineEdit_codigoVerificacion_textEdited(const QString &arg1)
{
    if(arg1.compare(codigoVerificacion) == 0){
        QString pass;
        QString str_query;
        str_query  = "SELECT usuario.pass FROM persona";
        str_query += " JOIN persona_has_usuario per_h_u ON per_h_u.persona_cod = persona.cod";
        str_query += " JOIN usuario ON per_h_u.usuario_id = usuario.id";
        str_query += " WHERE usuario.nombre = '"+ui->lineEdit_usuario->text()+"'";
        // Now we create a MimeMessage object. This will be the email.

        QSqlQuery query;
        if(query.exec(str_query)){
            query.next();
            pass = query.value(0).toString();
        }else{

        }
        ui->lineEdit_pass->setText(pass);
    }
}

void EnviarmeCorreo::on_pushButton_revelar_clicked()
{
    if(ui->lineEdit_pass->echoMode() == QLineEdit::Password)
        ui->lineEdit_pass->setEchoMode(QLineEdit::Normal);
    else
        ui->lineEdit_pass->setEchoMode(QLineEdit::Password);
}
