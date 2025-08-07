#include "sistema.h"

#include <cwchar>
#include <comdef.h>
#include <png.h>
#include <QPrinter>
#include <QPixmap>
#include <QByteRef>
#include <QtXml>

#include "smtpclient.h"
#include "mimemessage.h"
#include "mimetext.h"
#include "mimehtml.h"
#include "mimeattachment.h"
#include "SoapSunatCall.h"

QString Sistema::id_usuario = "";
QString Sistema::name_usuario = "";
QString Sistema::name_persona = "";
QString Sistema::pass_persona = "";
QString Sistema::tipo_persona = "";
int Sistema::sistema = 0;
int Sistema::modo_sistema = 0;
Sistema::Sistema()
{
    sistema = MORENA_CAYMA;
    modo_sistema = MODO_LIBERADO;

    dolar = 0.0;
    igv = 0.0;
    // use title for defect for validate events of wizardwidget
    rdy_for_trig = "Form";

    ssheet_select = "color: rgb(255, 255, 255);"
            "background-color: rgb(0, 0, 0);";
    ssheet_no_select = "";

    curr_widget = NULL;
}
QString& Sistema::normalDecimal(QString &value)
{
    int count = 0;
    for(int i=0; i<value.length(); i++){
        if(QString(value[i]).compare("0") == 0){
            count++;
        }else{
            break;
        }
    }
    value = value.remove(0, count);

    bool hasDot = false;
    for(int i=0; i<value.length(); i++){
        if(QString(value[i]).compare(".") == 0){
            hasDot = true;
            break;
        }
    }
    if(!hasDot){
        if(value.compare("") == 0){
            value = "0";
        }
    }else{
        if(QString(value[0]).compare(".") == 0){
            value = value.insert(0, '0');
        }

        count = 0;
        for(int i=value.length()-1; i>=0; i--){
            if(QString(value[i]).compare("0") == 0){
                count++;
            }else{                
                break;
            }
        }
        value = value.remove(value.length()-count, count);

        count = 0;
        for(int i=value.length()-1; i>=0; i--){
            if(QString(value[i]).compare(".") == 0){
                break;
            }else{
                count++;
            }
        }
        QString round = QString().setNum(value.toDouble(), 'f', count);
        value = round;
    }
    return value;
}

double Sistema::get_igv()
{
    if(igv == 0.0){
        QSqlQuery query;
        QString str_query = "SELECT num FROM igv WHERE moneda_id = " + QString().setNum(moneda_items::SOL) + " ORDER BY fecha DESC LIMIT 1";
        qDebug()<<str_query<<endl;
        if(query.exec(str_query)){
            query.next();
            igv = query.value(0).toDouble();
        }
    }
    return igv;
}
double Sistema::get_dolar()
{
    if(dolar == 0.0){
        QSqlQuery query;
        QString str_query = "SELECT num FROM tipo_cambio WHERE moneda_id = " + QString().setNum(moneda_items::DOLAR) + " ORDER BY fecha DESC LIMIT 1";
        qDebug()<<str_query<<endl;
        if(query.exec(str_query)){
            query.next();
            dolar = query.value(0).toDouble();
        }
    }
    return dolar;
}

double Sistema::get_igv(const QDate& date)
{
    double igv = 0.0;
    QSqlQuery query;
    QString str_query = "SELECT num FROM igv WHERE moneda_id = " + QString().setNum(moneda_items::SOL) + " AND fecha <= '"+date.toString("yyyy-MM-dd")+"'";
    str_query += " ORDER BY fecha DESC LIMIT 1";
    qDebug()<<str_query<<endl;
    if(query.exec(str_query)){
        query.next();
        igv = query.value(0).toDouble();
    }
    return igv;
}
double Sistema::get_dolar(const QDate& date)
{
    double dolar = 0.0;
    QSqlQuery query;
    QString str_query = "SELECT num FROM tipo_cambio WHERE moneda_id = "+QString().setNum(moneda_items::DOLAR)+" AND fecha <= '"+date.toString("yyyy-MM-dd")+"'";
    str_query += " ORDER BY fecha DESC LIMIT 1";
    qDebug()<<str_query<<endl;
    if(query.exec(str_query)){
        query.next();
        dolar = query.value(0).toDouble();
    }
    return dolar;
}
QSqlQuery Sistema::get_id_igv(const QDate &date)
{
    QSqlQuery query;
    QString str_query = "SELECT id, num FROM igv WHERE moneda_id = " + QString().setNum(moneda_items::SOL) + " AND fecha <= '"+date.toString("yyyy-MM-dd")+"'";
    str_query += " ORDER BY fecha DESC LIMIT 1";
    qDebug()<<str_query<<endl;
    if(query.exec(str_query)){

    }
    return query;
}
QSqlQuery Sistema::get_id_dolar(const QDate &date)
{
    QSqlQuery query;
    QString str_query = "SELECT id, num FROM tipo_cambio WHERE moneda_id = "+QString().setNum(moneda_items::DOLAR)+" AND fecha <= '"+date.toString("yyyy-MM-dd")+"'";
    str_query += " ORDER BY fecha DESC LIMIT 1";
    qDebug()<<str_query<<endl;
    if(query.exec(str_query)){

    }
    return query;
}
void Sistema::cpy_q_to_tb(QSqlQuery &q, QTableWidget *tb)
{
    if(!q.isSelect()) {
        qDebug()<<"don't select"<<endl;
        return;
    }else{
        if(q.size()== 0){
            qDebug()<<"no hay datos"<<endl;
            return;
        }else{
        }
    }

    int count= q.record().count(), i= tb->rowCount();

    tb->setColumnCount(count);
    //tb->setHorizontalHeaderLabels(labels);
    tb->setRowCount(i+q.size());

    while(q.next()){
        int count= q.record().count();
        for(int ii= 0; ii<count; ii++){
            QTableWidgetItem* item= new QTableWidgetItem(q.value(ii).toString());
            int flags= Qt::ItemIsDropEnabled|Qt::ItemIsDragEnabled|Qt::ItemIsEnabled| Qt::ItemIsSelectable;
            item->setFlags((Qt::ItemFlags)flags);
            tb->setItem(i, ii, item);;
        }
        i++;

    }

    q.seek(0);
    int columnCount= q.record().count();
    for(int j= 0; j< columnCount; j++){
        QTableWidgetItem* item= new QTableWidgetItem(q.record().fieldName(j));
        tb->setHorizontalHeaderItem(j, item);
    }
}

QString Sistema::parse_query(QVector<QVector<QString> >& vv)
{
    QString str= "";
        if(vv.size()> 0){
            int size= vv[0].size();
            str+= "(";
            str+= ""+vv[0][0]+"";
            for(int j= 1; j< size; j++){
                str+= ", "+ vv[0][j]+"";
            }
            str+= ")";

            for(int i= 1; i< vv.size(); i++){
                int size= vv[i].size();
                str+= ", (";
                str+= ""+vv[i][0]+"";
                for(int j= 1; j< size; j++){
                    str+= ", "+ vv[i][j]+"";
                }
                str+= ")";
            }
        }

    return str;
}

void Sistema::moveRow(QTableWidget *tw, int source, int destiny)
{
    if(!(destiny >= 0 && destiny < tw->rowCount())){
        return;
    }

    for(int i=0; i<tw->columnCount(); i++){
        QTableWidgetItem* item_source= tw->takeItem(source, i);
        QTableWidgetItem* item_destiny= tw->takeItem(destiny, i);
        tw->setItem(source, i, item_destiny);
        tw->setItem(destiny, i, item_source);
    }
    tw->selectRow(destiny);
}
bool Sistema::hasChildren(QFrame *f)
{
    int count= 0;
    foreach (QObject *obj, f->children()) {
        qDebug()<<"i"<<endl;
        if(obj->isWidgetType()){
            QWidget* w= (QWidget*)obj;
            if(w&& w->isVisible()){
                count++;
                break;
            }
        }
    }
    if(count>0){
        return true;
    }else{
        return false;
    }
}

double Sistema::round(double num, int decimals)
{
    double m= pow(10, decimals);

    num*= m;
    num+=0.5;
    num=(double)((int)num);
    num/=m;
    return num;
}
QString Sistema::zeros(int n)
{
    QString zeros;
    for(int i = 0; i < n; i++){
        zeros += "0";
    }
    return zeros;
}
QString& Sistema::align_left(QString &str, int lenght)
{
    int spaces = lenght - str.length();
    for(int i = 0; i < spaces; i++){
        str.insert(str.length(), ' ');
    }
    return str;
}
QString& Sistema::justified(QString& str, int lenght)
{
    int spaces = lenght - str.length();
    for(int i = 0; i < spaces; i++){
        str.insert(0, ' ');
    }
    return str;
}
QString& Sistema::epson_just_descripcion(QString& str, int n)
{        
    if(n > str.length()){
        insert_right_spaces(str, n-str.length());
    }else{
        str = str.mid(0, n);
    }
    return str;
}

QString& Sistema::insert_left_spaces(QString& str, int n)
{
    for(int i = 0; i < n; i++){
        str.insert(0, ' ');
    }
    return str;
}
QString& Sistema::insert_right_spaces(QString& str, int n)
{
    for(int i = 0; i < n; i++){
        str.insert(str.length(), ' ');
    }
    return str;
}
void Sistema::insertImage(QDataStream &out, QString fileName)
{
/*
    out << (qint64)0x1D500000;
    out << (qint64)0x1B3300;
    out << (qint64)0x1B2A00FF03;

    for(int i = 0; i < 36; i++){
        out << (quint64) 281474976710656*256*256-1;
    }
    */

    int width, height;
    png_byte color_type;
    png_byte bit_depth;
    png_bytep *row_pointers;

    QString image_dir;
    {
        QString app_dir = QCoreApplication::applicationDirPath();

        QString cmp_release = app_dir.mid(app_dir.length()-8, 9);
        QString str_rel = "";
        //qDebug() << cmp_release << endl;
        if(cmp_release.compare("/release") == 0){
            str_rel = "/release";
            //qDebug() << str_rel << endl;
        }

        app_dir = app_dir.mid(0, app_dir.length() - str_rel.length());
        app_dir.replace("/","\\");
        app_dir = app_dir;

        image_dir = app_dir;
    }
    image_dir += "\\" + fileName;

    FILE *fp = fopen(QString(image_dir).toStdString().c_str(), "rb");

    qDebug()<<image_dir<<endl;
    png_structp png = png_create_read_struct(PNG_LIBPNG_VER_STRING, NULL, NULL, NULL);
    if(!png) abort();
    qDebug()<<image_dir<<endl;

    png_infop info = png_create_info_struct(png);
    if(!info) abort();
    qDebug()<<image_dir<<endl;

    if(setjmp(png_jmpbuf(png))) abort();
    qDebug()<<"jmpbuf"<<endl;

    png_init_io(png, fp);
    qDebug()<<"print init io"<<endl;

    png_read_info(png, info);
    qDebug()<<"read info"<<endl;


    width      = png_get_image_width(png, info);
    qDebug()<<width<<endl;
    height     = png_get_image_height(png, info);
    qDebug()<<height<<endl;
    color_type = png_get_color_type(png, info);
    bit_depth  = png_get_bit_depth(png, info);

    if(color_type == PNG_COLOR_TYPE_PALETTE)
        png_set_palette_to_rgb(png);

    // PNG_COLOR_TYPE_GRAY_ALPHA is always 8 or 16bit depth.
    if(color_type == PNG_COLOR_TYPE_GRAY && bit_depth < 8)
        png_set_expand_gray_1_2_4_to_8(png);

    if(png_get_valid(png, info, PNG_INFO_tRNS))
        png_set_tRNS_to_alpha(png);

    // These color_type don't have an alpha channel then fill it with 0xff.
    if(color_type == PNG_COLOR_TYPE_RGB ||
            color_type == PNG_COLOR_TYPE_GRAY ||
            color_type == PNG_COLOR_TYPE_PALETTE)
        png_set_filler(png, 0xFF, PNG_FILLER_AFTER);

    if(color_type == PNG_COLOR_TYPE_GRAY ||
            color_type == PNG_COLOR_TYPE_GRAY_ALPHA)
        png_set_gray_to_rgb(png);

    png_read_update_info(png, info);

    row_pointers = (png_bytep*)malloc(sizeof(png_bytep) * height);
    for(int y = 0; y < height; y++) {
        row_pointers[y] = (png_byte*)malloc(png_get_rowbytes(png,info));
    }

    png_read_image(png, row_pointers);

    fclose(fp);

    int mask = 0x80;
    int i = 0;
    int temp = 0;



    //out << (qint64)0x1B40;
    //out << (qint64)0x1D500000;
    //out << (qint64)0x1B3300;
    //out << (qint64)0x1B2A00FF03;
    //out << (qint64)0x1D5770FF;
    //out << (qint64)0x1D500000;
    //out << (qint64)0x1B3300;
    //out << (qint64)0x1B2A00FF00;
    //out << (qint64)0x1D7630006000FF03;


    /*
        out << (qint64)0x1D500000;
        out << (qint64)0x1B3300;
        out << (qint64)0x1B2A00FF03;*/

    /*
        for(int i = 0; i < 36; i++){
            out << (quint64) 281474976710656*256*256-1;
        }
        */

    //  Print image dimensions
/*
    QFile fileImage("npedido.png");
    if (!fileImage.open(QIODevice::ReadOnly)) return;
    QByteArray blob = fileImage.readAll();

    QPixmap image;
    image.loadFromData(blob, "PNG");

    qDebug()<<blob.toBase64()<<endl;
    ui->pushButton_imageLogo->setIcon(image);

    return;

    int width = image.width(), height = image.height();
*/
    unsigned short headerX = ( width + 7) / 8; // width in characters
    unsigned short headerY = height; // height in pixels

    qDebug() << ((qint8)(headerX >> 0) & 0xFF);
    qDebug() << ((qint8)(headerY >> 0) & 0xFF);

    //out << (qint64)0x1B40;
    out << ((qint64)0x1D << 4*14)
           +((qint64)0x76 << 4*12)
           +((qint64)0x30 << 4*10)
           +((qint64)0x01 << 4*8)
           +((qint64)((headerX >> 0) & 0xFF) << 4*6)
           +((qint64)((headerX >> 8) & 0xFF) << 4*4)
           +((qint64)((headerY >> 0) & 0xFF) << 4*2)
           +((qint64)((headerY >> 8) & 0xFF) << 4*0);
    QByteArray array;


    for(int i = 0; i < 4; i++){
        out << (quint64) 281474976710656*256;
    }

    //quint64 sum = 0;
    for (int y = 0; y < height; y++) {
        png_bytep row = row_pointers[y];
        for (int x = 0; x < width; x++) {
            png_bytep px = &(row[x * 4]);
            int value = px[0] + px[1] + px[2];
            if (px[3] < 128) {
                value = 255;
            } else if (value > 384) {
                value = 255;
            } else {
                value = 0;
            }
            value = (value << 8) | value;

            if (value == 0) {
                temp |= mask;
            }

            mask = mask >> 1;

            i++;
            if (i == 8) {
                array.append(temp);
                mask = 0x80;
                i = 0;
                temp = 0;
            }
        }
        if(i != 0) {
        array.append(temp);
        i = 0;
        }
    }



    //out<<(quint64)sum;
    out<<array;
}
QString& Sistema::rightText(QString&& text, int n)
{
    int maxLenght = 0;
    /*
    for(int i = 0; i < v.length(); i++){
        if(v[i].length() > maxLenght){
            maxLenght = v[i].length();
        }
    }
    */
    //maxLenght /= 2;
    maxLenght = n;

    int spaces = maxLenght - text.length();

    insert_left_spaces(text, spaces);

    return text;
}
QString& Sistema::rightText(QString& text, int n)
{
    int maxLenght = 0;
    /*
    for(int i = 0; i < v.length(); i++){
        if(v[i].length() > maxLenght){
            maxLenght = v[i].length();
        }
    }
    */
    //maxLenght /= 2;
    maxLenght = n;

    int spaces = maxLenght - text.length();

    insert_left_spaces(text, spaces);

    return text;
}

QString& Sistema::centerText(QString&& text, int n)
{
    int maxLenght = 0;

    maxLenght = n;

        int unit = (maxLenght - text.length()) % 2;
        int spaces = (maxLenght - text.length())/2;
        insert_left_spaces(text, spaces);
        insert_right_spaces(text, spaces + unit);

    return text;
}
QString& Sistema::centerText(QString& text, int n)
{
    int maxLenght = 0;

    maxLenght = n;

        int unit = (maxLenght - text.length()) % 2;
        int spaces = (maxLenght - text.length())/2;
        insert_left_spaces(text, spaces);
        insert_right_spaces(text, spaces + unit);

    return text;
}

QVector<QString>& Sistema::centerTexts(QVector<QString>& v, int n)
{
    int maxLenght = 0;

    //maxLenght /= 2;
    maxLenght = n;
    for(int i = 0; i < v.length(); i++){
        int count;
        SYSTEM->count_escapeCharacters(v[i], count);
        int str_length = v[i].length() - count;
        int unit = (maxLenght - str_length) % 2;
        int spaces = (maxLenght - str_length)/2;
        insert_left_spaces(v[i], spaces);
        insert_right_spaces(v[i], spaces + unit);
    }

    return v;
}
void Sistema::count_escapeCharacters(QString str, int& count)
{
    count = 0;
    for(int i = 0; i < str.length()-1; i++){
        //qDebug()<<i;
        if(str[i] == QChar(0x001B) && (str[i+1] == QChar(0x4500) || str[i+1] == QChar(0x4501)))
        {
            count+=2;
        }
        //qDebug()<<i;
        if(str[i] == QChar(0x001D) && (str[i+1] == QChar(0x2110) || str[i+1] == QChar(0x2100)))
        {
            count+=2;
        }
        //qDebug()<<i;
    }
}
QVector<QString>& Sistema::rightTexts(QVector<QString>& v, int n)
{
    int maxLenght = 0;

    maxLenght = n;
    for(int i = 0; i < v.length(); ++i){
        //qDebug()<<"i: "<<i;
        int count = 0;
        //qDebug()<<"v[i]: "<<v[i]<<" count: "<<count;
        SYSTEM->count_escapeCharacters(v[i], count);
        //qDebug()<<"count fin";
        int str_length = v[i].length() - count;
        int spaces = maxLenght - str_length;
        //qDebug()<<"v[i]: "<<v[i]<<" count: "<<count;
        //qDebug()<<"str_length: "<<str_length<<" spaces: "<<spaces<<count;
        insert_left_spaces(v[i], spaces);
        //qDebug()<<"left fin";
    }

    return v;
}
void Sistema::fixString(QLineEdit *le)
{   
	int left;
	for (left = 0; left < le->text().length(); left++) {
		if (le->text()[left] != ' ') {
			break;
		}

	}
	le->setText(le->text().mid(left));

    int right;
    for(right = le->text().length()-1; right >=0 ; right--){
        if(le->text()[right]!= ' '){
            break;
        }

    }
    le->setText(le->text().mid(0, right +1));
}
QString& Sistema::fixString(QString& str)
{
	int left;
	for (left = 0; left < str.length(); left++) {
		if (str[left] != ' ') {
			break;
		}

	}
	str = str.mid(left);

	int right;
	for (right = str.length() - 1; right >= 0; right--) {
		if (str[right] != ' ') {
			break;
		}

	}
	str = str.mid(0, right + 1);

    return str;
}

void Sistema::windowCentered(QWidget *w)
{
    QRect rect= QApplication::desktop()->screenGeometry();
    qDebug()<<"x: "<<rect.x()<<endl;
    qDebug()<<"y: "<<rect.y()<<endl;
    qDebug()<<"width: "<<rect.width()<<endl;
    qDebug()<<"height: "<<rect.height()<<endl;
    w->resize(rect.width(), rect.height());
    w->move(0, 0);
}

void Sistema::table_resize_to_contents(QWidget *p, QTableWidget *tb, int visible_rows)
{
    tb->resizeColumnsToContents();
    tb->resizeRowsToContents();

    int columnCount= tb->columnCount();
    int rowCount= visible_rows;

    int new_w=0, new_h=0;
    for(int i= 0; i< columnCount; i++){
        new_w+= tb->columnWidth(i);
    }
    for(int i= 0; i< rowCount; i++){
        new_h+= tb->rowHeight(i);
    }

    int vs_w;

    vs_w= tb->verticalScrollBar()->sizeHint().width();

    int hs_h;
    hs_h= tb->horizontalScrollBar()->sizeHint().height();


    int vh_w= tb->verticalHeader()->sizeHint().width();
    int hh_h= tb->horizontalHeader()->sizeHint().height();

    int width=  (vs_w+vh_w+new_w)+10;
    int height= (hs_h+hh_h+new_h);

    tb->setMinimumWidth(width);    
    tb->setMaximumWidth(width);

    tb->setMinimumHeight(height);
    tb->setMaximumHeight(height);

    tb->setMaximumWidth(99999999);
    tb->setMaximumHeight(99999999);
}

void Sistema::form_disable_widgets(QVector<QWidget*> v)
{
    for(int i = 0; i < v.size(); i++){
        QWidget* widget = v[i];
        foreach(QObject* w, widget->children()){
            if(w && w->isWidgetType()){                
                if(typeid(*w) == typeid(QTableWidget)){
                    for(int i = 0; i < ((QTableWidget*)w)->rowCount(); i++){
                        for(int ii= 0; ii < ((QTableWidget*)w)->columnCount(); ii++){
                            int flags= Qt::ItemIsDropEnabled|Qt::ItemIsDragEnabled|Qt::ItemIsEnabled|Qt::ItemIsSelectable;
                            ((QTableWidget*)w)->item(i, ii)->setFlags((Qt::ItemFlags)flags);
                        }
                    }
                }

                if(typeid(*w) == typeid(QPushButton)){
                    ((QPushButton*)w)->setDisabled(true);
                }

                if(typeid(*w) == typeid(QComboBox)){
                    ((QComboBox*)w)->setDisabled(true);
                }

                if(typeid(*w) == typeid(QLineEdit)){
                    ((QLineEdit*)w)->setReadOnly(true);
                }

                if(typeid(*w) == typeid(QDateTimeEdit)){
                    ((QDateTimeEdit*)w)->setReadOnly(true);
                }

                if(typeid(*w) == typeid(QDoubleSpinBox)){
                    ((QDoubleSpinBox*)w)->setReadOnly(true);
                }
            }
        }
    }
}

QString Sistema::get_mes(int mm)
{
    QString month;
    if(mm==1)month = "Enero";
    if(mm==2)month = "Febrero";
    if(mm==3)month = "Marzo";
    if(mm==4)month = "Abril";
    if(mm==5)month = "Mayo";
    if(mm==6)month = "Junio";
    if(mm==7)month = "Julio";
    if(mm==8)month = "Agosto";
    if(mm==9)month = "Septiembre";
    if(mm==10)month = "Octubre";
    if(mm==11)month = "Noviembre";
    if(mm==12)month = "Diciembre";

    return month;
}

QString Sistema::replace_quotes(const QString &str)
{
    QString s= str;
    s = s.replace(QString("\""), QString("\\\\\\\""));
    s = s.replace(QString("'"), QString("\\\\'"));
    //qDebug()<<s<<endl;
    return s;
}
QString Sistema::replace_quotes_simple(const QString &str)
{
    QString s= str;
    s = s.replace(QString("\""), QString("\\\\\""));
    s = s.replace(QString("'"), QString("\\\\\\'"));
    //qDebug()<<s<<endl;
    return s;
}
void Sistema::set_stylesheet(const QVector<QWidget*>& v, int pos)
{
    for(int i= 0; i<v.size(); i++)
        v[i]->setStyleSheet(ssheet_no_select);
    v[pos]->setStyleSheet(ssheet_select);
}
void Sistema::clear_center_w(QWidget* w)
{    
    QWidget* gridLayout = w->parentWidget();
    if(gridLayout){
        QWidget* scrollArea = gridLayout->parentWidget();
        QWidget* centralWidget = scrollArea->parentWidget();
        QMainWindow* mainw = (QMainWindow*)centralWidget->parentWidget();
        centralWidget->hide();
        centralWidget->setParent(0);
        mainw->setCentralWidget(new QWidget());
    }else{

    }
}

QWidget* Sistema::change_center_w(QWidget* old_w, QWidget* new_w, bool isClose)
{
    curr_widget = new_w;

    if(!old_w){        
        return 0;
    }

    QWidget* temp = old_w->parentWidget();

    if(temp){        
        //QMainWindow* mw = (QMainWindow*)temp->parentWidget()->parentWidget()->parentWidget();
        //mw->statusBar()->addWidget(new QLabel("HOLA MAINWINDOW"));
    }

    QGridLayout* gridLayout = 0;
    foreach(QObject* obj, temp->children()){
        if(obj){
            QWidget* w = (QWidget*)obj;
            if(typeid(*w) == typeid(QGridLayout)){
                gridLayout = (QGridLayout*)w;
                //qDebug()<<typeid(*w).name()<<endl;
            }else{
                //qDebug()<<typeid(*w).name()<<endl;
            }
        }
    }

	if (old_w->isVisible()) old_w->hide();

    bool b = true;
    if(isClose)
        b = old_w->close();
    else
        old_w->hide();

	if (!b) return NULL;

    gridLayout->removeWidget(old_w);
    gridLayout->addWidget(new_w, 0, 1);

	if (old_w->isHidden()) new_w->show();

    return new_w;
}
QWidget* Sistema::set_center_w(QWidget* w, QString styleSheet)
{
    curr_widget = w;

    QWidget* widget= new QWidget;

    QGridLayout* grid= new QGridLayout(widget);
    grid->setHorizontalSpacing(0);
    grid->setVerticalSpacing(0);

        QString ss = styleSheet;
        QWidget* widget_00 = new QWidget;
        widget_00->setStyleSheet(ss);
        QSpacerItem* horizontalSpacer= new QSpacerItem(0, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);
        QHBoxLayout* horizontalLayout= new QHBoxLayout();
        horizontalLayout->addItem(horizontalSpacer);
        grid->addItem(horizontalLayout,0,0);

        grid->addWidget(widget_00,0,0);

        grid->addWidget(w,0,1);

        QWidget* widget_02 = new QWidget;
        widget_02->setStyleSheet(ss);
        QSpacerItem* horizontalSpacer_1= new QSpacerItem(0, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);
        QHBoxLayout* horizontalLayout_1= new QHBoxLayout();
        horizontalLayout_1->addItem(horizontalSpacer_1);
        grid->addItem(horizontalLayout_1,0,2);

        grid->addWidget(widget_02,0,2);

        QWidget* widget_10 = new QWidget;
        widget_10->setStyleSheet(ss);
        QSpacerItem* verticalSpacer= new QSpacerItem(20, 0, QSizePolicy::Minimum, QSizePolicy::Expanding);
        QVBoxLayout* verticalLayout= new QVBoxLayout();
        verticalLayout->addItem(verticalSpacer);
        grid->addItem(verticalLayout,1,0);

        grid->addWidget(widget_10,1,0);

        QWidget* widget_11 = new QWidget;
        widget_11->setStyleSheet(ss);
        QSpacerItem* verticalSpacer_1= new QSpacerItem(20, 0, QSizePolicy::Minimum, QSizePolicy::Expanding);
        QVBoxLayout* verticalLayout_1= new QVBoxLayout();
        verticalLayout_1->addItem(verticalSpacer_1);
        grid->addItem(verticalLayout_1,1,1);

        grid->addWidget(widget_11,1,1);

        QWidget* widget_12 = new QWidget;
        widget_12->setStyleSheet(ss);
        QSpacerItem* verticalSpacer_2= new QSpacerItem(20, 0, QSizePolicy::Minimum, QSizePolicy::Expanding);
        QVBoxLayout* verticalLayout_2= new QVBoxLayout();
        verticalLayout_2->addItem(verticalSpacer_2);
        grid->addItem(verticalLayout_2,1,2);

        grid->addWidget(widget_12,1,2);

    QScrollArea* area = new QScrollArea;
    area->setWidget(widget);
    area->setWidgetResizable(true);

    if(widgets.count() <= 5){
        widgets.push_back(area);
    }else{
        widgets.removeAt(0);
    }

    return area;
}
QMainWindow* Sistema::get_mainw(QWidget *w)
{
    QWidget* widget = w->parentWidget();
    QWidget* scrollArea = widget->parentWidget();
    QWidget* centralWidget = scrollArea->parentWidget();

    return (QMainWindow*)centralWidget->parentWidget();
}
QWidget* Sistema::get_centralw(QWidget *w)
{
    QWidget* widget = w->parentWidget();
    QWidget* scrollArea = widget->parentWidget();
    QWidget* centralWidget = scrollArea->parentWidget();

    return centralWidget;
}
QWidget* Sistema::get_centralw()
{
    QWidget* w = curr_widget;
    if(!w)return 0;

    QWidget* widget = w->parentWidget();
    QWidget* scrollArea = widget->parentWidget();
    QWidget* centralWidget = scrollArea->parentWidget();

    return centralWidget;
}
QString Sistema::build_argument(const QString& cmp_column, const QString &arg)
{
    QStringList list= arg.split(" ", QString::SkipEmptyParts);
    QString r;
    if(list.count()>0)
    {
        list[0] = list[0].replace("\"", "\\\"");
        list[0] = list[0].replace("'", "\'");
        r= " AND "+cmp_column+" LIKE '%"+list[0]+"%'";
        for(int i= 1; i< list.count(); i++){
            list[i] = list[i].replace("\"", "\\\"");
            list[i] = list[i].replace("'", "\'");
            r+= " AND "+cmp_column+" LIKE '%"+list[i]+"%'";
        }
    }
    return r;
}
QString Sistema::multiple_query(QString& query)
{    
    QString r = QString("CALL multiple_query(")+'"'+query+'"'+QString(")");
    //cout<<r.toStdString()<<endl;
    query = QString("CALL multiple_query(")+'"'+query+'"'+QString(")");

    return r;
}

bool Sistema::update_cambio_dolar(QWidget* sender, const QDate& date, double value)
{
    QSqlQuery query_config;
    QString str_query = "(SELECT EXISTS (SELECT '' FROM tipo_cambio WHERE fecha = '"+date.toString("yyyy-MM-dd")+"' AND moneda_item_id = "+QString().setNum(items::DOLAR)+"))"
                        " UNION ALL (SELECT id FROM tipo_cambio WHERE fecha = '"+date.toString("yyyy-MM-dd")+"' AND moneda_item_id = "+QString().setNum(items::DOLAR)+")";

    if(query_config.exec(str_query)){
        query_config.next();
    }else{
        QMessageBox::critical(sender, "Error", "Ocurrio un problema inesperado.", "Ok");
        return false;
    }

    QString num;
    num.setNum(value);

    QString str_fecha = date.toString("yyyy-MM-dd");

    query_config.seek(0);
    if(query_config.value(0).toString() == "0"){
        str_query = "INSERT INTO tipo_cambio(moneda_item_id, num, fecha)VALUES";

        str_query += QString()+"("+QString().setNum(items::DOLAR)+", "+num+", '"+str_fecha+"')&&END_QUERY&&";
    }else{
        str_query = "INSERT INTO tipo_cambio(id, moneda_item_id, num, fecha)VALUES";

        query_config.seek(1);
        str_query += QString()+"("+query_config.value(0).toString()+", "+QString().setNum(items::DOLAR)+", "+num+", '"+str_fecha+"')";
        str_query += " ON DUPLICATE KEY UPDATE id = VALUES(id), moneda_item_id=VALUES(moneda_item_id), num=VALUES(num), fecha=VALUES(fecha)&&END_QUERY&&";
    }

    multiple_query(str_query);

    qDebug()<<str_query<<endl;
    if(query_config.exec(str_query)){
        QMessageBox::information(sender, "Información", "Se guardo con éxito.", "Ok");
        return true;
    }else{
        QMessageBox::critical(sender, "Error", "Ocurrio un problema inesperado.", "Ok");
        return false;
    }
}
bool Sistema::update_igv(QWidget* sender, const QDate& date, double value)
{
    QSqlQuery query_config;
    QString str_query = "(SELECT EXISTS (SELECT '' FROM igv LIMIT 1))"
                        " UNION ALL (SELECT id FROM igv WHERE fecha = '"+date.toString("yyyy-MM-dd")+"')";

    if(query_config.exec(str_query)){
        query_config.next();
    }else{
        QMessageBox::critical(sender, "Error", "Ocurrio un problema inesperado.", "Ok");
        return false;
    }

    QString num;
    num.setNum(value);

    QString str_fecha = date.toString("yyyy-MM-dd");

    if(query_config.value(0).toString() == "0"){
        str_query = "INSERT INTO igv(num, fecha)VALUES";

        str_query += QString()+"("+num+", '"+str_fecha+"')&&END_QUERY&&";

    }else{
        str_query = "INSERT INTO igv(id, num, fecha)VALUES";

        str_query += QString()+"("+query_config.value(0).toString()+", "+num+", '"+str_fecha+"')";
        str_query += " ON DUPLICATE KEY UPDATE id = VALUES(id), num=VALUES(num), fecha=VALUES(fecha)&&END_QUERY&&";
    }

    multiple_query(str_query);

    qDebug()<<str_query<<endl;
    if(query_config.exec(str_query)){
        QMessageBox::information(sender, "Información", "Se guardo con éxito.", "Ok");
        return true;
    }else{
        QMessageBox::critical(sender, "Error", "Ocurrio un problema inesperado.", "Ok");
        return false;
    }
}

void Sistema::table_button_up(QTableWidget *tableWidget)
{
    QTableWidgetItem* item= tableWidget->currentItem();
    if(item){
        int column = item->column();
        int row_source= tableWidget->currentRow();
        int row_destiny= tableWidget->currentRow()-1;

        if(row_source == 0){
            tableWidget->setCurrentItem(tableWidget->item(row_source, column));
            tableWidget->item(row_source, column)->setSelected(true);
            tableWidget->setFocus(Qt::TabFocusReason);
            return;
        }

        for(int i=0; i<tableWidget->columnCount(); i++){
            QTableWidgetItem* item_source= tableWidget->takeItem(row_source, i);
            QTableWidgetItem* item_destiny= tableWidget->takeItem(row_destiny, i);
            tableWidget->setItem(row_source, i, item_destiny);
            tableWidget->setItem(row_destiny, i, item_source);
        }
        tableWidget->setCurrentItem(tableWidget->item(row_destiny, column));
        tableWidget->item(row_destiny, column)->setSelected(true);
        tableWidget->setFocus(Qt::TabFocusReason);
    }
}
void Sistema::table_button_down(QTableWidget *tableWidget)
{
    QTableWidgetItem* item = tableWidget->currentItem();
    if(item){
        int column = item->column();
        int row_source = tableWidget->currentRow();
        int row_destiny = tableWidget->currentRow()+1;

        if(row_source == tableWidget->rowCount()-1){
            tableWidget->setCurrentItem(tableWidget->item(row_source, column));
            tableWidget->item(row_source, column)->setSelected(true);
            tableWidget->setFocus(Qt::TabFocusReason);
            return;
        }

        for(int i=0; i<tableWidget->columnCount(); i++){
            QTableWidgetItem* item_source = tableWidget->takeItem(row_source, i);
            QTableWidgetItem* item_destiny = tableWidget->takeItem(row_destiny, i);
            tableWidget->setItem(row_source, i, item_destiny);
            tableWidget->setItem(row_destiny, i, item_source);
        }
        tableWidget->setCurrentItem(tableWidget->item(row_destiny, column));
        tableWidget->item(row_destiny, column)->setSelected(true);
        tableWidget->setFocus(Qt::TabFocusReason);
    }
}
void Sistema::table_button_borrar(QTableWidget *tableWidget)
{
    QTableWidgetItem* item = tableWidget->currentItem();
    if(!item)return;
    int row = item->row();
    int column = item->column();
    tableWidget->removeRow(row);
    int rowCount = tableWidget->rowCount();

    if(row >= 0){
        if(row > 0){
            tableWidget->setCurrentItem(tableWidget->item(row-1, column));
            tableWidget->item(row-1, column)->setSelected(true);
            tableWidget->setFocus(Qt::TabFocusReason);
        }
    }
}
QString Sistema::get_tipo_documento(int tipo)
{
    QString str_tipo;
    /*
    if(tipo == tipo_documento::REGISTRO_SIN_DOCUMENTO)str_tipo = STR_REG_SIN_DOC;
    if(tipo == tipo_documento::BOLETA)str_tipo = STR_BOLETA;
    if(tipo == tipo_documento::FACTURA)str_tipo = STR_FACTURA;
    if(tipo == tipo_documento::NOTA_PEDIDO)str_tipo = STR_NOTA_DE_PEDIDO;
    if(tipo == tipo_documento::GUIA_REMISION_REMITENTE)str_tipo = STR_GUIA;
    if(tipo == tipo_documento::COTIZACION)str_tipo = STR_COTIZACION;
    if(tipo == tipo_documento::NOTA_CREDITO)str_tipo = STR_NOTA_DE_CREDITO;
    if(tipo == tipo_documento::NOTA_DEBITO)str_tipo = STR_NOTA_DE_DEBITO;
    if(tipo == tipo_documento::FLETE)str_tipo = STR_FLETE;
    if(tipo == tipo_documento::ORDEN)str_tipo = STR_ORDEN;
    if(tipo == tipo_documento::SALDO)str_tipo = STR_SALDO;
    */

    return str_tipo;
}

int Sistema::get_tipo_documento(const QString str_tipo)
{
    int tipo;
    /*
    if(str_tipo.compare(STR_REG_SIN_DOC) == 0)tipo = tipo_documento::REGISTRO_SIN_DOCUMENTO;
    if(str_tipo.compare(STR_BOLETA) == 0)tipo = tipo_documento::BOLETA;
    if(str_tipo.compare(STR_FACTURA) == 0)tipo = tipo_documento::FACTURA;
    if(str_tipo.compare(STR_NOTA_DE_PEDIDO) == 0)tipo = tipo_documento::NOTA_PEDIDO;
    if(str_tipo.compare(STR_GUIA) == 0)tipo = tipo_documento::GUIA_REMISION_REMITENTE;
    if(str_tipo.compare(STR_COTIZACION) == 0)tipo = tipo_documento::COTIZACION;
    if(str_tipo.compare(STR_NOTA_DE_CREDITO) == 0)tipo = tipo_documento::NOTA_CREDITO;
    if(str_tipo.compare(STR_NOTA_DE_DEBITO) == 0)tipo = tipo_documento::NOTA_DEBITO;
    if(str_tipo.compare(STR_FLETE) == 0)tipo = tipo_documento::FLETE;
    if(str_tipo.compare(STR_ORDEN) == 0)tipo = tipo_documento::ORDEN;
    if(str_tipo.compare(STR_SALDO) == 0)tipo = tipo_documento::SALDO;
*/
    return tipo;
}
/**
 * Helper function. Removes all layout items within the given @a layout
 * which either span the given @a row or @a column. If @a deleteWidgets
 * is true, all concerned child widgets become not only removed from the
 * layout, but also deleted.
 */
void Sistema::remove(QGridLayout *layout, int row, int column, bool deleteWidgets) {
    // We avoid usage of QGridLayout::itemAtPosition() here to improve performance.
    for (int i = layout->count() - 1; i >= 0; i--) {
        int r, c, rs, cs;
        layout->getItemPosition(i, &r, &c, &rs, &cs);
        if ((r <= row && r + rs - 1 >= row) || (c <= column && c + cs - 1 >= column)) {
            // This layout item is subject to deletion.
            if(layout){
                QLayoutItem *item = layout->takeAt(i);
                if (deleteWidgets) {
                    deleteChildWidgets(item);
                }
                delete item;
            }
        }
    }
}
void Sistema::set_pushButton_css(QGridLayout *layout, QString text
                                 , int row, int column, QFont font, QString color, QString bg_color)
{
    QLayoutItem *item = layout->itemAtPosition(row, column);
    if(!item){
        return;
    }
    QPushButton* w = (QPushButton*)item->widget();
    if(!w){
        return;
    }
    w->setText(text);
    w->setFont(font);
    w->setStyleSheet("QPushButton{ color: " + color + "; background-color: " + bg_color + "; }");
}
void Sistema::set_toolButton_css(QGridLayout *layout, QString text
                                 , int row, int column, QFont font, QString color, QString bg_color)
{
    QLayoutItem *item = layout->itemAtPosition(row, column);
    if(!item){
        return;
    }
    QToolButton* w = (QToolButton*)item->widget();
    if(!w){
        return;
    }
    w->setText(text);
    w->setFont(font);
    w->setStyleSheet("QToolButton{ color: " + color + "; background-color: " + bg_color + "; }");
}

QToolButton* Sistema::return_tb(QGridLayout *layout
                                 , int row, int column)
{
    QLayoutItem *item = layout->itemAtPosition(row, column);
    if(!item){
        return 0;
    }
    QToolButton* w = (QToolButton*)item->widget();
    if(!w){
        return w;
    }
    return 0;
}
QString Sistema::extract_background_color(QString styleSheet)
{
    int from = styleSheet.indexOf("background-color");
    int to = styleSheet.indexOf(";", from);

    return styleSheet.mid(from+17, to-(from+17)).simplified();
}
QString Sistema::extract_color(QString styleSheet)
{
    int from = styleSheet.indexOf("color");
    int to = styleSheet.indexOf(";", from);

    QString token = styleSheet.mid(from-1, 1);
    if(token.compare("-") == 0){
        from = styleSheet.indexOf("color", from + 1);
        to = styleSheet.indexOf(";", from);
    }

    return styleSheet.mid(from+6, to-(from+6)).simplified();
}
/**
 * Helper function. Deletes all child widgets of the given layout @a item.
 */
void Sistema::deleteChildWidgets(QLayoutItem *item) {
    if (item->layout()) {
        // Process all child items recursively.
        for (int i = 0; i < item->layout()->count(); i++) {
            deleteChildWidgets(item->layout()->itemAt(i));
        }        
    }

    delete item->widget();
    //delete item->widget();
}

/**
 * Removes all layout items on the given @a row from the given grid
 * @a layout. If @a deleteWidgets is true, all concerned child widgets
 * become not only removed from the layout, but also deleted. Note that
 * this function doesn't actually remove the row itself from the grid
 * layout, as this isn't possible (i.e. the rowCount() and row indices
 * will stay the same after this function has been called).
 */
void Sistema::removeRow(QGridLayout *layout, int row, bool deleteWidgets) {
    remove(layout, row, -1, deleteWidgets);
    layout->setRowMinimumHeight(row, 0);
    layout->setRowStretch(row, 0);
}

/**
 * Removes all layout items on the given @a column from the given grid
 * @a layout. If @a deleteWidgets is true, all concerned child widgets
 * become not only removed from the layout, but also deleted. Note that
 * this function doesn't actually remove the column itself from the grid
 * layout, as this isn't possible (i.e. the columnCount() and column
 * indices will stay the same after this function has been called).
 */
void Sistema::removeColumn(QGridLayout *layout, int column, bool deleteWidgets) {
    remove(layout, -1, column, deleteWidgets);
    layout->setColumnMinimumWidth(column, 0);
    layout->setColumnStretch(column, 0);
}
bool Sistema::start_transaction()
{
    QString str_query = "START TRANSACTION";
    QSqlQuery query;

    qDebug()<<str_query<<endl;
    if(query.exec(str_query)){
        return true;
    }else{
        return false;
    }
}
bool Sistema::commit()
{
    QString str_query = "COMMIT";
    QSqlQuery query;

    qDebug()<<str_query<<endl;
    if(query.exec(str_query)){
        return true;
    }else{
        return false;
    }
}
bool Sistema::rollback()
{
    QString str_query = "ROLLBACK";
    QSqlQuery query;

    qDebug()<<str_query<<endl;
    if(query.exec(str_query)){
        return true;
    }else{
        return false;
    }
}
bool Sistema::confirmar_admin(QString nombre, QString pass)
{
    QString str_query = "";
    QSqlQuery query;
    str_query += "SELECT 1 FROM persona";
    str_query += " JOIN persona_has_usuario per_h_u ON per_h_u.persona_cod = persona.cod";
    str_query += " JOIN usuario ON per_h_u.usuario_id = usuario.id";
    str_query += " WHERE persona.tipo_item_nombre = 'Administrador'";
    //str_query += " WHERE (persona.tipo_item_nombre = 'Administrador'";
    //str_query += " OR persona.tipo_item_nombre = 'Master')";
    //str_query += " AND usuario.nombre COLLATE UTF8_GENERAL_CI = '" + nombre + "'";
    str_query += " AND usuario.pass = '" + pass + "'";

    qDebug()<<str_query<<endl;
    if(query.exec(str_query)){
        if(query.next()){
            qDebug()<<query.value(0).toInt()<<endl;
            bool r = false;
            if(query.value(0).toInt() == 1)
                r = true;
            return r;
        }else{
            return false;
        }
    }else{
        return false;
    }
}
bool Sistema::confirmar_my_pass(QString nombre, QString pass)
{
    QString str_query = "";
    QSqlQuery query;
    str_query += "SELECT 1 FROM persona";
    str_query += " JOIN persona_has_usuario per_h_u ON per_h_u.persona_cod = persona.cod";
    str_query += " JOIN usuario ON per_h_u.usuario_id = usuario.id";
    str_query += " WHERE usuario.nombre COLLATE UTF8_GENERAL_CI = '"+nombre+"'";
    str_query += " AND usuario.pass = '" + pass + "'";

    qDebug()<<str_query<<endl;
    if(query.exec(str_query)){
        if(query.next()){
            qDebug()<<query.value(0).toInt()<<endl;
            bool r = false;
            if(query.value(0).toInt() == 1)
                r = true;
            return r;
        }else{
            return false;
        }
    }else{
        return false;
    }
}

void Sistema::epson_lineFeed(QDataStream& out)
{
    out << 10;
}
void Sistema::epson_linesFeed(QDataStream& out, int n)
{

}
void Sistema::epson_printText(QDataStream& out, QString str)
{
    for(int i = 0; i < str.length(); i++){
        bool isTilde = false;
        // ñ
        if(str[i] == QString("ñ")[0]){
            out << QChar(164); isTilde = true;
        }
        // Ñ
        //qDebug()<<"str[i]: "<<str[i];
        //qDebug()<<"QString(): "<<QString("Ñ")[0];
        if(str[i] == QString("Ñ")[0]){
            out << QChar(165); isTilde = true;
        }
        // á
        if(str[i] == QString("á")[0]){
            out << QChar(160); isTilde = true;
        }
        // Á
        if(str[i] == QString("Á")[0]){
            out << QChar(181); isTilde = true;
        }
        // é
        if(str[i] == QString("é")[0]){
            out << QChar(130); isTilde = true;
        }
        // É
        if(str[i] == QString("É")[0]){
            out << QChar(144); isTilde = true;
        }
        // í
        if(str[i] == QString("í")[0]){
            out << QChar(161); isTilde = true;
        }
        // Í
        if(str[i] == QString("Í")[0]){
            out << QChar(214); isTilde = true;
        }
        // ó
        if(str[i] == QString("ó")[0]){
            out << QChar(162); isTilde = true;
        }
        // Ó
        if(str[i] == QString("Ó")[0]){
            out << QChar(224); isTilde = true;
        }
        // ú
        if(str[i] == QString("ú")[0]){
            out << QChar(163); isTilde = true;
        }
        // Ú
        if(str[i] ==QString("Ú")[0]){
            out << QChar(233); isTilde = true;
        }
        if(!isTilde)
            out << str[i];
        /*bool isTilde = false;
        // ñ
        if(str[i] == QString("\u00f1")[0]){
            out << QChar(164); isTilde = true;
        }
        // Ñ
        qDebug()<<"str[i]: "<<str[i];
        qDebug()<<"QString(): "<<QString("Ñ")[0];
        if(str[i] == QString("\u00d1")[0]){
            out << QChar(165); isTilde = true;
        }
        // á
        if(str[i] == QString("\u00e1")[0]){
            out << QChar(160); isTilde = true;
        }
        // Á
        if(str[i] == QString("\u00c1")[0]){
            out << QChar(181); isTilde = true;
        }
        // é
        if(str[i] == QString("\u00e9")[0]){
            out << QChar(130); isTilde = true;
        }
        // É
        if(str[i] == QString("\u00c9")[0]){
            out << QChar(144); isTilde = true;
        }
        // í
        if(str[i] == QString("\u00ed")[0]){
            out << QChar(161); isTilde = true;
        }
        // Í
        if(str[i] == QString("\\u00cd")[0]){
            out << QChar(214); isTilde = true;
        }
        // ó
        if(str[i] == QString("\u00f3")[0]){
            out << QChar(162); isTilde = true;
        }
        // Ó
        if(str[i] == QString("\u00d3")[0]){
            out << QChar(224); isTilde = true;
        }
        // ú
        if(str[i] == QString("\u00fa")[0]){
            out << QChar(163); isTilde = true;
        }
        // Ú
        if(str[i] ==QString("\u00da")[0]){
            out << QChar(233); isTilde = true;
        }
        if(!isTilde)
            out << str[i];*/
    }
}
void Sistema::epson_paperCut(QDataStream& out)
{
    out << (qint64)0x001D5601;
}
void Sistema::epson_drawer(QDataStream& out)
{
    out << (qint64)0x1B700025FA;
}
QString Sistema::generate_cbc_value(double val, int moneda)
{
    QString str_val = QString().setNum(val, ' ', 2);
    int posDot = str_val.indexOf(".");
    str_val = str_val.mid(0, posDot);

    QString str_total;
    qDebug()<<str_val<<endl;
    if(str_val.length() == 1){
        str_total = generate_unidades(QString(str_val[0]));
    }
    if(str_val.length() == 2){
        str_total = generate_decenas(str_val);
    }
    if(str_val.length() == 3){
        str_total = generate_centenas(str_val);
    }
    if(str_val.length() == 4){
        QString str_uDMillar = "";
        if(str_val[0] == "1"){
            str_uDMillar = "UN";
        }else{
            str_uDMillar = generate_unidades(QString(str_val[0]));
        }

        if(generate_centenas(str_val.mid(1,3)).compare("") == 0){
            str_total = str_uDMillar + " MIL";
        }else{
            str_total = str_uDMillar + " MIL "+generate_centenas(str_val.mid(1,3));
        }
    }
    if(str_val.length() == 5){
        if(generate_centenas(str_val.mid(2,3)).compare("") == 0){
            str_total = generate_decenas(str_val.mid(0,2)) + " MIL";
        }else{
            str_total = generate_decenas(str_val.mid(0,2)) + " MIL "+generate_centenas(str_val.mid(2,3));
        }
    }
    if(str_val.length() == 6){
        if(generate_centenas(str_val.mid(3,3)).compare("") == 0){
            str_total = generate_centenas(str_val.mid(0,3)) + " MIL";
        }else{
            str_total = generate_centenas(str_val.mid(0,3)) + " MIL "+generate_centenas(str_val.mid(3,3));
        }
    }
    // TERMINAR
    if(str_val.length() == 7){
        QString str_uDMillon = "";
        if(str_val[0] == "1"){
            str_uDMillon = "UN";
        }else{
            str_uDMillon = generate_unidades(QString(str_val[0]));
        }
        if(generate_centenas(str_val.mid(1,3)).compare("") == 0){
            str_total = str_uDMillon + " MIL";
        }else{
            str_total = str_uDMillon + " MIL "+generate_centenas(str_val.mid(1,3));
        }
    }
    if(str_val.length() == 8){

    }
    if(str_val.length() == 9){

    }
    if(str_val.length() == 10){

    }
    if(moneda == 0)
        return "SON "+str_total + " Y "+QString().setNum(val, ' ', 2).mid(str_val.length()+1, 2)+"/100 SOLES";
    else
        return "SON "+str_total + " Y "+QString().setNum(val, ' ', 2).mid(str_val.length()+1, 2)+"/100 DOLARES AMERICANOS";
}
QString Sistema::generate_unidades(QString num)
{
    if(num == "0"){
        return "CERO";
    }
    if(num == "1"){
        return "UNO";
    }
    if(num == "2"){
        return "DOS";
    }
    if(num == "3"){
        return "TRES";
    }
    if(num == "4"){
        return "CUATRO";
    }
    if(num == "5"){
        return "CINCO";
    }
    if(num == "6"){
        return "SEIS";
    }
    if(num == "7"){
        return "SIETE";
    }
    if(num == "8"){
        return "OCHO";
    }
    if(num == "9"){
        return "NUEVE";
    }
    return "";
}
QString Sistema::generate_decenas(QString num)
{
    if(num.compare("10") == 0){
        return "DIEZ";
    }
    if(num.compare("11") == 0){
        return "ONCE";
    }
    if(num.compare("12") == 0){
        return "DOCE";
    }
    if(num.compare("13") == 0){
        return "TRECE";
    }
    if(num.compare("14") == 0){
        return "CATORCE";
    }
    if(num.compare("15") == 0){
        return "QUINCE";
    }
    if(num.compare("16") == 0){
        return "DIECISEIS";
    }
    if(num.compare("17") == 0){
        return "DIECISIETE";
    }
    if(num.compare("18") == 0){
        return "DIECIOCHO";
    }
    if(num.compare("19") == 0){
        return "DIECINUEVE";
    }
    if(num[0] == "2"){
        if(num[1] == "0"){
            return "VEINTE";

        }else{
            return "VEINTI"+generate_unidades(QString(num[1]));
        }
    }
    if(num[0] == "3"){
        if(num[1] == "0"){
            return "TREINTA";
        }else{
            return "TREINTA Y "+generate_unidades(QString(num[1]));
        }
    }
    if(num[0] == "4"){
        if(num[1] == "0"){
            return "CUARENTA";
        }else{
            return "CUARENTA Y "+generate_unidades(QString(num[1]));
        }
    }
    if(num[0] == "5"){
        if(num[1] == "0"){
            return "CINCUENTA";
        }else{
            return "CINCUENTA Y "+generate_unidades(QString(num[1]));
        }
    }
    if(num[0] == "6"){
        if(num[1] == "0"){
            return "SESENTA";
        }else{
            return "SESENTA Y "+generate_unidades(QString(num[1]));
        }
    }
    if(num[0] == "7"){
        if(num[1] == "0"){
            return "SETENTA";
        }else{
            return "SETENTA Y "+generate_unidades(QString(num[1]));
        }
    }
    if(num[0] == "8"){
        if(num[1] == "0"){
            return "OCHENTA";
        }else{
            return"OCHENTA Y "+generate_unidades(QString(num[1]));
        }
    }
    if(num[0] == "9"){
        if(num[1] == "0"){
            return "NOVENTA";
        }else{
            return "NOVENTA Y "+generate_unidades(QString(num[1]));
        }
    }
    if(num[0] == "0"){
        if(num[1] == "0")
            return "";
        else
            return generate_unidades(num.mid(1, 1));
    }
    return "";
}
QString Sistema::generate_centenas(QString num)
{
    if(num.compare("100") == 0){
        return "CIEN";
    }else{
        if(num[0] == "0"){
            if(num[1] == "0"){
                if(num[2] == "0"){
                    return "";
                }
                else
                    return generate_unidades(num.mid(2, 1));
            }else{
                return generate_decenas(num.mid(1, 2));
            }
        }

        if(num[0] == "1"){
            return "CIENTO "+generate_decenas(num.mid(1, 2));
        }
        if(num[0] == "2"){
            return "DOSCIENTOS "+generate_decenas(num.mid(1, 2));
        }
        if(num[0] == "3"){
            return "TRESCIENTOS "+generate_decenas(num.mid(1, 2));
        }
        if(num[0] == "4"){
            return "CUATROCIENTOS "+generate_decenas(num.mid(1, 2));
        }
        if(num[0] == "5"){
            return "QUINIENTOS "+generate_decenas(num.mid(1, 2));
        }
        if(num[0] == "6"){
            return "SEISCIENTOS "+generate_decenas(num.mid(1, 2));
        }
        if(num[0] == "7"){
            return "SETECIENTOS "+generate_decenas(num.mid(1, 2));
        }
        if(num[0] == "8"){
            return "OCHOCIENTOS "+generate_decenas(num.mid(1, 2));
        }
        if(num[0] == "9"){
            return "NOVECIENTOS "+generate_decenas(num.mid(1, 2));
        }
    }
    return "";
}
bool Sistema::resumen_boleta(QString id, QString note, QString numero
                             , QDateTime fecha_resumen, QDateTime fecha_emision
                             , QVector<QString> v_tipo_codigo, QVector<double> v_total
                             , QVector<QString> v_serie, QVector<QString> v_numero
                             , QVector<QString> v_codigo, QVector<QString> v_conditionCode
                             , QVector<QString> v_exoneradas, QVector<QString> v_inafectas
                             , QVector<QString> v_cargos, QVector<double> v_icbper)
{
    QString str_ruc, str_razon, nombre_comercial, mi_direccion, mi_telefono, mi_email, departamento, distrito, provincia, ubigeo;
    if(SYSTEM->sistema == SYSTEM->BENITA_CAYMA){
        str_ruc = "20603780923";
        str_razon = "RESTAURANT LA ESQUINA DE LA BENITA E.I.R.L.";
        nombre_comercial = "-";
        mi_direccion = "AV. EL EJERCITO NRO. 913 RES. QUINTA GAMERO (CRUCE AVENIDA EJERCITO CON AVENIDA CAYMA) AREQUIPA - AREQUIPA - CAYMA";
        mi_telefono = "054-299956 958798459";
        mi_email = "-";
        departamento = "AREQUIPA";
        distrito = "AREQUIPA";
        provincia = "CAYMA";
        ubigeo = "040103";

    }else{
        if(SYSTEM->sistema == SYSTEM->AGUSTINA_MIRAFLORES){
            str_ruc = "20605340360";
            str_razon = "RESTAURANT AGUSTINA TRADICION E.I.R.L.";
            nombre_comercial = "-";
            mi_direccion = "AV. SAN MARTIN NRO. 701 (ESQUINA AVENIDA PROGRESO-PARQUE MAYTA CA) AREQUIPA - AREQUIPA - MIRAFLORES";
            mi_telefono = "054-234261 958798459";
            mi_email = "-";
            departamento = "AREQUIPA";
            distrito = "AREQUIPA";
            provincia = "MIRAFLORES";
            ubigeo = "040110";
        }else{
            if(SYSTEM->sistema == SYSTEM->MORENA_MIRAFLORES){
                str_ruc = "20603638744";
                str_razon = "RESTAURANT SEÑORA MORENA E.I.R.L.";
                nombre_comercial = "-";
                mi_direccion = "AV. SAN MARTIN NRO. 629 PT MIRAFLORES AREQUIPA - AREQUIPA - MIRAFLORES";
                mi_telefono = "054-775863";
                mi_email = "-";
                departamento = "AREQUIPA";
                distrito = "AREQUIPA";
                provincia = "MIRAFLORES";
                ubigeo = "040110";
            }else{

            }
        }
    }

    QString fileName_xml = str_ruc+"-RC-"+fecha_resumen.toString("yyyyMMdd")+"-"+numero+".XML";

    QFile file(fileName_xml);
    if(file.exists()){
        return true;
    }
    if(!file.open(QIODevice::WriteOnly | QIODevice::Text)){
        return false;
    }

    QString textXML;
    textXML += "<?xml version=\"1.0\" encoding=\"utf-8\"?>\n";
    textXML += "<SummaryDocuments";
    textXML += " xmlns=\"urn:sunat:names:specification:ubl:peru:schema:xsd:SummaryDocuments-1\"";
    textXML += " xmlns:cac=\"urn:oasis:names:specification:ubl:schema:xsd:CommonAggregateComponents-2\"";
    textXML += " xmlns:cbc=\"urn:oasis:names:specification:ubl:schema:xsd:CommonBasicComponents-2\"";
    textXML += " xmlns:ds=\"http://www.w3.org/2000/09/xmldsig#\"";
    textXML += " xmlns:ext=\"urn:oasis:names:specification:ubl:schema:xsd:CommonExtensionComponents-2\"";
    textXML += " xmlns:sac=\"urn:sunat:names:specification:ubl:peru:schema:xsd:SunatAggregateComponents-1\">\n";
    textXML += "<ext:UBLExtensions>\n";
    textXML += "<ext:UBLExtension>\n";
    textXML += "<ext:ExtensionContent>\n";
    textXML += "</ext:ExtensionContent>\n";
    textXML += "</ext:UBLExtension>\n";
    textXML += "</ext:UBLExtensions>\n";
    textXML += "<cbc:UBLVersionID>2.0</cbc:UBLVersionID>\n";
    textXML += "<cbc:CustomizationID>1.0</cbc:CustomizationID>\n";
    textXML += "<cbc:ID>RC-"+fecha_emision.toString("yyyyMMdd")+"-"+numero+"</cbc:ID>\n";
    textXML += "<cbc:ReferenceDate>"+fecha_resumen.toString("yyyy-MM-dd")+"</cbc:ReferenceDate>\n";
    textXML += "<cbc:IssueDate>"+fecha_emision.toString("yyyy-MM-dd")+"</cbc:IssueDate>\n";
    // note = CONSOLIDADO DE BOLETAS DE VENTA
    textXML += " <cbc:Note><![CDATA["+note+"]]></cbc:Note>\n";
    textXML += "<cac:Signature>\n";
    textXML += "<cbc:ID>SRC-"+fecha_emision.toString("yyyyMMdd")+"-"+numero+"</cbc:ID>\n";
    textXML += "<cac:SignatoryParty>\n";
    textXML += "<cac:PartyIdentification>\n";
    textXML += "<cbc:ID>"+str_ruc+"</cbc:ID>\n";
    textXML += "</cac:PartyIdentification>\n";
    textXML += "<cac:PartyName>\n";
    textXML += "<cbc:Name><![CDATA[SUNAT]]></cbc:Name>\n";
    textXML += "</cac:PartyName>\n";
    textXML += "</cac:SignatoryParty>\n";
    textXML += "<cac:DigitalSignatureAttachment>\n";
    textXML += "<cac:ExternalReference>\n";
    textXML += "<cbc:URI>#SRC-"+fecha_resumen.toString("yyyyMMdd")+"-"+numero+"</cbc:URI>\n";
    textXML += "</cac:ExternalReference>\n";
    textXML += "</cac:DigitalSignatureAttachment>\n";
    textXML += "</cac:Signature>\n";
    textXML += "<cac:AccountingSupplierParty>\n";
    textXML += "<cbc:CustomerAssignedAccountID>"+str_ruc+"</cbc:CustomerAssignedAccountID>\n";
    textXML += "<cbc:AdditionalAccountID>6</cbc:AdditionalAccountID>\n";
    textXML += "<cac:Party>\n";
    textXML += "<cac:PartyLegalEntity>\n";
    textXML += "<cbc:RegistrationName><![CDATA["+str_razon+"]]></cbc:RegistrationName>\n";
    textXML += "</cac:PartyLegalEntity>\n";
    textXML += "</cac:Party>\n";
    textXML += "</cac:AccountingSupplierParty>\n";

    for(int i=0; i < v_tipo_codigo.size(); i++){
        textXML += "<sac:SummaryDocumentsLine>\n";
        textXML += "<cbc:LineID>"+QString().setNum(i+1)+"</cbc:LineID>\n";
        textXML += "<cbc:DocumentTypeCode>"+v_tipo_codigo[i]+"</cbc:DocumentTypeCode>\n";
        textXML += "<cbc:ID>"+v_serie[i]+"-"+v_numero[i]+"</cbc:ID>\n";
        textXML += "<cac:AccountingCustomerParty>\n";

        textXML += "<cbc:CustomerAssignedAccountID>"+v_codigo[i]+"</cbc:CustomerAssignedAccountID>\n";
        if(v_codigo[i].length() == 0)
            textXML += "<cbc:AdditionalAccountID>0</cbc:AdditionalAccountID>\n";
        if(v_codigo[i].length() == 8)
            textXML += "<cbc:AdditionalAccountID>1</cbc:AdditionalAccountID>\n";
        if(v_codigo[i].length() == 11)
            textXML += "<cbc:AdditionalAccountID>6</cbc:AdditionalAccountID>\n";
        textXML += "</cac:AccountingCustomerParty>\n";
        textXML += "<cac:Status>\n";
        // 1 - Adicionar = Se usará para nuevos documentos que no han sido informados
        //, 2 - Modificar = Debe utilizarse en el supuesto de documentos ya informados sobre los
        //que se modificará algún dato. No es modificable el tipo, serie y número del
        //documento informado.
        //y 3 - Anulado = Aplicable a documentos informados que no ha sido otorgado al
        //adquiriente o usuario, de lo contrario la anulación de la operación deberá
        //sustentarse mediante Nota de Crédito.

        textXML += "<cbc:ConditionCode>"+v_conditionCode[i]+"</cbc:ConditionCode>\n";
        textXML += "</cac:Status>\n";

        textXML += "<sac:TotalAmount currencyID=\"PEN\">"+QString().setNum(v_total[i], ' ', 2)+"</sac:TotalAmount>\n";

        // operaciones gravadas
        textXML += "<sac:BillingPayment>\n";
        textXML += "<cbc:PaidAmount currencyID=\"PEN\">"+QString().setNum(v_total[i]/1.18, ' ', 2)+"</cbc:PaidAmount>\n";
        textXML += "<cbc:InstructionID>01</cbc:InstructionID>\n";
        textXML += "</sac:BillingPayment>\n";

        // operaciones exoneradas
        textXML += "<cac:RegistrationAddress>\n";
        textXML += "<sac:BillingPayment>\n";
        textXML += "<cbc:PaidAmount currencyID=\"PEN\">"+v_exoneradas[i]+"</cbc:PaidAmount>\n";
        textXML += "<cbc:InstructionID>02</cbc:InstructionID>\n";
        textXML += "</sac:BillingPayment>\n";

        // operaciones inafectas
        textXML += "<sac:BillingPayment>\n";
        textXML += "<cbc:PaidAmount currencyID=\"PEN\">"+v_inafectas[i]+"</cbc:PaidAmount>\n";
        textXML += "<cbc:InstructionID>03</cbc:InstructionID>\n";
        textXML += "</sac:BillingPayment>\n";

        // otros cargos
        textXML += "<cac:AllowanceCharge>\n";
        textXML += "<cbc:ChargeIndicator>false</cbc:ChargeIndicator>\n";
        textXML += "<cbc:Amount currencyID=\"PEN\">"+v_cargos[i]+"</cbc:Amount>\n";
        textXML += "</cac:AllowanceCharge>\n";

        textXML += "<cac:TaxTotal>\n";
        textXML += "<cbc:TaxAmount currencyID=\"PEN\">"+QString().setNum(v_total[i]/1.18*0.18, ' ', 2)+"</cbc:TaxAmount>\n";
        textXML += "<cac:TaxSubtotal>\n";
        textXML += "<cbc:TaxAmount currencyID=\"PEN\">"+QString().setNum(v_total[i]/1.18*0.18, ' ', 2)+"</cbc:TaxAmount>\n";
        textXML += "<cac:TaxCategory>\n";
        textXML += "<cac:TaxScheme>\n";
        textXML += "<cbc:ID>1000</cbc:ID>\n";
        textXML += "<cbc:Name>IGV</cbc:Name>\n";
        textXML += "<cbc:TaxTypeCode>VAT</cbc:TaxTypeCode>\n";
        textXML += "</cac:TaxScheme>\n";
        textXML += "</cac:TaxCategory>\n";
        textXML += "</cac:TaxSubtotal>\n";
        textXML += "</cac:TaxTotal>\n";

        double d_val_icbper = 0.0;
        for(int i=0; i<v_icbper.length(); i++)
            d_val_icbper += v_icbper[i];

        if(d_val_icbper > 0.0){
            textXML += "<cac:TaxTotal>\n";
            textXML += "<cbc:TaxAmount currencyID=\"PEN\">"+QString().setNum(d_val_icbper, ' ', 2)+"</cbc:TaxAmount>\n";
            textXML += "<cac:TaxSubtotal>\n";
            textXML += "<cbc:TaxAmount currencyID=\"PEN\">"+QString().setNum(d_val_icbper, ' ', 2)+"</cbc:TaxAmount>\n";
            textXML += "<cac:TaxCategory>\n";
            textXML += "<cac:TaxScheme>\n";
            textXML += "<cbc:ID>7152</cbc:ID>\n";
            textXML += "<cbc:Name>ICBPER</cbc:Name>\n";
            textXML += "<cbc:TaxTypeCode>OTH</cbc:TaxTypeCode>\n";
            textXML += "</cac:TaxScheme>\n";
            textXML += "</cac:TaxCategory>\n";
            textXML += "</cac:TaxSubtotal>\n";
            textXML += "</cac:TaxTotal>\n";
        }
        textXML += "</sac:SummaryDocumentsLine>\n";
    }
    textXML += "</SummaryDocuments>\r\n";

    QXmlStreamWriter xmlWriter(&file);
    xmlWriter.setAutoFormatting(true);
    //xmlWriter.setCodec("ISO 8859-1");
    //xmlWriter.writeStartDocument("1.0", false);


    //xmlWriter.writeCharacters("");
    xmlWriter.device()->write(textXML.toStdString().c_str());
    xmlWriter.device()->close();
    //QTextStream out(&file);
    //out << textXML;
    //file.flush();
    file.close();
    return true;
}
bool Sistema::comunicacion_baja(QString id, QString numero
                             , QDateTime fecha_emision, QDateTime fecha_resumen
                             , QVector<QString> v_tipo_codigo
                             , QVector<QString> v_serie, QVector<QString> v_numero
                             , QVector<QString> v_reason)
{

    QString str_ruc, str_razon, nombre_comercial, mi_direccion, mi_telefono, mi_email, departamento, distrito, provincia, ubigeo;
    if(SYSTEM->sistema == SYSTEM->BENITA_CAYMA){
        str_ruc = "20603780923";
        str_razon = "RESTAURANT LA ESQUINA DE LA BENITA E.I.R.L.";
        nombre_comercial = "-";
        mi_direccion = "AV. EL EJERCITO NRO. 913 RES. QUINTA GAMERO (CRUCE AVENIDA EJERCITO CON AVENIDA CAYMA) AREQUIPA - AREQUIPA - CAYMA";
        mi_telefono = "054-299956 958798459";
        mi_email = "-";
        departamento = "AREQUIPA";
        distrito = "AREQUIPA";
        provincia = "CAYMA";
        ubigeo = "040103";

    }else{
        if(SYSTEM->sistema == SYSTEM->AGUSTINA_MIRAFLORES){
            str_ruc = "20605340360";
            str_razon = "RESTAURANT AGUSTINA TRADICION E.I.R.L.";
            nombre_comercial = "-";
            mi_direccion = "AV. SAN MARTIN NRO. 701 (ESQUINA AVENIDA PROGRESO-PARQUE MAYTA CA) AREQUIPA - AREQUIPA - MIRAFLORES";
            mi_telefono = "054-234261 958798459";
            mi_email = "-";
            departamento = "AREQUIPA";
            distrito = "AREQUIPA";
            provincia = "MIRAFLORES";
            ubigeo = "040110";
        }else{
            if(SYSTEM->sistema == SYSTEM->MORENA_MIRAFLORES){
                str_ruc = "20603638744";
                str_razon = "RESTAURANT SEÑORA MORENA E.I.R.L.";
                nombre_comercial = "-";
                mi_direccion = "AV. SAN MARTIN NRO. 629 PT MIRAFLORES AREQUIPA - AREQUIPA - MIRAFLORES";
                mi_telefono = "054-775863";
                mi_email = "-";
                departamento = "AREQUIPA";
                distrito = "AREQUIPA";
                provincia = "MIRAFLORES";
                ubigeo = "040110";
            }else{

            }
        }
    }

    QString fileName_xml = str_ruc+"-RA-"+fecha_emision.toString("yyyyMMdd")+"-"+numero+".XML";

    QFile file(fileName_xml);
    if(file.exists()){
        return true;
    }
    if(!file.open(QIODevice::WriteOnly | QIODevice::Text)){
        return false;
    }

    QString textXML;
    textXML += "<?xml version=\"1.0\" encoding=\"utf-8\"?>\n";
    textXML += "<VoidedDocuments";
    textXML += " xmlns=\"urn:sunat:names:specification:ubl:peru:schema:xsd:VoidedDocuments-1\"";
    textXML += " xmlns:cac=\"urn:oasis:names:specification:ubl:schema:xsd:CommonAggregateComponents-2\"";
    textXML += " xmlns:cbc=\"urn:oasis:names:specification:ubl:schema:xsd:CommonBasicComponents-2\"";
    textXML += " xmlns:ds=\"http://www.w3.org/2000/09/xmldsig#\"";
    textXML += " xmlns:ext=\"urn:oasis:names:specification:ubl:schema:xsd:CommonExtensionComponents-2\"";
    textXML += " xmlns:sac=\"urn:sunat:names:specification:ubl:peru:schema:xsd:SunatAggregateComponents-1\"";
    textXML += " xmlns:xsi=\"http://www.w3.org/2001/XMLSchema-instance\">\n";
    textXML += "<ext:UBLExtensions>\n";
    textXML += "<ext:UBLExtension>\n";
    textXML += "<ext:ExtensionContent>\n";
    textXML += "</ext:ExtensionContent>\n";
    textXML += "</ext:UBLExtension>\n";
    textXML += "</ext:UBLExtensions>\n";
    textXML += "<cbc:UBLVersionID>2.0</cbc:UBLVersionID>\n";
    textXML += "<cbc:CustomizationID>1.0</cbc:CustomizationID>\n";
    textXML += "<cbc:ID>RA-"+fecha_emision.toString("yyyyMMdd")+"-"+numero+"</cbc:ID>\n";
    textXML += "<cbc:ReferenceDate>"+fecha_resumen.toString("yyyy-MM-dd")+"</cbc:ReferenceDate>\n";
    textXML += "<cbc:IssueDate>"+fecha_emision.toString("yyyy-MM-dd")+"</cbc:IssueDate>\n";
    textXML += "<cac:Signature>\n";
    textXML += "<cbc:ID>IDSignKG</cbc:ID>\n";
    textXML += "<cac:SignatoryParty>\n";
    textXML += "<cac:PartyIdentification>\n";
    textXML += "<cbc:ID>"+str_ruc+"</cbc:ID>\n";
    textXML += "</cac:PartyIdentification>\n";
    textXML += "<cac:PartyName>\n";
    textXML += "<cbc:Name><![CDATA["+str_razon+"]]></cbc:Name>\n";
    textXML += "</cac:PartyName>\n";
    textXML += "</cac:SignatoryParty>\n";
    textXML += "<cac:DigitalSignatureAttachment>\n";
    textXML += "<cac:ExternalReference>\n";
    textXML += "<cbc:URI>>#signatureKG</cbc:URI>\n";
    textXML += "</cac:ExternalReference>\n";
    textXML += "</cac:DigitalSignatureAttachment>\n";
    textXML += "</cac:Signature>\n";
    textXML += "<cac:AccountingSupplierParty>\n";
    textXML += "<cbc:CustomerAssignedAccountID>"+str_ruc+"</cbc:CustomerAssignedAccountID>\n";
    textXML += "<cbc:AdditionalAccountID>6</cbc:AdditionalAccountID>\n";
    textXML += "<cac:Party>\n";
    textXML += "<cac:PartyLegalEntity>\n";
    textXML += "<cbc:RegistrationName><![CDATA["+str_razon+"]]></cbc:RegistrationName>\n";
    textXML += "</cac:PartyLegalEntity>\n";
    textXML += "</cac:Party>\n";
    textXML += "</cac:AccountingSupplierParty>\n";

    for(int i=0; i < v_tipo_codigo.size(); i++){
        textXML += "<sac:VoidedDocumentsLine>\n";
        textXML += "<cbc:LineID>"+QString().setNum(i+1)+"</cbc:LineID>\n";
        textXML += "<cbc:DocumentTypeCode>"+v_tipo_codigo[i]+"</cbc:DocumentTypeCode>\n";
        textXML += "<sac:DocumentSerialID>"+v_serie[i]+"</sac:DocumentSerialID>\n";
        textXML += "<sac:DocumentNumberID>"+v_numero[i]+"</sac:DocumentNumberID>\n";
        textXML += "<sac:VoidReasonDescription>"+v_reason[i]+"</sac:VoidReasonDescription>\n";
        textXML += "</sac:VoidedDocumentsLine>\n";
    }
    textXML += "</VoidedDocuments>\r\n";

    QXmlStreamWriter xmlWriter(&file);
    xmlWriter.setAutoFormatting(true);
    //xmlWriter.setCodec("ISO 8859-1");
    //xmlWriter.writeStartDocument("1.0", false);


    //xmlWriter.writeCharacters("");
    xmlWriter.device()->write(textXML.toStdString().c_str());
    xmlWriter.device()->close();
    //QTextStream out(&file);
    //out << textXML;
    //file.flush();
    file.close();
    return true;
}
bool Sistema::create_boleta(QString id, QString serie, QString numero, double total, QDateTime fecha_emision
                            , QString codigo, QString nombre, QString direccion, QString telefono, QString email
                            , QVector<QString> v_categoria, QVector<QString> v_cantidad, QVector<QString> v_precio
                            , QVector<QString> v_icbper, QVector<QString> v_nombre, QVector<QString> v_id)
{
    QString str_ruc, str_razon, nombre_comercial, mi_direccion
            , mi_telefono, mi_email, departamento, distrito, provincia, ubigeo, codigo_establecimiento = "0000";
    if(SYSTEM->sistema == SYSTEM->BENITA_CAYMA){
        str_ruc = "20603780923";
        str_razon = "RESTAURANT LA ESQUINA DE LA BENITA E.I.R.L.";
        nombre_comercial = "-";
        mi_direccion = "AV. EL EJERCITO NRO. 913 RES. QUINTA GAMERO (CRUCE AVENIDA EJERCITO CON AVENIDA CAYMA) AREQUIPA - AREQUIPA - CAYMA";
        mi_telefono = "054-299956 958798459";
        mi_email = "-";
        departamento = "AREQUIPA";
        distrito = "AREQUIPA";
        provincia = "CAYMA";
		ubigeo = "040103";

    }else{
        if(SYSTEM->sistema == SYSTEM->AGUSTINA_MIRAFLORES){
            str_ruc = "20605340360";
            str_razon = "RESTAURANT AGUSTINA TRADICION E.I.R.L.";
            nombre_comercial = "-";
            mi_direccion = "AV. SAN MARTIN NRO. 701 (ESQUINA AVENIDA PROGRESO-PARQUE MAYTA CA) AREQUIPA - AREQUIPA - MIRAFLORES";
            mi_telefono = "054-234261 958798459";
            mi_email = "-";
            departamento = "AREQUIPA";
            distrito = "AREQUIPA";
            provincia = "MIRAFLORES";
			ubigeo = "040110";
        }else{
            if(SYSTEM->sistema == SYSTEM->MORENA_MIRAFLORES){
                str_ruc = "20603638744";
                str_razon = "RESTAURANT SEÑORA MORENA E.I.R.L.";
                nombre_comercial = "-";
                mi_direccion = "AV. SAN MARTIN NRO. 629 PT MIRAFLORES AREQUIPA - AREQUIPA - MIRAFLORES";
                mi_telefono = "054-775863";
                mi_email = "-";
                departamento = "AREQUIPA";
                distrito = "AREQUIPA";
                provincia = "MIRAFLORES";
				ubigeo = "040110";
            }else{
                if(SYSTEM->sistema == SYSTEM->MORENA_CAYMA){
                    str_ruc = "10293274962";
                    str_razon = "PARRILLAS Y ANTICUCHOS LA NEGRITA";
                    nombre_comercial = "-";
                    mi_direccion = "AV. EJERCITO 913 RES. QUINTA GAMERO AREQUIPA - AREQUIPA - CAYMA";
                    mi_telefono = "-";
                    mi_email = "-";
                    departamento = "AREQUIPA";
                    distrito = "AREQUIPA";
                    provincia = "CAYMA";
                    ubigeo = "040103";
                    codigo_establecimiento = "0000";
                }else{
                    if(SYSTEM->sistema == SYSTEM->MORENITA_LAMBRAMANI){
                        str_ruc = "10293274962";
                        str_razon = "TRADICION LA MORENA";
                        nombre_comercial = "-";
                        mi_direccion = "AV. LAMBRAMANI MZ B - LOTE 2B URB. AURORA AREQUIPA - AREQUIPA - AREQUIPA";
                        mi_telefono = "-";
                        mi_email = "-";
                        departamento = "AREQUIPA";
                        distrito = "AREQUIPA";
                        provincia = "AREQUIPA";
                        ubigeo = "040101";
                        codigo_establecimiento = "0002";
                    }
                }
            }
        }
    }

    QString str_serie = serie;
    QString str_numero = numero;

    QString fileName_xml = str_ruc+"-"+"03"+"-"+str_serie+"-"+str_numero+".XML";

    QFile file(fileName_xml);
    if(file.exists()){
        return true;
    }
    if(!file.open(QIODevice::WriteOnly | QIODevice::Text)){
        return false;
    }    

    double val_icbper = 0.0;
    for(int i=0; i<v_icbper.length(); i++)
        val_icbper += v_icbper[i].toDouble();
    QString textXML;
    //textXML += "<?xml version=\"1.0\" encoding=\"ISO-8859-1\" standalone=\"no\"?>\n";
    textXML += "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n";
    textXML += "<Invoice xmlns=\"urn:oasis:names:specification:ubl:schema:xsd:Invoice-2\"";
    textXML += " xmlns:cac=\"urn:oasis:names:specification:ubl:schema:xsd:CommonAggregateComponents-2\"";
    textXML += " xmlns:cbc=\"urn:oasis:names:specification:ubl:schema:xsd:CommonBasicComponents-2\"";
    textXML += " xmlns:ccts=\"urn:un:unece:uncefact:documentation:2\"";
    textXML += " xmlns:ds=\"http://www.w3.org/2000/09/xmldsig#\"";
    textXML += " xmlns:ext=\"urn:oasis:names:specification:ubl:schema:xsd:CommonExtensionComponents-2\"";
    textXML += " xmlns:qdt=\"urn:oasis:names:specification:ubl:schema:xsd:QualifiedDatatypes-2\"";
    textXML += " xmlns:udt=\"urn:un:unece:uncefact:data:specification:UnqualifiedDataTypesSchemaModule:2\"";
    textXML += " xmlns:xsi=\"http://www.w3.org/2001/XMLSchema-instance\">\n";
    textXML += "<ext:UBLExtensions>\n";
    textXML += "<ext:UBLExtension>\n";
    textXML += "<ext:ExtensionContent>\n";
    textXML += "</ext:ExtensionContent>\n";
    textXML += "</ext:UBLExtension>\n";
    textXML += "</ext:UBLExtensions>\n";
    textXML += "<cbc:UBLVersionID>2.1</cbc:UBLVersionID>\n";
    textXML += "<cbc:CustomizationID>2.0</cbc:CustomizationID>\n";
    //textXML += "<cbc:ProfileID schemeName=\"SUNAT:Identificador de Tipo de Operación\"";
    //textXML += " schemeAgencyName=\"PE:SUNAT\"";
    //textXML += " schemeURI=\"urn:pe:gob:sunat:cpe:see:gem:catalogos:catalogo17\">0101</cbc:ProfileID>\n";
    textXML += "<cbc:ID>"+serie+"-"+numero+"</cbc:ID>\n";
    textXML += "<cbc:IssueDate>"+fecha_emision.date().toString("yyyy-MM-dd")+"</cbc:IssueDate>\n";
    textXML += "<cbc:IssueTime>"+fecha_emision.time().toString("hh:mm:ss")+"</cbc:IssueTime>\n";
    textXML += "<cbc:InvoiceTypeCode listID=\"0101\">03</cbc:InvoiceTypeCode>\n";
    textXML += "<cbc:Note languageLocaleID=\"1000\"><![CDATA["+SYSTEM->generate_cbc_value(total + val_icbper, 0)+"]]></cbc:Note>\n";
    textXML += "<cbc:DocumentCurrencyCode>PEN</cbc:DocumentCurrencyCode>\n";
    //textXML += "<cbc:LineCountNumeric>"+QString().setNum(v_id.size())+"</cbc:LineCountNumeric>\n";
    //textXML += "<cac:OrderReference>\n";
    //textXML += "<cbc:ID>1</cbc:ID>\n";
    //textXML += "</cac:OrderReference>\n";
    textXML += "<cac:Signature>\n";
    textXML += "<cbc:ID>IDSignKG</cbc:ID>\n";
    textXML += "<cac:SignatoryParty>\n";
    textXML += "<cac:PartyIdentification>\n";
    textXML += "<cbc:ID>"+str_ruc+"</cbc:ID>\n";
    textXML += "</cac:PartyIdentification>\n";
    textXML += "<cac:PartyName>\n";
    textXML += "<cbc:Name><![CDATA["+str_razon+"]]></cbc:Name>\n";
    textXML += "</cac:PartyName>\n";
    textXML += "</cac:SignatoryParty>\n";
    textXML += "<cac:DigitalSignatureAttachment>\n";
    textXML += "<cac:ExternalReference>\n";
    textXML += "<cbc:URI>#SignatureKG</cbc:URI>\n";
    textXML += "</cac:ExternalReference>\n";
    textXML += "</cac:DigitalSignatureAttachment>\n";
    textXML += "</cac:Signature>\n";

    textXML += "<cac:AccountingSupplierParty>\n";
    textXML += "<cac:Party>\n";
    textXML += "<cac:PartyIdentification>\n";
    textXML += "<cbc:ID schemeID=\"6\">"+str_ruc+"</cbc:ID>\n";
    textXML += "</cac:PartyIdentification>\n";
    textXML += "<cac:PartyName>\n";
    textXML += "<cbc:Name><![CDATA["+nombre_comercial+"]]></cbc:Name>\n";
    textXML += "</cac:PartyName>\n";
    textXML += "<cac:PartyLegalEntity>\n";
    textXML += "<cbc:RegistrationName><![CDATA["+str_razon+"]]></cbc:RegistrationName>\n";
    textXML += "<cac:RegistrationAddress>\n";
    textXML += "<cbc:ID>"+ubigeo+"</cbc:ID>\n";
    textXML += "<cbc:AddressTypeCode>"+codigo_establecimiento+"</cbc:AddressTypeCode>\n";
    textXML += "<cbc:CitySubdivisionName>-</cbc:CitySubdivisionName>\n";
    textXML += "<cbc:CityName>"+departamento+"</cbc:CityName>\n";
    textXML += "<cbc:CountrySubentity>"+distrito+"</cbc:CountrySubentity>\n";
    textXML += "<cbc:District>"+provincia+"</cbc:District>\n";
    textXML += "<cac:AddressLine>\n";
    textXML += "<cbc:Line><![CDATA["+mi_direccion+"]]></cbc:Line>\n";
    textXML += "</cac:AddressLine>\n";
    textXML += "<cac:Country>\n";
    textXML += "<cbc:IdentificationCode>PE</cbc:IdentificationCode>\n";
    textXML += "</cac:Country>\n";
    textXML += "</cac:RegistrationAddress>\n";
    textXML += "</cac:PartyLegalEntity>\n";
    textXML += "<cac:Contact>\n";
    textXML += "<cbc:Telephone>"+mi_telefono+"</cbc:Telephone>\n";
    textXML += "<cbc:ElectronicMail>"+mi_email+"</cbc:ElectronicMail>\n";
    textXML += "</cac:Contact>\n";
    textXML += "</cac:Party>\n";
    textXML += "</cac:AccountingSupplierParty>\n";

    textXML += "<cac:AccountingCustomerParty>\n";
    QString str_codigo, str_nombre, str_direccion;
    str_codigo = codigo;
    str_nombre = nombre;
    str_nombre.replace("&", "&amp;");
    str_direccion = direccion;

    if(str_codigo.length() == 8){
        textXML += "<cac:Party>\n";
        textXML += "<cac:PartyIdentification>\n";
        textXML += "<cbc:ID schemeID=\"1\">"+str_codigo+"</cbc:ID>\n";
        textXML += "</cac:PartyIdentification>\n";
        textXML += "<cac:PartyLegalEntity>\n";
        textXML += "<cbc:RegistrationName><![CDATA["+str_nombre+"]]></cbc:RegistrationName>\n";
        textXML += "<cac:RegistrationAddress>\n";
        textXML += "<cac:AddressLine>\n";
        textXML += "<cbc:Line><![CDATA["+str_direccion+"]]></cbc:Line>\n";
        textXML += "</cac:AddressLine>\n";
        textXML += "<cac:Country>\n";
        textXML += "<cbc:IdentificationCode>PE</cbc:IdentificationCode>\n";
        textXML += "</cac:Country>\n";
        textXML += "</cac:RegistrationAddress>\n";
        textXML += "</cac:PartyLegalEntity>\n";
        textXML += "<cac:Contact>\n";
        textXML += "<cbc:Telephone>"+telefono+"</cbc:Telephone>\n";
        textXML += "<cbc:ElectronicMail>"+email+"</cbc:ElectronicMail>\n";
        textXML += "</cac:Contact>\n";
        textXML += "</cac:Party>\n";
    }else{
        if(str_codigo.length() == 0){
            textXML += "<cac:Party>\n";
            textXML += "<cac:PartyIdentification>\n";
            textXML += "<cbc:ID schemeID=\"0\">-</cbc:ID>\n";
            textXML += "</cac:PartyIdentification>\n";
            textXML += "<cac:PartyLegalEntity>\n";
            textXML += "<cbc:RegistrationName><![CDATA["+str_nombre+"]]></cbc:RegistrationName>\n";
            textXML += "<cac:RegistrationAddress>\n";
            textXML += "<cac:AddressLine>\n";
            textXML += "<cbc:Line><![CDATA["+str_direccion+"]]></cbc:Line>\n";
            textXML += "</cac:AddressLine>\n";
            textXML += "<cac:Country>\n";
            textXML += "<cbc:IdentificationCode>PE</cbc:IdentificationCode>\n";
            textXML += "</cac:Country>\n";
            textXML += "</cac:RegistrationAddress>\n";
            textXML += "</cac:PartyLegalEntity>\n";
            textXML += "<cac:Contact>\n";
            textXML += "<cbc:Telephone>"+telefono+"</cbc:Telephone>\n";
            textXML += "<cbc:ElectronicMail>"+email+"</cbc:ElectronicMail>\n";
            textXML += "</cac:Contact>\n";
            textXML += "</cac:Party>\n";
        }else
            return false;
    }


    textXML += "</cac:AccountingCustomerParty>\n";

    textXML += "<cac:TaxTotal>\n";
    textXML += "<cbc:TaxAmount currencyID=\"PEN\">"+QString().setNum(total/1.18*0.18, ' ', 2)+"</cbc:TaxAmount>\n";

    textXML += "<cac:TaxSubtotal>\n";
    textXML += "<cbc:TaxableAmount currencyID=\"PEN\">"+QString().setNum(total/1.18, ' ', 2)+"</cbc:TaxableAmount>\n";
    textXML += "<cbc:TaxAmount currencyID=\"PEN\">"+QString().setNum(total/1.18*0.18, ' ', 2)+"</cbc:TaxAmount>\n";
    textXML += "<cac:TaxCategory>\n";
    textXML += "<cac:TaxScheme>\n";
    textXML += "<cbc:ID>1000</cbc:ID>\n";
    textXML += "<cbc:Name>IGV</cbc:Name>\n";
    textXML += "<cbc:TaxTypeCode>VAT</cbc:TaxTypeCode>\n";
    textXML += "</cac:TaxScheme>\n";
    textXML += "</cac:TaxCategory>\n";
    textXML += "</cac:TaxSubtotal>\n";

    if(val_icbper != 0.0){
        textXML += "<cac:TaxSubtotal>\n";
        textXML += "<cbc:TaxAmount currencyID=\"PEN\">"+QString().setNum(val_icbper, ' ', 2)+"</cbc:TaxAmount>\n";
        textXML += "<cac:TaxCategory>\n";
        //textXML += "<cbc:ID schemeID=\"UN/ECE 5305\" schemeName=\"Tax Category Identifier\"";
        //textXML += " schemeAgencyName=\"United Nations Economic Commission for Europe\">S</cbc:ID>\n";
        textXML += "<cac:TaxScheme>\n";
        textXML += "<cbc:ID>7152</cbc:ID>\n";
        textXML += "<cbc:Name>ICBPER</cbc:Name>\n";
        textXML += "<cbc:TaxTypeCode>OTH</cbc:TaxTypeCode>\n";
        textXML += "</cac:TaxScheme>\n";
        textXML += "</cac:TaxCategory>\n";
        textXML += "</cac:TaxSubtotal>\n";
    }

    textXML += "</cac:TaxTotal>\n";

    textXML += "<cac:LegalMonetaryTotal>\n";
    textXML += "<cbc:LineExtensionAmount currencyID=\"PEN\">"+QString().setNum(total/1.18, ' ', 2)+"</cbc:LineExtensionAmount>\n";
    textXML += "<cbc:TaxInclusiveAmount currencyID=\"PEN\">"+QString().setNum(total + val_icbper, ' ', 2)+"</cbc:TaxInclusiveAmount>\n";
    //textXML += "<cbc:TaxInclusiveAmount currencyID=\"PEN\">"+QString().setNum(total, ' ', 2)+"</cbc:TaxInclusiveAmount>\n";
    textXML += "<cbc:AllowanceTotalAmount currencyID=\"PEN\">"+QString().setNum(0.0, ' ', 2)+"</cbc:AllowanceTotalAmount>\n";
    textXML += "<cbc:PayableAmount currencyID=\"PEN\">"+QString().setNum(total + val_icbper, ' ', 2)+"</cbc:PayableAmount>\n";
    //textXML += "<cbc:PayableAmount currencyID=\"PEN\">"+QString().setNum(total, ' ', 2)+"</cbc:PayableAmount>\n";
    textXML += "</cac:LegalMonetaryTotal>\n";

    for(int i=0; i < v_cantidad.size(); i++){
        textXML += "<cac:InvoiceLine>\n";
        textXML += "<cbc:ID>"+QString().setNum(i+1)+"</cbc:ID>\n";
        textXML += "<cbc:InvoicedQuantity unitCode=\"NIU\">"+v_cantidad[i]+"</cbc:InvoicedQuantity>\n";
        double p_precio = v_precio[i].toDouble();
        textXML += "<cbc:LineExtensionAmount currencyID=\"PEN\">"+QString().setNum(p_precio/1.18, ' ', 2)+"</cbc:LineExtensionAmount>\n";
        textXML += "<cac:PricingReference>\n";
        textXML += "<cac:AlternativeConditionPrice>\n";
        double p_unit = v_precio[i].toDouble()/v_cantidad[i].toDouble();
        textXML += "<cbc:PriceAmount currencyID=\"PEN\">"+QString().setNum(p_unit, ' ', 6)+"</cbc:PriceAmount>\n";
        textXML += "<cbc:PriceTypeCode>01</cbc:PriceTypeCode>\n";
        textXML += "</cac:AlternativeConditionPrice>\n";
        textXML += "</cac:PricingReference>\n";

        textXML += "<cac:TaxTotal>\n";
        textXML += "<cbc:TaxAmount currencyID=\"PEN\">"+QString().setNum(p_precio/1.18*0.18, ' ', 2)+"</cbc:TaxAmount>\n";
        textXML += "<cac:TaxSubtotal>\n";
        textXML += "<cbc:TaxableAmount currencyID=\"PEN\">"+QString().setNum(p_precio/1.18, ' ', 2)+"</cbc:TaxableAmount>\n";
        textXML += "<cbc:TaxAmount currencyID=\"PEN\">"+QString().setNum(p_precio/1.18*0.18, ' ', 2)+"</cbc:TaxAmount>\n";
        textXML += "<cac:TaxCategory>\n";
        textXML += "<cbc:Percent>18.00</cbc:Percent>\n";
        textXML += "<cbc:TaxExemptionReasonCode>10</cbc:TaxExemptionReasonCode>\n";
        textXML += "<cac:TaxScheme>\n";
        textXML += "<cbc:ID>1000</cbc:ID>\n";
        textXML += "<cbc:Name>IGV</cbc:Name>\n";
        textXML += "<cbc:TaxTypeCode>VAT</cbc:TaxTypeCode>\n";
        textXML += "</cac:TaxScheme>\n";
        textXML += "</cac:TaxCategory>\n";
        textXML += "</cac:TaxSubtotal>\n";

        if(v_icbper[i].toDouble() != 0.0){
            textXML += "<cac:TaxSubtotal>\n";
            textXML += "<cbc:TaxAmount currencyID=\"PEN\">"+QString().setNum(v_icbper[i].toDouble(), ' ', 2)+"</cbc:TaxAmount>\n";
            textXML += "<cbc:BaseUnitMeasure unitCode=\"BG\">"+QString().setNum(v_cantidad[i].toDouble(), ' ', 0)+"</cbc:BaseUnitMeasure>\n";
            textXML += "<cbc:PerUnitAmount currencyID=\"PEN\">"+QString().setNum(v_icbper[i].toDouble()/v_cantidad[i].toDouble(), ' ', 2)+"</cbc:PerUnitAmount>\n";

            textXML += "<cac:TaxCategory>\n";
            textXML += "<cac:TaxScheme>\n";
            textXML += "<cbc:ID>7152</cbc:ID>\n";
            textXML += "<cbc:Name>ICBPER</cbc:Name>\n";
            textXML += "<cbc:TaxTypeCode>OTH</cbc:TaxTypeCode>\n";
            textXML += "</cac:TaxScheme>\n";
            textXML += "</cac:TaxCategory>\n";

            textXML += "</cac:TaxSubtotal>\n";
        }

        textXML += "</cac:TaxTotal>\n";

        textXML += "<cac:Item>\n";
        textXML += "<cbc:Description><![CDATA["+v_nombre[i]+"]]></cbc:Description>\n";
        textXML += "<cac:SellersItemIdentification>\n";
        textXML += "<cbc:ID>"+v_id[i]+"</cbc:ID>\n";
        textXML += "</cac:SellersItemIdentification>\n";
        textXML += "</cac:Item>\n";
        textXML += "<cac:Price>\n";
        textXML += "<cbc:PriceAmount currencyID=\"PEN\">"+QString().setNum(p_unit/1.18, ' ', 6)+"</cbc:PriceAmount>\n";
        textXML += "</cac:Price>\n";
        textXML += "</cac:InvoiceLine>\n";
    }
    textXML += "</Invoice>\r\n";


    QXmlStreamWriter xmlWriter(&file);
    xmlWriter.setAutoFormatting(true);
    //xmlWriter.setCodec("ISO 8859-1");
    //xmlWriter.writeStartDocument("1.0", false);


    //xmlWriter.writeCharacters("");
    xmlWriter.device()->write(textXML.toStdString().c_str());
    xmlWriter.device()->close();
    //QTextStream out(&file);
    //out << textXML;
    //file.flush();
    file.close();
    return true;
}
bool Sistema::create_factura(QString id, QString serie, QString numero, double total, QDateTime fecha_emision
                            , QString codigo, QString nombre, QString direccion, QString telefono, QString email
                            , QVector<QString> v_categoria, QVector<QString> v_cantidad, QVector<QString> v_precio
                            , QVector<QString> v_icbper, QVector<QString> v_nombre, QVector<QString> v_id)
{

    QString str_ruc, str_razon, nombre_comercial, mi_direccion
            , mi_telefono, mi_email, departamento, distrito, provincia, ubigeo, codigo_establecimiento = "0000";
    if(SYSTEM->sistema == SYSTEM->BENITA_CAYMA){
        str_ruc = "20603780923";
        str_razon = "RESTAURANT LA ESQUINA DE LA BENITA E.I.R.L.";
        nombre_comercial = "-";
        mi_direccion = "AV. EL EJERCITO NRO. 913 RES. QUINTA GAMERO (CRUCE AVENIDA EJERCITO CON AVENIDA CAYMA) AREQUIPA - AREQUIPA - CAYMA";
        mi_telefono = "054-299956 958798459";
        mi_email = "-";
        departamento = "AREQUIPA";
        distrito = "AREQUIPA";
        provincia = "CAYMA";
        ubigeo = "040103";

    }else{
        if(SYSTEM->sistema == SYSTEM->AGUSTINA_MIRAFLORES){
            str_ruc = "20605340360";
            str_razon = "RESTAURANT AGUSTINA TRADICION E.I.R.L.";
            nombre_comercial = "-";
            mi_direccion = "AV. SAN MARTIN NRO. 701 (ESQUINA AVENIDA PROGRESO-PARQUE MAYTA CA) AREQUIPA - AREQUIPA - MIRAFLORES";
            mi_telefono = "054-234261 958798459";
            mi_email = "-";
            departamento = "AREQUIPA";
            distrito = "AREQUIPA";
            provincia = "MIRAFLORES";
            ubigeo = "040110";
        }else{
            if(SYSTEM->sistema == SYSTEM->MORENA_MIRAFLORES){
                str_ruc = "20603638744";
                str_razon = "RESTAURANT SEÑORA MORENA E.I.R.L.";
                nombre_comercial = "-";
                mi_direccion = "AV. SAN MARTIN NRO. 629 PT MIRAFLORES AREQUIPA - AREQUIPA - MIRAFLORES";
                mi_telefono = "054-775863";
                mi_email = "-";
                departamento = "AREQUIPA";
                distrito = "AREQUIPA";
                provincia = "MIRAFLORES";
                ubigeo = "040110";
            }else{
                if(SYSTEM->sistema == SYSTEM->MORENA_CAYMA){
                    str_ruc = "10293274962";
                    str_razon = "PARRILLAS Y ANTICUCHOS LA NEGRITA";
                    nombre_comercial = "-";
                    mi_direccion = "AV. EJERCITO 913 RES. QUINTA GAMERO AREQUIPA - AREQUIPA - CAYMA";
                    mi_telefono = "-";
                    mi_email = "-";
                    departamento = "AREQUIPA";
                    distrito = "AREQUIPA";
                    provincia = "CAYMA";
                    ubigeo = "040103";
                    codigo_establecimiento = "0000";
                }else{
                    if(SYSTEM->sistema == SYSTEM->MORENITA_LAMBRAMANI){
                        str_ruc = "10293274962";
                        str_razon = "TRADICION LA MORENA";
                        nombre_comercial = "-";
                        mi_direccion = "AV. LAMBRAMANI MZ B - LOTE 2B URB. AURORA AREQUIPA - AREQUIPA - AREQUIPA";
                        mi_telefono = "-";
                        mi_email = "-";
                        departamento = "AREQUIPA";
                        distrito = "AREQUIPA";
                        provincia = "AREQUIPA";
                        ubigeo = "040101";
                        codigo_establecimiento = "0002";
                    }
                }
            }
        }
    }

    QString str_serie = serie;
    QString str_numero = numero;

    QString fileName_xml = str_ruc+"-"+"01"+"-"+str_serie+"-"+str_numero+".XML";


    QFile file(fileName_xml);
    if(file.exists()){
        return true;
    }
    if(!file.open(QIODevice::WriteOnly | QIODevice::Text)){
        return false;
    }

    double val_icbper = 0.0;
    for(int i=0; i<v_icbper.length(); i++)
        val_icbper += v_icbper[i].toDouble();
    QString textXML;
    //textXML += "<?xml version=\"1.0\" encoding=\"ISO-8859-1\" standalone=\"no\"?>\n";
    textXML += "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n";
    textXML += "<Invoice xmlns=\"urn:oasis:names:specification:ubl:schema:xsd:Invoice-2\"";
    textXML += " xmlns:cac=\"urn:oasis:names:specification:ubl:schema:xsd:CommonAggregateComponents-2\"";
    textXML += " xmlns:cbc=\"urn:oasis:names:specification:ubl:schema:xsd:CommonBasicComponents-2\"";
    textXML += " xmlns:ccts=\"urn:un:unece:uncefact:documentation:2\"";
    textXML += " xmlns:ds=\"http://www.w3.org/2000/09/xmldsig#\"";
    textXML += " xmlns:ext=\"urn:oasis:names:specification:ubl:schema:xsd:CommonExtensionComponents-2\"";
    textXML += " xmlns:qdt=\"urn:oasis:names:specification:ubl:schema:xsd:QualifiedDatatypes-2\"";
    textXML += " xmlns:udt=\"urn:un:unece:uncefact:data:specification:UnqualifiedDataTypesSchemaModule:2\"";
    textXML += " xmlns:xsi=\"http://www.w3.org/2001/XMLSchema-instance\">\n";
    textXML += "<ext:UBLExtensions>\n";
    textXML += "<ext:UBLExtension>\n";
    textXML += "<ext:ExtensionContent>\n";
    textXML += "</ext:ExtensionContent>\n";
    textXML += "</ext:UBLExtension>\n";
    textXML += "</ext:UBLExtensions>\n";
    textXML += "<cbc:UBLVersionID>2.1</cbc:UBLVersionID>\n";
    textXML += "<cbc:CustomizationID>2.0</cbc:CustomizationID>\n";
    textXML += "<cbc:ID>"+serie+"-"+numero+"</cbc:ID>\n";
    textXML += "<cbc:IssueDate>"+fecha_emision.date().toString("yyyy-MM-dd")+"</cbc:IssueDate>\n";
    textXML += "<cbc:IssueTime>"+fecha_emision.time().toString("hh:mm:ss")+"</cbc:IssueTime>\n";
    textXML += "<cbc:InvoiceTypeCode listID=\"0101\">01</cbc:InvoiceTypeCode>\n";
    textXML += "<cbc:Note languageLocaleID=\"1000\"><![CDATA["+SYSTEM->generate_cbc_value(total + val_icbper, 0)+"]]></cbc:Note>\n";
    textXML += "<cbc:DocumentCurrencyCode>PEN</cbc:DocumentCurrencyCode>\n";
    textXML += "<cac:Signature>\n";
    textXML += "<cbc:ID>IDSignSP</cbc:ID>\n";
    textXML += "<cac:SignatoryParty>\n";
    textXML += "<cac:PartyIdentification>\n";
    textXML += "<cbc:ID>"+str_ruc+"</cbc:ID>\n";
    textXML += "</cac:PartyIdentification>\n";
    textXML += "<cac:PartyName>\n";
    textXML += "<cbc:Name><![CDATA["+str_razon+"]]></cbc:Name>\n";
    textXML += "</cac:PartyName>\n";
    textXML += "</cac:SignatoryParty>\n";
    textXML += "<cac:DigitalSignatureAttachment>\n";
    textXML += "<cac:ExternalReference>\n";
    textXML += "<cbc:URI>#SignatureSP</cbc:URI>\n";
    textXML += "</cac:ExternalReference>\n";
    textXML += "</cac:DigitalSignatureAttachment>\n";
    textXML += "</cac:Signature>\n";

    textXML += "<cac:AccountingSupplierParty>\n";
    textXML += "<cac:Party>\n";
    textXML += "<cac:PartyIdentification>\n";
    textXML += "<cbc:ID schemeID=\"6\">"+str_ruc+"</cbc:ID>\n";
    textXML += "</cac:PartyIdentification>\n";
    textXML += "<cac:PartyName>\n";
    textXML += "<cbc:Name><![CDATA["+nombre_comercial+"]]></cbc:Name>\n";
    textXML += "</cac:PartyName>\n";
    textXML += "<cac:PartyLegalEntity>\n";
    textXML += "<cbc:RegistrationName><![CDATA["+str_razon+"]]></cbc:RegistrationName>\n";
    textXML += "<cac:RegistrationAddress>\n";
    textXML += "<cbc:ID>"+ubigeo+"</cbc:ID>\n";
    textXML += "<cbc:AddressTypeCode>"+codigo_establecimiento+"</cbc:AddressTypeCode>\n";
    textXML += "<cbc:CitySubdivisionName>-</cbc:CitySubdivisionName>\n";
    textXML += "<cbc:CityName>"+departamento+"</cbc:CityName>\n";
    textXML += "<cbc:CountrySubentity>"+distrito+"</cbc:CountrySubentity>\n";
    textXML += "<cbc:District>"+provincia+"</cbc:District>\n";
    textXML += "<cac:AddressLine>\n";
    textXML += "<cbc:Line><![CDATA["+mi_direccion+"]]></cbc:Line>\n";
    textXML += "</cac:AddressLine>\n";
    textXML += "<cac:Country>\n";
    textXML += "<cbc:IdentificationCode>PE</cbc:IdentificationCode>\n";
    textXML += "</cac:Country>\n";
    textXML += "</cac:RegistrationAddress>\n";
    textXML += "</cac:PartyLegalEntity>\n";    
    textXML += "<cac:Contact>\n";
    textXML += "<cbc:Telephone>"+mi_telefono+"</cbc:Telephone>\n";
    textXML += "<cbc:ElectronicMail>"+mi_email+"</cbc:ElectronicMail>\n";
    textXML += "</cac:Contact>\n";
    textXML += "</cac:Party>\n";
    textXML += "</cac:AccountingSupplierParty>\n";

    textXML += "<cac:AccountingCustomerParty>\n";
    QString str_codigo, str_nombre, str_direccion;
    str_codigo = codigo;
    str_nombre = nombre;
    str_nombre.replace("&", "&amp;");
    str_direccion = direccion;
    str_direccion.replace("&", "&amp;");

    if(str_codigo.length() == 11){
        textXML += "<cac:Party>\n";
        textXML += "<cac:PartyIdentification>\n";
        textXML += "<cbc:ID schemeID=\"6\">"+str_codigo+"</cbc:ID>\n";
        textXML += "</cac:PartyIdentification>\n";
        textXML += "<cac:PartyLegalEntity>\n";
        textXML += "<cbc:RegistrationName><![CDATA["+str_nombre+"]]></cbc:RegistrationName>\n";
        textXML += "<cac:RegistrationAddress>\n";
        textXML += "<cac:AddressLine>\n";
        textXML += "<cbc:Line><![CDATA["+str_direccion+"]]></cbc:Line>\n";
        textXML += "</cac:AddressLine>\n";
        textXML += "<cac:Country>\n";
        textXML += "<cbc:IdentificationCode>PE</cbc:IdentificationCode>\n";
        textXML += "</cac:Country>\n";
        textXML += "</cac:RegistrationAddress>\n";
        textXML += "</cac:PartyLegalEntity>\n";
        textXML += "<cac:Contact>\n";
        textXML += "<cbc:Telephone>"+telefono+"</cbc:Telephone>\n";
        textXML += "<cbc:ElectronicMail>"+email+"</cbc:ElectronicMail>\n";
        textXML += "</cac:Contact>\n";
        textXML += "</cac:Party>\n";
    }else{
        return false;
    }
    textXML += "</cac:AccountingCustomerParty>\n";

    textXML += "<cac:PaymentTerms>\n";
    textXML += "<cbc:ID>FormaPago</cbc:ID>\n";
    textXML += "<cbc:PaymentMeansID>Contado</cbc:PaymentMeansID>\n";
    textXML += "</cac:PaymentTerms>\n";

    textXML += "<cac:TaxTotal>\n";
    textXML += "<cbc:TaxAmount currencyID=\"PEN\">"+QString().setNum(total/1.18*0.18, ' ', 2)+"</cbc:TaxAmount>\n";

    textXML += "<cac:TaxSubtotal>\n";
    textXML += "<cbc:TaxableAmount currencyID=\"PEN\">"+QString().setNum(total/1.18, ' ', 2)+"</cbc:TaxableAmount>\n";
    textXML += "<cbc:TaxAmount currencyID=\"PEN\">"+QString().setNum(total/1.18*0.18, ' ', 2)+"</cbc:TaxAmount>\n";
    textXML += "<cac:TaxCategory>\n";
    textXML += "<cac:TaxScheme>\n";
    textXML += "<cbc:ID>1000</cbc:ID>\n";
    textXML += "<cbc:Name>IGV</cbc:Name>\n";
    textXML += "<cbc:TaxTypeCode>VAT</cbc:TaxTypeCode>\n";
    textXML += "</cac:TaxScheme>\n";
    textXML += "</cac:TaxCategory>\n";
    textXML += "</cac:TaxSubtotal>\n";

    if(val_icbper != 0.0){
        textXML += "<cac:TaxSubtotal>\n";
        textXML += "<cbc:TaxAmount currencyID=\"PEN\">"+QString().setNum(val_icbper, ' ', 2)+"</cbc:TaxAmount>\n";
        textXML += "<cac:TaxCategory>\n";
        textXML += "<cac:TaxScheme>\n";
        textXML += "<cbc:ID>7152</cbc:ID>\n";
        textXML += "<cbc:Name>ICBPER</cbc:Name>\n";
        textXML += "<cbc:TaxTypeCode>OTH</cbc:TaxTypeCode>\n";
        textXML += "</cac:TaxScheme>\n";
        textXML += "</cac:TaxCategory>\n";
        textXML += "</cac:TaxSubtotal>\n";
    }

    textXML += "</cac:TaxTotal>\n";

    textXML += "<cac:LegalMonetaryTotal>\n";
    textXML += "<cbc:LineExtensionAmount currencyID=\"PEN\">"+QString().setNum(total/1.18, ' ', 2)+"</cbc:LineExtensionAmount>\n";
    textXML += "<cbc:TaxInclusiveAmount currencyID=\"PEN\">"+QString().setNum(total + val_icbper, ' ', 2)+"</cbc:TaxInclusiveAmount>\n";
    //textXML += "<cbc:TaxInclusiveAmount currencyID=\"PEN\">"+QString().setNum(total, ' ', 2)+"</cbc:TaxInclusiveAmount>\n";
    textXML += "<cbc:AllowanceTotalAmount currencyID=\"PEN\">"+QString().setNum(0.0, ' ', 2)+"</cbc:AllowanceTotalAmount>\n";
    textXML += "<cbc:PayableAmount currencyID=\"PEN\">"+QString().setNum(total + val_icbper, ' ', 2)+"</cbc:PayableAmount>\n";
    //textXML += "<cbc:PayableAmount currencyID=\"PEN\">"+QString().setNum(total, ' ', 2)+"</cbc:PayableAmount>\n";
    textXML += "</cac:LegalMonetaryTotal>\n";

    for(int i=0; i < v_cantidad.size(); i++){
        textXML += "<cac:InvoiceLine>\n";
        textXML += "<cbc:ID>"+QString().setNum(i+1)+"</cbc:ID>\n";
        textXML += "<cbc:InvoicedQuantity unitCode=\"NIU\">"+v_cantidad[i]+"</cbc:InvoicedQuantity>\n";
        double p_precio = v_precio[i].toDouble();
        textXML += "<cbc:LineExtensionAmount currencyID=\"PEN\">"+QString().setNum(p_precio/1.18, ' ', 2)+"</cbc:LineExtensionAmount>\n";
        textXML += "<cac:PricingReference>\n";
        textXML += "<cac:AlternativeConditionPrice>\n";
        double p_unit = v_precio[i].toDouble()/v_cantidad[i].toDouble();
        textXML += "<cbc:PriceAmount currencyID=\"PEN\">"+QString().setNum(p_unit, ' ', 6)+"</cbc:PriceAmount>\n";
        textXML += "<cbc:PriceTypeCode>01</cbc:PriceTypeCode>\n";
        textXML += "</cac:AlternativeConditionPrice>\n";
        textXML += "</cac:PricingReference>\n";

        textXML += "<cac:TaxTotal>\n";
        textXML += "<cbc:TaxAmount currencyID=\"PEN\">"+QString().setNum(p_precio/1.18*0.18, ' ', 2)+"</cbc:TaxAmount>\n";
        textXML += "<cac:TaxSubtotal>\n";
        textXML += "<cbc:TaxableAmount currencyID=\"PEN\">"+QString().setNum(p_precio/1.18, ' ', 2)+"</cbc:TaxableAmount>\n";
        textXML += "<cbc:TaxAmount currencyID=\"PEN\">"+QString().setNum(p_precio/1.18*0.18, ' ', 2)+"</cbc:TaxAmount>\n";
        textXML += "<cac:TaxCategory>\n";
        textXML += "<cbc:Percent>18.00</cbc:Percent>\n";
        textXML += "<cbc:TaxExemptionReasonCode>10</cbc:TaxExemptionReasonCode>\n";
        textXML += "<cac:TaxScheme>\n";
        textXML += "<cbc:ID>1000</cbc:ID>\n";
        textXML += "<cbc:Name>IGV</cbc:Name>\n";
        textXML += "<cbc:TaxTypeCode>VAT</cbc:TaxTypeCode>\n";
        textXML += "</cac:TaxScheme>\n";
        textXML += "</cac:TaxCategory>\n";
        textXML += "</cac:TaxSubtotal>\n";

        if(v_icbper[i].toDouble() != 0.0){
            textXML += "<cac:TaxSubtotal>\n";
            textXML += "<cbc:TaxAmount currencyID=\"PEN\">"+QString().setNum(v_icbper[i].toDouble(), ' ', 2)+"</cbc:TaxAmount>\n";
            textXML += "<cbc:BaseUnitMeasure unitCode=\"BG\">"+QString().setNum(v_cantidad[i].toDouble(), ' ', 0)+"</cbc:BaseUnitMeasure>\n";
            textXML += "<cbc:PerUnitAmount currencyID=\"PEN\">"+QString().setNum(v_icbper[i].toDouble()/v_cantidad[i].toDouble(), ' ', 2)+"</cbc:PerUnitAmount>\n";

            textXML += "<cac:TaxCategory>\n";
            textXML += "<cac:TaxScheme>\n";
            textXML += "<cbc:ID>7152</cbc:ID>\n";
            textXML += "<cbc:Name>ICBPER</cbc:Name>\n";
            textXML += "<cbc:TaxTypeCode>OTH</cbc:TaxTypeCode>\n";
            textXML += "</cac:TaxScheme>\n";
            textXML += "</cac:TaxCategory>\n";

            textXML += "</cac:TaxSubtotal>\n";
        }

        textXML += "</cac:TaxTotal>\n";

        textXML += "<cac:Item>\n";
        textXML += "<cbc:Description><![CDATA["+v_nombre[i]+"]]></cbc:Description>\n";
        textXML += "<cac:SellersItemIdentification>\n";
        textXML += "<cbc:ID>"+v_id[i]+"</cbc:ID>\n";
        textXML += "</cac:SellersItemIdentification>\n";
        textXML += "</cac:Item>\n";
        textXML += "<cac:Price>\n";
        textXML += "<cbc:PriceAmount currencyID=\"PEN\">"+QString().setNum(p_unit/1.18, ' ', 6)+"</cbc:PriceAmount>\n";
        textXML += "</cac:Price>\n";
        textXML += "</cac:InvoiceLine>\n";
    }
    textXML += "</Invoice>\r\n";

    QXmlStreamWriter xmlWriter(&file);
    xmlWriter.setAutoFormatting(true);
    //xmlWriter.setCodec("ISO 8859-1");
    //xmlWriter.writeStartDocument("1.0", false);


    //xmlWriter.writeCharacters("");
    xmlWriter.device()->write(textXML.toStdString().c_str());
    xmlWriter.device()->close();
    //QTextStream out(&file);
    //out << textXML;
    //file.flush();
    file.close();
    return true;
}
bool Sistema::create_ncredito(QString id, QString serie, QString numero
                            , QString serie_discrepancia, QString numero_discrepancia
                            , QString responseCode_discrepancia, QString descripcion_discrepancia
                            , double total, QDateTime fecha_emision
                            , QString codigo, QString nombre, QString direccion, QString telefono, QString email
                            , QVector<QString> v_categoria, QVector<QString> v_cantidad, QVector<QString> v_precio
                            , QVector<QString> v_icbper, QVector<QString> v_nombre, QVector<QString> v_id)
{

    QString str_ruc, str_razon, nombre_comercial, mi_direccion
            , mi_telefono, mi_email, departamento, distrito, provincia, ubigeo, codigo_establecimiento = "0000";
    if(SYSTEM->sistema == SYSTEM->BENITA_CAYMA){
        str_ruc = "20603780923";
        str_razon = "RESTAURANT LA ESQUINA DE LA BENITA E.I.R.L.";
        nombre_comercial = "-";
        mi_direccion = "AV. EL EJERCITO NRO. 913 RES. QUINTA GAMERO (CRUCE AVENIDA EJERCITO CON AVENIDA CAYMA) AREQUIPA - AREQUIPA - CAYMA";
        mi_telefono = "054-299956 958798459";
        mi_email = "-";
        departamento = "AREQUIPA";
        distrito = "AREQUIPA";
        provincia = "CAYMA";
        ubigeo = "040103";

    }else{
        if(SYSTEM->sistema == SYSTEM->AGUSTINA_MIRAFLORES){
            str_ruc = "20605340360";
            str_razon = "RESTAURANT AGUSTINA TRADICION E.I.R.L.";
            nombre_comercial = "-";
            mi_direccion = "AV. SAN MARTIN NRO. 701 (ESQUINA AVENIDA PROGRESO-PARQUE MAYTA CA) AREQUIPA - AREQUIPA - MIRAFLORES";
            mi_telefono = "054-234261 958798459";
            mi_email = "-";
            departamento = "AREQUIPA";
            distrito = "AREQUIPA";
            provincia = "MIRAFLORES";
            ubigeo = "040110";
        }else{
            if(SYSTEM->sistema == SYSTEM->MORENA_MIRAFLORES){
                str_ruc = "20603638744";
                str_razon = "RESTAURANT SEÑORA MORENA E.I.R.L.";
                nombre_comercial = "-";
                mi_direccion = "AV. SAN MARTIN NRO. 629 PT MIRAFLORES AREQUIPA - AREQUIPA - MIRAFLORES";
                mi_telefono = "054-775863";
                mi_email = "-";
                departamento = "AREQUIPA";
                distrito = "AREQUIPA";
                provincia = "MIRAFLORES";
                ubigeo = "040110";
            }else{
                if(SYSTEM->sistema == SYSTEM->MORENA_CAYMA){
                    str_ruc = "10293274962";
                    str_razon = "PARRILLAS Y ANTICUCHOS LA NEGRITA";
                    nombre_comercial = "-";
                    mi_direccion = "AV. EJERCITO 913 RES. QUINTA GAMERO AREQUIPA - AREQUIPA - CAYMA";
                    mi_telefono = "-";
                    mi_email = "-";
                    departamento = "AREQUIPA";
                    distrito = "AREQUIPA";
                    provincia = "CAYMA";
                    ubigeo = "040103";
                    codigo_establecimiento = "0000";
                }else{
                    if(SYSTEM->sistema == SYSTEM->MORENITA_LAMBRAMANI){
                        str_ruc = "10293274962";
                        str_razon = "TRADICION LA MORENA";
                        nombre_comercial = "-";
                        mi_direccion = "AV. LAMBRAMANI MZ B - LOTE 2B URB. AURORA AREQUIPA - AREQUIPA - AREQUIPA";
                        mi_telefono = "-";
                        mi_email = "-";
                        departamento = "AREQUIPA";
                        distrito = "AREQUIPA";
                        provincia = "AREQUIPA";
                        ubigeo = "040101";
                        codigo_establecimiento = "0002";
                    }
                }
            }
        }
    }

    QString str_serie = serie;
    QString str_numero = numero;

    QString fileName_xml = str_ruc+"-"+"07"+"-"+serie+"-"+numero+".XML";

    QFile file(fileName_xml);

    if(file.exists()){
        return true;
    }

    if(!file.open(QIODevice::WriteOnly | QIODevice::Text)){
      return false;
    }

    double val_icbper = 0.0;
    for(int i=0; i<v_icbper.length(); i++)
        val_icbper += v_icbper[i].toDouble();

    QString textXML;
    //textXML += "<?xml version=\"1.0\" encoding=\"ISO-8859-1\" standalone=\"no\"?>\n";
    textXML += "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n";
    textXML += "<CreditNote xmlns=\"urn:oasis:names:specification:ubl:schema:xsd:CreditNote-2\"";
    textXML += " xmlns:cac=\"urn:oasis:names:specification:ubl:schema:xsd:CommonAggregateComponents-2\"";
    textXML += " xmlns:cbc=\"urn:oasis:names:specification:ubl:schema:xsd:CommonBasicComponents-2\"";
    textXML += " xmlns:ccts=\"urn:un:unece:uncefact:documentation:2\"";
    textXML += " xmlns:ds=\"http://www.w3.org/2000/09/xmldsig#\"";
    textXML += " xmlns:ext=\"urn:oasis:names:specification:ubl:schema:xsd:CommonExtensionComponents-2\"";
    textXML += " xmlns:qdt=\"urn:oasis:names:specification:ubl:schema:xsd:QualifiedDatatypes-2\"";
    textXML += " xmlns:sac=\"urn:sunat:names:specification:ubl:peru:schema:xsd:SunatAggregateComponents-1\"";
    textXML += " xmlns:udt=\"urn:un:unece:uncefact:data:specification:UnqualifiedDataTypesSchemaModule:2\"";
    textXML += " xmlns:xsi=\"http://www.w3.org/2001/XMLSchema-instance\">\n";
    textXML += "<ext:UBLExtensions>\n";
    textXML += "<ext:UBLExtension>\n";
    textXML += "<ext:ExtensionContent>\n";
    textXML += "</ext:ExtensionContent>\n";
    textXML += "</ext:UBLExtension>\n";
    textXML += "</ext:UBLExtensions>\n";
    textXML += "<cbc:UBLVersionID>2.1</cbc:UBLVersionID>\n";
    textXML += "<cbc:CustomizationID>2.0</cbc:CustomizationID>\n";
    textXML += "<cbc:ID>"+serie+"-"+numero+"</cbc:ID>\n";
    textXML += "<cbc:IssueDate>"+fecha_emision.date().toString("yyyy-MM-dd")+"</cbc:IssueDate>\n";
    textXML += "<cbc:IssueTime>"+fecha_emision.time().toString("hh:mm:ss")+"</cbc:IssueTime>\n";    
    textXML += "<cbc:Note languageLocaleID=\"1000\"><![CDATA["+SYSTEM->generate_cbc_value(total + val_icbper, 0)+"]]></cbc:Note>\n";
    textXML += "<cbc:DocumentCurrencyCode>PEN</cbc:DocumentCurrencyCode>\n";

    textXML += "<cac:DiscrepancyResponse>\n";
    textXML += "<cbc:ReferenceID>"+serie_discrepancia+"-"+numero_discrepancia+"</cbc:ReferenceID>\n";
    textXML += "<cbc:ResponseCode>"+responseCode_discrepancia+"</cbc:ResponseCode>\n";
    textXML += "<cbc:Description>"+descripcion_discrepancia+"</cbc:Description>\n";
    textXML += "</cac:DiscrepancyResponse>\n";
    textXML += "<cac:BillingReference>\n";
    textXML += "<cac:InvoiceDocumentReference>\n";
    textXML += "<cbc:ID>"+serie_discrepancia+"-"+numero_discrepancia+"</cbc:ID>\n";
    if(codigo.length() == 11){
        textXML += "<cbc:DocumentTypeCode>01</cbc:DocumentTypeCode>\n";
    }else{
        textXML += "<cbc:DocumentTypeCode>03</cbc:DocumentTypeCode>\n";
    }
    textXML += "</cac:InvoiceDocumentReference>\n";
    textXML += "</cac:BillingReference>\n";

    textXML += "<cac:Signature>\n";
    textXML += "<cbc:ID>IDSignST</cbc:ID>\n";
    textXML += "<cac:SignatoryParty>\n";
    textXML += "<cac:PartyIdentification>\n";
    textXML += "<cbc:ID>"+str_ruc+"</cbc:ID>\n";
    textXML += "</cac:PartyIdentification>\n";
    textXML += "<cac:PartyName>\n";
    textXML += "<cbc:Name><![CDATA["+str_razon+"]]></cbc:Name>\n";
    textXML += "</cac:PartyName>\n";
    textXML += "</cac:SignatoryParty>\n";
    textXML += "<cac:DigitalSignatureAttachment>\n";
    textXML += "<cac:ExternalReference>\n";
    textXML += "<cbc:URI>#SignatureST</cbc:URI>\n";
    textXML += "</cac:ExternalReference>\n";
    textXML += "</cac:DigitalSignatureAttachment>\n";
    textXML += "</cac:Signature>\n";

    textXML += "<cac:AccountingSupplierParty>\n";
    textXML += "<cac:Party>\n";
    textXML += "<cac:PartyIdentification>\n";
    textXML += "<cbc:ID schemeID=\"6\">"+str_ruc+"</cbc:ID>\n";
    textXML += "</cac:PartyIdentification>\n";
    textXML += "<cac:PartyName>\n";
    textXML += "<cbc:Name><![CDATA["+nombre_comercial+"]]></cbc:Name>\n";
    textXML += "</cac:PartyName>\n";
    textXML += "<cac:PartyLegalEntity>\n";
    textXML += "<cbc:RegistrationName><![CDATA["+str_razon+"]]></cbc:RegistrationName>\n";
    textXML += "<cac:RegistrationAddress>\n";
    textXML += "<cbc:ID>"+ubigeo+"</cbc:ID>\n";
    textXML += "<cbc:AddressTypeCode>"+codigo_establecimiento+"</cbc:AddressTypeCode>\n";
    textXML += "<cbc:CitySubdivisionName>-</cbc:CitySubdivisionName>\n";
    textXML += "<cbc:CityName>"+departamento+"</cbc:CityName>\n";
    textXML += "<cbc:CountrySubentity>"+distrito+"</cbc:CountrySubentity>\n";
    textXML += "<cbc:District>"+provincia+"</cbc:District>\n";
    textXML += "<cac:AddressLine>\n";
    textXML += "<cbc:Line><![CDATA["+mi_direccion+"]]></cbc:Line>\n";
    textXML += "</cac:AddressLine>\n";
    textXML += "<cac:Country>\n";
    textXML += "<cbc:IdentificationCode>PE</cbc:IdentificationCode>\n";
    textXML += "</cac:Country>\n";
    textXML += "</cac:RegistrationAddress>\n";
    textXML += "</cac:PartyLegalEntity>\n";
    textXML += "<cac:Contact>\n";
    textXML += "<cbc:Telephone>"+mi_telefono+"</cbc:Telephone>\n";
    textXML += "<cbc:ElectronicMail>"+mi_email+"</cbc:ElectronicMail>\n";
    textXML += "</cac:Contact>\n";
    textXML += "</cac:Party>\n";
    textXML += "</cac:AccountingSupplierParty>\n";

    textXML += "<cac:AccountingCustomerParty>\n";
    QString str_codigo, str_nombre, str_direccion;
    str_codigo = codigo;
    str_nombre = nombre;
    str_nombre.replace("&", "&amp;");
    str_direccion = direccion;
    str_direccion.replace("&", "&amp;");

    if(str_codigo.length() == 11){
        textXML += "<cac:Party>\n";
        textXML += "<cac:PartyIdentification>\n";
        textXML += "<cbc:ID schemeID=\"6\">"+str_codigo+"</cbc:ID>\n";
        textXML += "</cac:PartyIdentification>\n";
        textXML += "<cac:PartyLegalEntity>\n";
        textXML += "<cbc:RegistrationName><![CDATA["+str_nombre+"]]></cbc:RegistrationName>\n";
        textXML += "<cac:RegistrationAddress>\n";
        textXML += "<cac:AddressLine>\n";
        textXML += "<cbc:Line><![CDATA["+str_direccion+"]]></cbc:Line>\n";
        textXML += "</cac:AddressLine>\n";
        textXML += "<cac:Country>\n";
        textXML += "<cbc:IdentificationCode>PE</cbc:IdentificationCode>\n";
        textXML += "</cac:Country>\n";
        textXML += "</cac:RegistrationAddress>\n";
        textXML += "</cac:PartyLegalEntity>\n";
        textXML += "<cac:Contact>\n";
        textXML += "<cbc:Telephone>"+telefono+"</cbc:Telephone>\n";
        textXML += "<cbc:ElectronicMail>"+email+"</cbc:ElectronicMail>\n";
        textXML += "</cac:Contact>\n";
        textXML += "</cac:Party>\n";
    }else{
        if(str_codigo.length() == 8){
            textXML += "<cac:Party>\n";
            textXML += "<cac:PartyIdentification>\n";
            textXML += "<cbc:ID schemeID=\"1\">"+str_codigo+"</cbc:ID>\n";
            textXML += "</cac:PartyIdentification>\n";
            textXML += "<cac:PartyLegalEntity>\n";
            textXML += "<cbc:RegistrationName><![CDATA["+str_nombre+"]]></cbc:RegistrationName>\n";
            textXML += "<cac:RegistrationAddress>\n";
            textXML += "<cac:AddressLine>\n";
            textXML += "<cbc:Line><![CDATA["+str_direccion+"]]></cbc:Line>\n";
            textXML += "</cac:AddressLine>\n";
            textXML += "<cac:Country>\n";
            textXML += "<cbc:IdentificationCode>PE</cbc:IdentificationCode>\n";
            textXML += "</cac:Country>\n";
            textXML += "</cac:RegistrationAddress>\n";
            textXML += "</cac:PartyLegalEntity>\n";
            textXML += "<cac:Contact>\n";
            textXML += "<cbc:Telephone>"+telefono+"</cbc:Telephone>\n";
            textXML += "<cbc:ElectronicMail>"+email+"</cbc:ElectronicMail>\n";
            textXML += "</cac:Contact>\n";
            textXML += "</cac:Party>\n";
        }else{
            if(str_codigo.length() == 0){
                textXML += "<cac:Party>\n";
                textXML += "<cac:PartyIdentification>\n";
                textXML += "<cbc:ID schemeID=\"0\">-</cbc:ID>\n";
                textXML += "</cac:PartyIdentification>\n";
                textXML += "<cac:PartyLegalEntity>\n";
                textXML += "<cbc:RegistrationName><![CDATA["+str_nombre+"]]></cbc:RegistrationName>\n";
                textXML += "<cac:RegistrationAddress>\n";
                textXML += "<cac:AddressLine>\n";
                textXML += "<cbc:Line><![CDATA["+str_direccion+"]]></cbc:Line>\n";
                textXML += "</cac:AddressLine>\n";
                textXML += "<cac:Country>\n";
                textXML += "<cbc:IdentificationCode>PE</cbc:IdentificationCode>\n";
                textXML += "</cac:Country>\n";
                textXML += "</cac:RegistrationAddress>\n";
                textXML += "</cac:PartyLegalEntity>\n";
                textXML += "<cac:Contact>\n";
                textXML += "<cbc:Telephone>"+telefono+"</cbc:Telephone>\n";
                textXML += "<cbc:ElectronicMail>"+email+"</cbc:ElectronicMail>\n";
                textXML += "</cac:Contact>\n";
                textXML += "</cac:Party>\n";
            }else
                return false;
        }
    }
    textXML += "</cac:AccountingCustomerParty>\n";

    textXML += "<cac:TaxTotal>\n";
    textXML += "<cbc:TaxAmount currencyID=\"PEN\">"+QString().setNum(total/1.18*0.18, ' ', 2)+"</cbc:TaxAmount>\n";

    textXML += "<cac:TaxSubtotal>\n";
    textXML += "<cbc:TaxableAmount currencyID=\"PEN\">"+QString().setNum(total/1.18, ' ', 2)+"</cbc:TaxableAmount>\n";
    textXML += "<cbc:TaxAmount currencyID=\"PEN\">"+QString().setNum(total/1.18*0.18, ' ', 2)+"</cbc:TaxAmount>\n";
    textXML += "<cac:TaxCategory>\n";
    textXML += "<cac:TaxScheme>\n";
    textXML += "<cbc:ID>1000</cbc:ID>\n";
    textXML += "<cbc:Name>IGV</cbc:Name>\n";
    textXML += "<cbc:TaxTypeCode>VAT</cbc:TaxTypeCode>\n";
    textXML += "</cac:TaxScheme>\n";
    textXML += "</cac:TaxCategory>\n";
    textXML += "</cac:TaxSubtotal>\n";

    if(val_icbper != 0.0){
        textXML += "<cac:TaxSubtotal>\n";
        textXML += "<cbc:TaxAmount currencyID=\"PEN\">"+QString().setNum(val_icbper, ' ', 2)+"</cbc:TaxAmount>\n";
        textXML += "<cac:TaxCategory>\n";
        textXML += "<cac:TaxScheme>\n";
        textXML += "<cbc:ID>7152</cbc:ID>\n";
        textXML += "<cbc:Name>ICBPER</cbc:Name>\n";
        textXML += "<cbc:TaxTypeCode>OTH</cbc:TaxTypeCode>\n";
        textXML += "</cac:TaxScheme>\n";
        textXML += "</cac:TaxCategory>\n";
        textXML += "</cac:TaxSubtotal>\n";
    }

    textXML += "</cac:TaxTotal>\n";

    textXML += "<cac:LegalMonetaryTotal>\n";
    textXML += "<cbc:PayableAmount currencyID=\"PEN\">"+QString().setNum(total + val_icbper, ' ', 2)+"</cbc:PayableAmount>\n";
    textXML += "</cac:LegalMonetaryTotal>\n";

    for(int i=0; i < v_cantidad.size(); i++){
        textXML += "<cac:CreditNoteLine>\n";
        textXML += "<cbc:ID>"+QString().setNum(i+1)+"</cbc:ID>\n";
        textXML += "<cbc:CreditedQuantity unitCode=\"NIU\">"+v_cantidad[i]+"</cbc:CreditedQuantity>\n";
        double p_precio = v_precio[i].toDouble();
        textXML += "<cbc:LineExtensionAmount currencyID=\"PEN\">"+QString().setNum(p_precio/1.18, ' ', 2)+"</cbc:LineExtensionAmount>\n";
        textXML += "<cac:PricingReference>\n";
        textXML += "<cac:AlternativeConditionPrice>\n";
        double p_unit = v_precio[i].toDouble()/v_cantidad[i].toDouble();
        textXML += "<cbc:PriceAmount currencyID=\"PEN\">"+QString().setNum(p_unit, ' ', 6)+"</cbc:PriceAmount>\n";
        textXML += "<cbc:PriceTypeCode>01</cbc:PriceTypeCode>\n";
        textXML += "</cac:AlternativeConditionPrice>\n";
        textXML += "</cac:PricingReference>\n";

        textXML += "<cac:TaxTotal>\n";
        textXML += "<cbc:TaxAmount currencyID=\"PEN\">"+QString().setNum(p_precio/1.18*0.18, ' ', 2)+"</cbc:TaxAmount>\n";
        textXML += "<cac:TaxSubtotal>\n";
        textXML += "<cbc:TaxableAmount currencyID=\"PEN\">"+QString().setNum(p_precio/1.18, ' ', 2)+"</cbc:TaxableAmount>\n";
        textXML += "<cbc:TaxAmount currencyID=\"PEN\">"+QString().setNum(p_precio/1.18*0.18, ' ', 2)+"</cbc:TaxAmount>\n";
        textXML += "<cac:TaxCategory>\n";
        textXML += "<cbc:Percent>18.00</cbc:Percent>\n";
        textXML += "<cbc:TaxExemptionReasonCode>10</cbc:TaxExemptionReasonCode>\n";
        textXML += "<cac:TaxScheme>\n";
        textXML += "<cbc:ID>1000</cbc:ID>\n";
        textXML += "<cbc:Name>IGV</cbc:Name>\n";
        textXML += "<cbc:TaxTypeCode>VAT</cbc:TaxTypeCode>\n";
        textXML += "</cac:TaxScheme>\n";
        textXML += "</cac:TaxCategory>\n";
        textXML += "</cac:TaxSubtotal>\n";

        if(v_icbper[i].toDouble() != 0.0){
            textXML += "<cac:TaxSubtotal>\n";
            textXML += "<cbc:TaxAmount currencyID=\"PEN\">"+QString().setNum(v_icbper[i].toDouble(), ' ', 2)+"</cbc:TaxAmount>\n";
            textXML += "<cbc:BaseUnitMeasure unitCode=\"BG\">"+QString().setNum(v_cantidad[i].toDouble(), ' ', 0)+"</cbc:BaseUnitMeasure>\n";
            textXML += "<cbc:PerUnitAmount currencyID=\"PEN\">"+QString().setNum(v_icbper[i].toDouble()/v_cantidad[i].toDouble(), ' ', 2)+"</cbc:PerUnitAmount>\n";

            textXML += "<cac:TaxCategory>\n";
            textXML += "<cac:TaxScheme>\n";
            textXML += "<cbc:ID>7152</cbc:ID>\n";
            textXML += "<cbc:Name>ICBPER</cbc:Name>\n";
            textXML += "<cbc:TaxTypeCode>OTH</cbc:TaxTypeCode>\n";
            textXML += "</cac:TaxScheme>\n";
            textXML += "</cac:TaxCategory>\n";

            textXML += "</cac:TaxSubtotal>\n";
        }

        textXML += "</cac:TaxTotal>\n";

        textXML += "<cac:Item>\n";
        textXML += "<cbc:Description><![CDATA["+v_nombre[i]+"]]></cbc:Description>\n";
        textXML += "<cac:SellersItemIdentification>\n";
        textXML += "<cbc:ID>"+v_id[i]+"</cbc:ID>\n";
        textXML += "</cac:SellersItemIdentification>\n";
        textXML += "</cac:Item>\n";

        textXML += "<cac:Price>\n";
        textXML += "<cbc:PriceAmount currencyID=\"PEN\">"+QString().setNum(p_unit/1.18, ' ', 6)+"</cbc:PriceAmount>\n";
        textXML += "</cac:Price>\n";

        textXML += "</cac:CreditNoteLine>\n";
    }
    textXML += "</CreditNote>\r\n";

    QXmlStreamWriter xmlWriter(&file);
    xmlWriter.setAutoFormatting(true);
    //xmlWriter.setCodec("ISO 8859-1");
    //xmlWriter.writeStartDocument("1.0", false);


    //xmlWriter.writeCharacters("");
    xmlWriter.device()->write(textXML.toStdString().c_str());
    xmlWriter.device()->close();
    //QTextStream out(&file);
    //out << textXML;
    //file.flush();
    file.close();
    return true;
}
void Sistema::str_replace_tildes(QString &str)
{
    str.replace("&ntilde;", QString("ñ")); //ñ
    str.replace("&Ntilde;", QString("Ñ")); //Ñ
    str.replace("&aacute;", QString("á")); //á
    str.replace("&Aacute;", QString("Á")); //Á
    str.replace("&eacute;", QString("é")); //é
    str.replace("&Eacute;", QString("É")); //É
    str.replace("&iacute;", QString("í")); //í
    str.replace("&Iacute;", QString("Í")); //Í
    str.replace("&oacute;", QString("ó")); //ó
    str.replace("&Oacute;", QString("Ó")); //Ó
    str.replace("&uacute;", QString("ú")); //ú
    str.replace("&Uacute;", QString("Ú")); //Ú
    str.replace("&euro;", QString("€")); //€
    /*str.replace("&ntilde;", QString("\u00f1")); //ñ
    str.replace("&Ntilde;", QString("\u00d1")); //Ñ
    str.replace("&aacute;", QString("\u00e1")); //á
    str.replace("&Aacute;", QString("\u00c1")); //Á
    str.replace("&eacute;", QString("\u00E9")); //é
    str.replace("&Eacute;", QString("\u00C9")); //É
    str.replace("&iacute;", QString("\u00ED")); //í
    str.replace("&Iacute;", QString("\u00CD")); //Í
    str.replace("&oacute;", QString("\u00F3")); //ó
    str.replace("&Oacute;", QString("\u00D3")); //Ó
    str.replace("&uacute;", QString("\u00FA")); //ú
    str.replace("&Uacute;", QString("\u00DA")); //Ú
    str.replace("&euro;", QString("\u00CD")); //€*/

}
void Sistema::setComprobante(QString id, QComboBox* cb_operacion, QComboBox* cb_tipo, QLineEdit* le_serie, QLineEdit* le_numero, QLineEdit* codigoPer, QLineEdit* nombrePer
                    , QLineEdit* direccionPer, QDateTime& dt_fecha_emision, QLineEdit* le_telefono
                    , QLineEdit* le_email, QComboBox* cb_cajero, QTableWidget* tb, QDoubleSpinBox* ds_pago, QDoubleSpinBox* ds_vuelto
                    , QString& tipo_pago_ref, QString& digestValue
                    , QLabel* label_com_mozo, QLabel* label_com_zona, QLabel* label_com_mesa)
{
    /*
    QString id;
    QString str_query = "SELECT id FROM comprobante WHERE serie = '"+serie+"' AND numero = "+numero;
    str_query += " AND operacion_item_nombre='Venta'";
    QSqlQuery query;
    if(query.exec(str_query)){
        if(query.next()){
            id = query.value(0).toString();
        }else{
            return;
        }
    }else{
        return;
    }*/
    QString str_query;
    QSqlQuery query;
    str_query = "(SELECT c.nombre, c.fecha_emision, c.direccion, c.pago_item_nombre";
    str_query += ", c.estado_item_nombre, c.operacion_item_nombre, c.tipo_item_nombre, c.estado_sunat";
    str_query += ", c.cajero, c.responseCode, c2.id, c2.serie";
    str_query += ", c2.numero, c.motivo, c.telefono, c.email, c.pago, c.vuelto, c.serie, c.numero";
    str_query += ", c.mozo, c.zona, c.mesa";
    str_query += " FROM comprobante c";
    str_query += " LEFT JOIN comprobante_has_comprobante ch ON ch.comprobante_id = c.id";
    str_query += " LEFT JOIN comprobante c2 ON ch.comprobante_id1 = c2.id";
    str_query += " WHERE c.id="+id+")";
    /*str_query += "UNION ALL";
    str_query += "(SELECT IFNULL((SELECT cd.digestValue";
    str_query += " FROM comprobante_data cd";
    str_query += " WHERE cd.id="+id+"), '')";
    str_query += ", '', '', '', '', '', '', ''";
    str_query += ", '', '', '', '', '', '', '', '', '', '', '', '')";*/
    str_query += "UNION ALL";
    str_query += "(SELECT ch.persona_cod, per.tipo_item_nombre, '', ''";
    str_query += ", '', '', '', ''";
    str_query += ", '', '', '', ''";
    str_query += ", '', '', '', '', '', '', '', ''";
    str_query += ", '', '', ''";
    str_query += " FROM comprobante_has_persona ch";
    str_query += " JOIN persona per ON ch.persona_cod = per.cod";
    str_query += " WHERE ch.comprobante_id="+id+")";
    str_query += "UNION ALL";
    str_query += "(SELECT fam.nombre, ch.cantidad, ch.precio, ch.icbper";
    str_query += ", ch.nombre, prod.id, '', ''";
    str_query += ", '', '', '', ''";
    str_query += ", '', '', '', '', '', '', '', ''";
    str_query += ", '', '', ''";
    str_query += " FROM comprobante_has_producto ch";
    str_query += " JOIN producto prod ON ch.producto_id = prod.id";
    str_query += " JOIN familia fam ON prod.familia_id = fam.id";
    str_query += " WHERE ch.comprobante_id="+id+" GROUP BY ch.id)";

    qDebug()<<str_query;
    if(query.exec(str_query)){
        query.next();
        QString nombre = query.value(0).toString();
        dt_fecha_emision = QDateTime::fromString(query.value(1).toString(), "yyyy-MM-dd hh:mm:ss");
        //qDebug()<<dt_fecha_emision<<endl;
        //dt_fecha_emision = fecha_emision;
        QString direccion = query.value(2).toString();
        QString tipo_pago = query.value(3).toString();
        QString estado = query.value(4).toString();
        QString operacion = query.value(5).toString();        
        QString tipo = query.value(6).toString();
        QString estado_sunat = query.value(7).toString();
        QString cajero = query.value(8).toString();
        QString telefono = query.value(14).toString();
        QString email = query.value(15).toString();
        double pago = query.value(16).toDouble();
        double vuelto = query.value(17).toDouble();
        QString serie = query.value(18).toString();
        QString numero = query.value(19).toString();
        QString mozo = query.value(20).toString();
        QString zona = query.value(21).toString();
        QString mesa = query.value(22).toString();

        nombrePer->setText(nombre);
        //dt_fecha_emision->setDateTime(QDateTime::fromString(fecha_emision, "dd-MM-yyyy hh:mm:ss"));
        //qDebug()<<dt_fecha_emision<<endl;
        direccionPer->setText(direccion);
        cb_operacion->setCurrentText(operacion);
        if(tipo.compare("Ticket") == 0){
            cb_tipo->setCurrentText("Pre-Venta");
        }else{
            cb_tipo->setCurrentText(tipo);
        }
        tipo_pago_ref = tipo_pago;
        le_telefono->setText(telefono);
        le_email->setText(email);
        //cb_cajero->setCurrentText(cajero);
        query.next();
        //digestValue = query.value(0).toString();
        //query.next();
        QString codigo = query.value(0).toString();
        if(codigo.compare("00000002") != 0)
            codigoPer->setText(codigo);

        ds_pago->setValue(pago);
        ds_vuelto->setValue(vuelto);
        le_serie->setText(serie);
        le_numero->setText(numero);
        label_com_mozo->setText(mozo);
        label_com_zona->setText(zona);
        if(mesa.compare("0") == 0)
            label_com_mesa->setText("");
        else
            label_com_mesa->setText(mesa);

        int rowCount2 = tb->rowCount();
        for(int i=0; i<rowCount2; i++)
            tb->removeRow(0);
        while(query.next()){
            QString familia = query.value(0).toString();
            //qDebug()<<familia<<endl;
            double cantidad = query.value(1).toDouble();
            double precio = query.value(2).toDouble();
            double icbper = query.value(3).toDouble();
            double p_unit = precio/cantidad;
            QString nombre = query.value(4).toString();
            QString id = query.value(5).toString();

            int rowCount = tb->rowCount();
            tb->setRowCount(rowCount+1);

            QTableWidgetItem* item_desc = new QTableWidgetItem(nombre);
            QTableWidgetItem* item_unidad = new QTableWidgetItem("UND");
            QTableWidgetItem* item_cant = new QTableWidgetItem(QString().setNum(cantidad, ' ', 0));
            QTableWidgetItem* item_precio = new QTableWidgetItem("0.00");
            QTableWidgetItem* item_descripcion = new QTableWidgetItem("");
            QTableWidgetItem* item_id = new QTableWidgetItem("");
            QTableWidgetItem* item_categoria = new QTableWidgetItem(familia);
            QTableWidgetItem* item_icbper;
            QTableWidgetItem* item_punit = new QTableWidgetItem("0.00");

            item_icbper = new QTableWidgetItem(QString().setNum(icbper, ' ', 2));

            /*enum COLUMNAS{NOMBRE = 0, UNIDAD = 1, CANTIDAD = 2, PRECIO = 3, DESCRIPCION_PLATO = 4, ID = 5, CATEGORIA = 6
                 , ICBPER = 7, PUNIT = 8};*/
            tb->setItem(rowCount, 0, item_desc);
            tb->item(rowCount, 0)->setFlags(Qt::ItemIsSelectable
                                                              | Qt::ItemIsEnabled
                                                              | Qt::ItemIsEditable);

            tb->setItem(rowCount, 1, item_unidad);
            tb->item(rowCount, 1)->setFlags(Qt::ItemIsSelectable
                                                         | Qt::ItemIsEnabled);

            tb->setItem(rowCount, 2, item_cant);
            tb->item(rowCount, 2)->setFlags(Qt::ItemIsSelectable
                                                         | Qt::ItemIsEnabled
                                                         | Qt::ItemIsEditable);

            QString precio_final = QString().setNum(precio, ' ', 2);
            item_precio->setText(precio_final);
            tb->setItem(rowCount, 3, item_precio);

            tb->item(rowCount, 3)->setFlags(Qt::ItemIsSelectable
                                                         | Qt::ItemIsEnabled);

            tb->setItem(rowCount, 8, item_punit);
            item_punit->setText(QString().setNum(p_unit, ' ', 2));
            tb->item(rowCount, 8)->setFlags(Qt::ItemIsSelectable
                                                            | Qt::ItemIsEnabled);

            QString descripcion_final = "";
            item_descripcion->setText(descripcion_final);
            tb->setItem(rowCount, 4, item_descripcion);

            item_id->setText(id);
            tb->setItem(rowCount, 5, item_id);

            tb->setItem(rowCount, 6, item_categoria);

            tb->setItem(rowCount, 7, item_icbper);
            tb->item(rowCount, 7)->setFlags(Qt::ItemIsSelectable
                                                         | Qt::ItemIsEnabled);
        }
        //qDebug()<<tb->item(0,0)->text()<<endl;
        str_query = "SELECT digestValue FROM comprobante_data WHERE comprobante_id = "+id;
        if(query.exec(str_query)){
            query.next();
            digestValue = query.value(0).toString();
        }
    }else{

    }
}
void Sistema::generateXML(QWidget* parent, QString comprobanteID)
{
    QString str_query = "(SELECT c.nombre, c.serie, c.numero, c.fecha_emision, c.direccion";
    str_query += ", c.pago_item_nombre, c.estado_item_nombre, c.operacion_item_nombre";
    str_query += ", c.tipo_item_nombre, c.estado_sunat, c.estado_nube, c.responseCode";
    str_query += ", c2.id, c2.serie, c2.numero, c.motivo, c.telefono, c.email";
    str_query += " FROM comprobante c";
    str_query += " LEFT JOIN comprobante_has_comprobante ch ON ch.comprobante_id = c.id";
    str_query += " LEFT JOIN comprobante c2 ON ch.comprobante_id1 = c2.id";
    str_query += " WHERE c.id="+comprobanteID+")";
    str_query += "UNION ALL";
    str_query += "(SELECT ch.persona_cod, per.tipo_item_nombre, '', ''";
    str_query += ", '', '', '', ''";
    str_query += ", '', '', '', ''";
    str_query += ", '', '', '', '', '', '' FROM comprobante_has_persona ch";
    str_query += " JOIN persona per ON ch.persona_cod = per.cod";
    str_query += " WHERE ch.comprobante_id="+comprobanteID+")";
    str_query += "UNION ALL";
    /*
    str_query += "(SELECT cd.digestValue, cd.signatureValue, '', ''";
    str_query += ", '', '', '', ''";
    str_query += ", '', '', '', ''";
    str_query += ", '', '', '', '', '', '' FROM comprobante_data cd";
    str_query += " WHERE cd.comprobante_id="+id+")";
    str_query += "UNION ALL";*/
    str_query += "(SELECT fam.nombre, ch.cantidad, ch.precio, ch.icbper";
    str_query += ", ch.nombre, prod.id, '', ''";
    str_query += ", '', '', '', ''";
    str_query += ", '', '', '', '', '', '' FROM comprobante_has_producto ch";
    str_query += " JOIN producto prod ON ch.producto_id = prod.id";
    str_query += " JOIN familia fam ON prod.familia_id = fam.id";
    str_query += " WHERE ch.comprobante_id="+comprobanteID+" GROUP BY ch.id)";

    QSqlQuery query;

    qDebug()<<str_query<<Qt::endl;
    if(query.exec(str_query)){
        SoapSunatCall obj;

        QString str_ruc;
        if(SYSTEM->sistema == SYSTEM->BENITA_CAYMA){
            // BENITA
            obj.set_str_certificatekeyfile((char *)"mycertificate.pem");
            obj.set_str_keyfile((char *)"mykey.pem");
            obj.set_str_password((char *)"AAiMwmViHxXh4Kg");
            obj.set_str_cafile((char *)"myca.pem");
            obj.set_str_certfile((char *)"mycert.pem");
            obj.set_str_sec_username((char *)"20603780923ONARLATA");
            obj.set_str_sec_password((char *)"Benita124");
            str_ruc = "20603780923";
        }else{
            // AGUSTINA MIRAFLORES
            if(SYSTEM->sistema == SYSTEM->AGUSTINA_MIRAFLORES){
                obj.set_str_certificatekeyfile((char *)"mycertificate.pem");
                obj.set_str_keyfile((char *)"mykey.pem");
                obj.set_str_password((char *)"Cx5YvUsZpPgvUU");
                obj.set_str_cafile((char *)"myca.pem");
                obj.set_str_certfile((char *)"mycert.pem");
                obj.set_str_sec_username((char *)"20605340360AGUSTINN");
                obj.set_str_sec_password((char *)"Lourdes20");
                str_ruc = "20605340360";
            }else{
                // MORENA MIRAFLORES
                if(SYSTEM->sistema == SYSTEM->MORENA_MIRAFLORES){
                    obj.set_str_certificatekeyfile((char *)"mycertificate.pem");
                    obj.set_str_keyfile((char *)"mykey.pem");
                    obj.set_str_password((char *)"36eD8fxHczZbXrQ");
                    obj.set_str_cafile((char *)"myca.pem");
                    obj.set_str_certfile((char *)"mycert.pem");
                    obj.set_str_sec_username((char *)"20603638744ERADENMA");
                    obj.set_str_sec_password((char *)"Toustors4");
                    str_ruc = "20603638744";
                }else{
                    if(SYSTEM->sistema == SYSTEM->MORENA_CAYMA){
                        obj.set_str_certificatekeyfile((char *)"mycertificate.pem");
                        obj.set_str_keyfile((char *)"mykey.pem");
                        obj.set_str_password((char *)"rUwW2BAY2vS5UVa");
                        obj.set_str_cafile((char *)"myca.pem");
                        obj.set_str_certfile((char *)"mycert.pem");
                        obj.set_str_sec_username((char *)"10293274962ALLYELSY");
                        obj.set_str_sec_password((char *)"Lourdes2022");
                        str_ruc = "10293274962";
                    }else{
                        if(SYSTEM->sistema == SYSTEM->MORENITA_LAMBRAMANI){
                            obj.set_str_certificatekeyfile((char *)"mycertificate.pem");
                            obj.set_str_keyfile((char *)"mykey.pem");
                            obj.set_str_password((char *)"rUwW2BAY2vS5UVa");
                            obj.set_str_cafile((char *)"myca.pem");
                            obj.set_str_certfile((char *)"mycert.pem");
                            obj.set_str_sec_username((char *)"10293274962ALLYELSY");
                            obj.set_str_sec_password((char *)"Lourdes2022");
                            str_ruc = "10293274962";
                        }
                    }
                }
            }
        }

        query.seek(-1);

        if(!query.next()) return;

        QString per_nombre = query.value(0).toString();
        QString str_serie = query.value(1).toString();
        QString str_numero = query.value(2).toString();
        QDateTime dt = query.value(3).toDateTime();
        QString per_direccion = query.value(4).toString();
        QString operacion_com = query.value(7).toString();
        QString tipo_com = query.value(8).toString();
        QString responseCode = query.value(11).toString();
        QString str_serie_ref = query.value(13).toString();
        QString str_numero_ref = query.value(14).toString();
        QString str_motivo = query.value(15).toString();
        QString str_telefono = query.value(16).toString();
        QString str_email = query.value(17).toString();

        std::string fileName_zip;
        std::string fileName_xml;

        if(operacion_com.compare(VENTA) != 0)return;

        if(!query.next()) return;

        QString per_cod = query.value(0).toString();
        if(per_cod.compare("00000002") == 0){
            per_cod = "";
        }

        //if(!query.next()) return;

        double total = 0.0;
        QVector<QString> v_categoria, v_cantidad, v_precio, v_icbper, v_nombre, v_id;
        while(query.next()){
            QString fam_nombre = query.value(0).toString();
            double cantidad = query.value(1).toDouble();
            double precio = query.value(2).toDouble();
            double icbper = query.value(3).toDouble();
            QString prod_nombre = query.value(4).toString();
            QString prod_id = query.value(5).toString();

            v_categoria.push_back(fam_nombre);
            v_cantidad.push_back(QString().setNum(cantidad, ' ', 0));
            v_precio.push_back(QString().setNum(precio, ' ', 2));
            v_icbper.push_back(QString().setNum(icbper, ' ', 2));
            v_nombre.push_back(prod_nombre);
            v_id.push_back(prod_id);

            total += precio;
        }


        if(tipo_com.compare(NCREDITO) == 0){
            fileName_zip = QString(str_ruc+"-"+"07"+"-"+str_serie+"-"+str_numero+".ZIP").toStdString();
            fileName_xml = QString(str_ruc+"-"+"07"+"-"+str_serie+"-"+str_numero+".XML").toStdString();

            QFile file(QString(fileName_xml.c_str()));
            file.remove();
            if(!SYSTEM->create_ncredito(comprobanteID, str_serie, str_numero
                                      , str_serie_ref, str_numero_ref
                                      , responseCode, str_motivo
                                      , total, dt, per_cod
                                      , per_nombre, per_direccion, str_telefono, str_email
                                      , v_categoria, v_cantidad, v_precio
                                      , v_icbper, v_nombre, v_id)){
                return;
            }else{
                obj.set_str_id_signature((char *)"SignatureST");
            }
        }
        if(tipo_com.compare(BOLETA) == 0){
            fileName_zip = QString(str_ruc+"-"+"03"+"-"+str_serie+"-"+str_numero+".ZIP").toStdString();
            fileName_xml = QString(str_ruc+"-"+"03"+"-"+str_serie+"-"+str_numero+".XML").toStdString();

            QFile file(QString(fileName_xml.c_str()));
            file.remove();

            QString nombreCliente;
            if(per_nombre.length() == 0){
                nombreCliente = "CLIENTES VARIOS";
            }else{
                nombreCliente = per_nombre;
            }

            if(!SYSTEM->create_boleta(comprobanteID, str_serie, str_numero
                                      , total, dt, per_cod
                                      , nombreCliente, per_direccion, str_telefono, str_email
                                      , v_categoria, v_cantidad, v_precio
                                      , v_icbper, v_nombre, v_id)){
                return;
            }else{
                obj.set_str_id_signature((char *)"SignatureKG");
            }
        }
        // ////////////////////////////////////////////////////////////////////////////////////
        if(tipo_com.compare(FACTURA) == 0){
            fileName_zip += QString(str_ruc+"-"+"01"+"-"+str_serie+"-"+str_numero+".ZIP").toStdString();
            fileName_xml += QString(str_ruc+"-"+"01"+"-"+str_serie+"-"+str_numero+".XML").toStdString();

            QFile file(QString(fileName_xml.c_str()));
            file.remove();
            if(!SYSTEM->create_factura(comprobanteID, str_serie, str_numero
                                      , total, dt, per_cod
                                      , per_nombre, per_direccion, str_telefono, str_email
                                      , v_categoria, v_cantidad, v_precio
                                      , v_icbper, v_nombre, v_id)){
                return;
            }else{
                obj.set_str_id_signature((char *)"SignatureSP");
            }

        }
        obj.set_str_zip_xml_filename((char *)fileName_zip.c_str());
        obj.set_str_zip_xml_out_filename((char *)"res.zip");
        obj.set_str_xml_file((char *)fileName_xml.c_str());

        if(obj.xmlDSig() < 0){
            QMessageBox::information(parent, "Informacion", "No se puede firmar el documento","Aceptar");
            return;
        }else{
            qDebug() << "Se firmo el doc" << Qt::endl;
        }
        {
            QString app_dir = QCoreApplication::applicationDirPath();

            QString cmp_release = app_dir.mid(app_dir.length()-8, 9);
            QString str_rel = "";
            //qDebug() << cmp_release << endl;
            if(cmp_release.compare("/release") == 0){
                str_rel = "/release";
                //qDebug() << str_rel << endl;
            }

            app_dir = app_dir.mid(0, app_dir.length() - str_rel.length());
            app_dir.replace("/","\\");
            QString str_zip_dir = "\"" + app_dir + "\\"+QString(fileName_zip.c_str())+"\"";

            QString command = "\"c:\\Program Files\\7-Zip\\7z.exe\" a -tzip"
                              " "+str_zip_dir+" "+QString(fileName_xml.c_str());

            qDebug()<<command<<endl;
            QProcess process;
            process.start(command);
            //QProcess::execute(command);
            process.waitForFinished();

            QFile file(QString(fileName_zip.c_str()));
            if (!file.open(QIODevice::ReadOnly | QIODevice::Text)){
                return;
            }
            file.close();
        }

        QString str_content = "";
        {
            QFile file(QString(fileName_xml.c_str()));
            if (!file.open(QIODevice::ReadOnly | QIODevice::Text)){
                return;
            }

            QXmlStreamReader xml_reader(&file);

            str_content = xml_reader.device()->readAll().toStdString().c_str();
            qDebug()<<str_content<<endl;

            file.close();
        }
        QString digestValue, signatureValue;
        {
            QDomDocument dom;
            QFile file(QString(fileName_xml.c_str()));
            if (!file.open(QIODevice::ReadOnly | QIODevice::Text)){

                return;
            }
            if (!dom.setContent(&file)) {
                file.close();
                return;
            }

            // print out the element names of all elements that are direct children
            // of the outermost element.
            QDomElement root;
            if(tipo_com.compare(NCREDITO) == 0){
                root = dom.firstChildElement("CreditNote");
            }else{
                root = dom.firstChildElement("Invoice");
            }

            QDomNodeList items = root.elementsByTagName("ext:UBLExtensions");
            QDomNode itemnode = items.at(1);

            items = root.elementsByTagName("DigestValue");
            itemnode = items.at(0);

            QString str_digestValue;
            if(itemnode.isElement()){
                QDomElement iteme = itemnode.toElement();
                str_digestValue = iteme.text();
                digestValue = str_digestValue;
            }

            qDebug()<<"DigestValue: "<<str_digestValue<<Qt::endl;

            // print out the element names of all elements that are direct children
            // of the outermost element.
            root = dom.firstChildElement("Invoice");
            items = root.elementsByTagName("ext:UBLExtensions");
            itemnode = items.at(1);

            items = root.elementsByTagName("SignatureValue");
            itemnode = items.at(0);

            QString str_signatureValue;
            if(itemnode.isElement()){
                QDomElement iteme = itemnode.toElement();
                str_signatureValue = iteme.text();
                signatureValue = str_signatureValue;
            }
            qDebug()<<str_signatureValue<<Qt::endl;

            file.close();
            QFile::copy(QDir::currentPath() + "/" + fileName_xml.c_str(), QDir::currentPath() + "/../comprobantes/" + QString(fileName_xml.c_str()));
            qDebug()<<QDir::currentPath() + "/" + fileName_xml.c_str()<<Qt::endl;
            qDebug()<<QDir::currentPath() + "/../comprobantes/" + QString(fileName_xml.c_str())<<Qt::endl;
            file.setFileName(fileName_xml.c_str());
            //if(!file.remove())return;
            file.setFileName(fileName_zip.c_str());
            //if(!file.remove())return;


        }
        if(str_content.compare("") == 0){
            //qDebug()<<str_content<<endl;
            return;
        }
        str_content = SYSTEM->replace_quotes(str_content);
        str_query = "SELECT id FROM comprobante_data WHERE comprobante_id="+comprobanteID;
        if(query.exec(str_query)){
            if(query.next()){
                str_query = "UPDATE comprobante_data SET";
                str_query += " xmlContent = '"+str_content+"'";
                str_query += ", xmlResponse = ''";
                str_query += ", digestValue = '"+digestValue+"'";
                str_query += ", signatureValue= '"+signatureValue+"'";
                str_query += " WHERE comprobante_id = "+comprobanteID;

                str_query += "&&END_QUERY&&";
                SYSTEM->multiple_query(str_query);
                if(query.exec(str_query)){
                    //QMessageBox::information(this, "Informacion", "ok", "Aceptar");
                }else{
                    QMessageBox::critical(parent, "Error", "no se pudo", "Aceptar");
                }
            }else{
                str_query = "INSERT INTO comprobante_data(comprobante_id, xmlContent, xmlResponse, digestValue, signatureValue)";
                str_query += "VALUES("+comprobanteID+", '"+str_content+"', '', '"+digestValue+"', '"+signatureValue+"')";
                str_query += "&&END_QUERY&&";
                SYSTEM->multiple_query(str_query);
                if(query.exec(str_query)){
                    //QMessageBox::information(this, "Informacion", "ok", "Aceptar");
                }else{
                    QMessageBox::critical(parent, "Error", "no se pudo", "Aceptar");
                }
            }
        }else{
            QMessageBox::critical(parent, "Error", "no se pudo", "Aceptar");
        }
    }
}
void Sistema::print_pdf(QString operacion, QString documento, QString serie, QString numero
                        , QDateTime fecha_emision, int moneda, QString codigo_persona
                        , QString nombre_persona, QString direccion_persona, QString contacto_persona
                        , QString responseCode_discrepancia, QString descripcion_discrepancia
                        , QVector<QString> cantidades, QVector<QString> unidades, QVector<QString> nombres
                        , QVector<QString> precios, double total_importe, QString digestValue, QString signatureValue
                        , QString placa, int isPreview)
{
    if(isPreview == 1)
        QProcess::execute("taskkill", QStringList()<<"/IM"<<"AcroRd32.exe"<<"/F");

    QString str_ruc;
    if(SYSTEM->sistema == SYSTEM->BENITA_CAYMA){
        str_ruc = "20603780923";
    }else{
        if(SYSTEM->sistema == SYSTEM->AGUSTINA_MIRAFLORES){
            str_ruc = "20605340360";
        }else{
            if(SYSTEM->sistema == SYSTEM->MORENA_MIRAFLORES){
                str_ruc = "20603638744";
            }else{

            }
        }
    }
    QString fileName = "ventas.pdf";
    if(documento.compare(BOLETA) == 0){
        fileName = QString(str_ruc+"-"+"03"+"-"+serie+"-"+numero+".PDF");
    }
    if(documento.compare(FACTURA) == 0){
        fileName = QString(str_ruc+"-"+"01"+"-"+serie+"-"+numero+".PDF");
    }
    if(documento.compare(NCREDITO) == 0){
        fileName = QString(str_ruc+"-"+"07"+"-"+serie+"-"+numero+".PDF");
    }
    QPrinter printer(QPrinter::HighResolution);

    printer.setOutputFormat(QPrinter::PdfFormat);
    printer.setOutputFileName(fileName);

    //printer.setResolution(524);
    printer.setPageSize(QPageSize(QPageSize::A4));

    //printer.setFullPage(true);
    printer.setPageMargins(QMarginsF(0, 0, 0, 0));

    QPainter painter;
    painter.begin(&printer);

    QPen myPen(Qt::black, 2, Qt::SolidLine);
    painter.setPen(myPen);

    float padding_upbottom = 150.0F;
    float posX = 450.0F;
    float posY = 450.0F;

    QPainterPath path;
    //painter.setRenderHint(QPainter::Antialiasing);
    painter.setBackgroundMode(Qt::TransparentMode);
    path.addRoundedRect(QRectF(posX, posY, 6500.0f+100.0f, 1500.0f), 50, 50);
    //painter.fillPath(path1, QBrush(QColor(240, 240, 240)));
    painter.drawPath(path);

    QString name_image;
    if(SYSTEM->sistema == Sistema::BENITA_CAYMA) name_image = "logo_comprobante_benita.png";
    if(SYSTEM->sistema == Sistema::BENITA_CAYMA_SEGUNDO_PISO) name_image = "logo_comprobante_benita_piso2.png";
    if(SYSTEM->sistema == Sistema::AGUSTINA_MIRAFLORES) name_image = "logo_comprobante_agustina.png";
    if(SYSTEM->sistema == Sistema::MORENA_MIRAFLORES) name_image = "logo_comprobante_morena.png";

    painter.drawImage(QRectF(posX+50.0f, posY+50.0f, 6500.0f-100.0f, 1500.0f-100.0f),
                     QImage(":/new/Iconos/"+name_image+""));

    QFont font;
    font.setFamily("Calibri");
    font.setPointSize(12);
    font.setUnderline(false);
    font.setBold(true);
    painter.setFont(font);

    QPainterPath path1;
    //painter.setRenderHint(QPainter::Antialiasing);
    //painter.setBackgroundMode(Qt::TransparentMode);
    path1.addRoundedRect(QRectF(posX + 6500.0F + 150.0F, posY, 2350.0f, 1500.0f), 50, 50);
    painter.fillPath(path1, QBrush(QColor(240, 240, 240)));
    painter.drawPath(path1);

    //painter.drawRect(QRectF(posX + 6500.0F + padding_upbottom, posY, 2350.0f, 1200.0f));

    QString temp_documento;

    if(documento.compare(BOLETA) == 0){
        temp_documento = QString()+BOLETA + " ELECTRONICA";
    }
    if(documento.compare(FACTURA) == 0){
        temp_documento = QString()+FACTURA + " ELECTRONICA";
    }
    if(documento.compare(NCREDITO) == 0){
        temp_documento = "NOTA DE CREDITO";
        painter.drawText(QRectF(posX + 6500.0F + 150.0F, posY+250.0F, 2350.0f, 250.0f),
                         Qt::AlignCenter, temp_documento.toUpper());
        painter.drawText(QRectF(posX + 6500.0F + 150.0F, posY+500.0F, 2350.0f, 250.0f),
                         Qt::AlignCenter, "ELECTRONICA");
    }else{
        painter.drawText(QRectF(posX + 6500.0F + 150.0F, posY+250.0F, 2350.0f, 250.0f),
                         Qt::AlignCenter, temp_documento.toUpper());
    }



    painter.drawText(QRectF(posX + 6500.0F + 150.0F, posY+750.0F, 2350.0f, 250.0f),
                     Qt::AlignCenter, "RUC: "+str_ruc);
    painter.drawText(QRectF(posX + 6500.0F + 150.0F, posY+1000.0F, 2350.0f, 250.0f),
                     Qt::AlignCenter, serie+" - "+numero);

    //  /////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    posY = 1500.0F + padding_upbottom*3.0F;

    font.setFamily("Verdana");
    font.setPointSize(8);
    font.setUnderline(false);
    font.setBold(true);
    painter.setFont(font);

    float tempPosY = posY += 50.0f;


    painter.drawText(QRectF(posX + 6500.0F + 250.0F, posY + 50.0F, 1500.0f, padding_upbottom),
                     Qt::AlignLeft, "Fecha Emisión ");

    font.setBold(false);
    painter.setFont(font);
    painter.drawText(QRectF(posX + 6500.0F + 50.0F + 1500.F, posY + 50.0F, 1000.0f, padding_upbottom),
                     Qt::AlignLeft, ": "+fecha_emision.toString("dd/MM/yyyy"));

    font.setBold(true);
    painter.setFont(font);
    painter.drawText(QRectF(posX + 6500.0F + 250.0F, posY + padding_upbottom + 50.0F, 1500.0f, padding_upbottom),
                     Qt::AlignLeft, "F. de Pago ");


    font.setBold(false);
    painter.setFont(font);
    painter.drawText(QRectF(posX + 6500.0F + 50.0F + 1500.F, posY + padding_upbottom + 50.0F, 1000.0f, padding_upbottom),
                     Qt::AlignLeft, ": CONTADO");

    font.setBold(true);
    painter.setFont(font);
    painter.drawText(QRectF(posX + 6500.0F + 250.0F, posY + padding_upbottom*2.0F + 50.0F, 1500.0f, padding_upbottom),
                     Qt::AlignLeft, "Moneda ");

    font.setBold(false);
    painter.setFont(font);
    QString str_moneda = "SOLES";
    if(moneda == 0)
        str_moneda = "SOLES";
    else
        str_moneda = "DÓLARES";
    painter.drawText(QRectF(posX + 6500.0F + 50.0F + 1500.F, posY + padding_upbottom*2.0F + 50.0F, 1000.0f, padding_upbottom),
                     Qt::AlignLeft, ": "+QString(str_moneda));

    // ///////////////////////////////////////////////////////////////////////////////////////////////
    font.setBold(true);
    painter.setFont(font);

    painter.drawText(QRectF(posX + 150.0F, posY + 50.0F, 1000.0f, padding_upbottom),
                     Qt::AlignLeft, "Cliente   ");

    font.setBold(false);
    painter.setFont(font);

    int size = 60;
    QString nombre = nombre_persona;
    nombre = nombre.simplified();

    int i = 0;
    QStringList tokens = nombre.split(" ", Qt::SkipEmptyParts);
    QString str_part = ": ";

    while(i < tokens.size()){
        str_part += tokens[i]+" ";++i;
        if(str_part.length() >= size){
            str_part = str_part.mid(0
                    , str_part.length()-tokens[--i].length()-1);
            painter.drawText(QRectF(posX + 150.0F + 1000.0F
                                    , posY + 50.0F, 5500.0f, padding_upbottom),
                             Qt::AlignLeft, str_part);
            str_part = "";
            posY += padding_upbottom;
        }
    }
    if(str_part.length() > 0){
        painter.drawText(QRectF(posX + 150.0F + 1000.0F
                                , posY + 50.0F, 5500.0f, padding_upbottom),
                         Qt::AlignLeft, str_part);
    }
    posY += padding_upbottom;
    /*font.setBold(false);
    painter.setFont(font);
    painter.setFont(font);
    painter.drawText(QRectF(posX + 150.0F + 1000.0F, posY + 50.0F, 5500.0f, padding_upbottom),
                     Qt::AlignLeft, ": "+nombre_persona);*/

    QString cod = codigo_persona;
    if(cod.length() == 8){

        font.setBold(true);
        painter.setFont(font);
        painter.drawText(QRectF(posX + 150.0F, posY + 50.0F, 1000.0f, padding_upbottom),
                         Qt::AlignLeft, "RUC/DNI     ");

        font.setBold(false);
        painter.setFont(font);
        painter.drawText(QRectF(posX + 150.0F + 1000.0F, posY + 50.0F, 5500.0f, padding_upbottom),
                         Qt::AlignLeft, ": "+cod);
    }

    if(cod.length() == 11){

        font.setBold(true);
        painter.setFont(font);
        painter.drawText(QRectF(posX + 150.0F, posY + 50.0F, 1000.0f, padding_upbottom),
                     Qt::AlignLeft, "RUC   ");

        font.setBold(false);
        painter.setFont(font);
        painter.drawText(QRectF(posX + 150.0F + 1000.0F, posY + 50.0F, 5500.0f, padding_upbottom),
                         Qt::AlignLeft, ": "+cod);
    }

    if(cod.length() != 11 && cod.length() != 8){

        font.setBold(true);
        painter.setFont(font);
        painter.drawText(QRectF(posX + 150.0F, posY + 50.0F, 1000.0f, padding_upbottom),
                         Qt::AlignLeft, "DNI     ");

        font.setBold(false);
        painter.setFont(font);
        painter.drawText(QRectF(posX + 150.0F + 1000.0F, posY + 50.0F, 5500.0f, padding_upbottom),
                         Qt::AlignLeft, ": "+cod);
    }
    posY += padding_upbottom;

    font.setBold(true);
    painter.setFont(font);
    painter.drawText(QRectF(posX + 150.0F, posY + 50.0F, 1000.0f, padding_upbottom),
                     Qt::AlignLeft, "Dirección   ");


    font.setBold(false);
    painter.setFont(font);

    size = 60;
    QString direccion = direccion_persona;
    direccion = direccion.simplified();

    //posY += padding_upbottom;
    i = 0;
    tokens = direccion.split(" ", Qt::SkipEmptyParts);
    str_part = ": ";
    while(i < tokens.size()){
        str_part += tokens[i]+" ";++i;
        if(str_part.length() >= size){

            str_part = str_part.mid(0
                    , str_part.length()-tokens[--i].length()-1);
            painter.drawText(QRectF(posX + 150.0F + 1000.0F
                                    , posY + 50.0F, 5500.0f, padding_upbottom),
                             Qt::AlignLeft, str_part);
            str_part = "";
            posY += padding_upbottom;
            qDebug()<<"padding_upbuttom";
        }
    }
    if(str_part.length() > 0){
        painter.drawText(QRectF(posX + 150.0F + 1000.0F
                                , posY + 50.0F, 5500.0f, padding_upbottom),
                         Qt::AlignLeft, str_part);
    }
    posY += padding_upbottom;
    font.setBold(true);
    painter.setFont(font);
    painter.drawText(QRectF(posX + 150.0F, posY + 50.0F, 1000.0f + 50.0F, padding_upbottom),
                     Qt::AlignLeft, "Contacto   ");

    font.setBold(false);
    painter.setFont(font);
    painter.drawText(QRectF(posX + 150.0F + 1000.0F, posY + 50.0F, 5500.0f, padding_upbottom),
                     Qt::AlignLeft, ": "+contacto_persona);

    posY += padding_upbottom;
    font.setBold(true);
    painter.setFont(font);
    painter.drawText(QRectF(posX + 150.0F, posY + 50.0F, 1000.0f + 50.0F, padding_upbottom),
                     Qt::AlignLeft, "Placa   ");
    font.setBold(false);
    painter.setFont(font);
    painter.drawText(QRectF(posX + 150.0F + 1000.0F, posY + 50.0F, 5500.0f, padding_upbottom),
                     Qt::AlignLeft, ": "+placa);

    if(documento.compare(NCREDITO) == 0){
        posY += padding_upbottom;
        font.setBold(true);
        painter.setFont(font);
        painter.drawText(QRectF(posX + 150.0F, posY + 50.0F, 1000.0f + 50.0F, padding_upbottom),
                         Qt::AlignLeft, "Motivo   ");

        QString responseCode;
        if(responseCode_discrepancia.compare("01") == 0){
            responseCode = "Anulacion de la operacion";
        }
        if(responseCode_discrepancia.compare("02") == 0){
            responseCode = "Anulacion por error en el RUC";
        }
        if(responseCode_discrepancia.compare("06") == 0){
            responseCode = "Devolucion total";
        }
        if(responseCode_discrepancia.compare("07") == 0){
            responseCode = "Devolucion parcial";
        }
        font.setBold(false);
        painter.setFont(font);
        painter.drawText(QRectF(posX + 150.0F + 1000.0F, posY + 50.0F, 5500.0f, padding_upbottom),
                         Qt::AlignLeft, ": "+responseCode_discrepancia+" - "+responseCode.toUpper()+" - "+descripcion_discrepancia);

        QString str_query = "SELECT c2.fecha_emision, c2.serie, c2.numero";
        str_query += " FROM comprobante c";
        str_query += " LEFT JOIN comprobante_has_comprobante ch ON ch.comprobante_id = c.id";
        str_query += " LEFT JOIN comprobante c2 ON ch.comprobante_id1 = c2.id";
        str_query += " WHERE c.operacion_item_nombre='"+operacion+"'";
        str_query += " AND c.tipo_item_nombre='"+documento+"'";
        str_query += " AND c.serie='"+serie+"'";
        str_query += " AND c.numero='"+numero+"'";

        QSqlQuery query;
        qDebug()<<str_query;
        if(query.exec(str_query)){
            query.next();
            QDateTime dt_ref = query.value(0).toDateTime();
            QString serie_ref = query.value(1).toString();
            QString numero_ref = query.value(2).toString();
            posY += padding_upbottom;
            font.setBold(true);
            painter.setFont(font);
            painter.drawText(QRectF(posX + 150.0F, posY + 50.0F, 1000.0f + 50.0F, padding_upbottom),
                             Qt::AlignLeft, "Referencia   ");
            font.setBold(false);
            painter.setFont(font);
            painter.drawText(QRectF(posX + 150.0F + 1000.0F, posY + 50.0F, 5500.0f, padding_upbottom),
                             Qt::AlignLeft, ": "+dt_ref.toString("dd-MM-yyyy")+" - "+serie_ref+"-"+numero_ref);
        }
    }

    float height = posY - tempPosY + padding_upbottom;
    //painter.drawLine(QPointF(posX, posY += 350.0F), QPointF(9000.0f, posY));
    QPainterPath path2;
    path2.addRoundedRect(QRectF(posX + 6500.0F + 150.0F, tempPosY, 2350.0f, 100.0F + height), 50, 50);
    painter.drawPath(path2);

    path2.addRoundedRect(QRectF(posX, tempPosY, 6600.0f, 100.0F + height), 50, 50);
    painter.drawPath(path2);

    //posY += 100.0F + height + 50.0F;
    posY += 100.0F + 50.0F + padding_upbottom;
    QPainterPath path3;
    //painter.setRenderHint(QPainter::Antialiasing);
    //painter.setBackgroundMode(Qt::TransparentMode);
    path3.addRoundedRect(QRectF(posX, posY, 9000.0f, padding_upbottom), 50, 50);
    painter.fillPath(path3, QBrush(QColor(220, 220, 220)));
    painter.drawPath(path3);

    font.setBold(true);
    painter.setFont(font);
    painter.drawText(QRectF(posX, posY, 500.0f, padding_upbottom),
                     Qt::AlignCenter, "CANT.");
    painter.drawText(QRectF(posX+500.0F, posY, 500.0f, padding_upbottom),
                     Qt::AlignCenter, "UM");
    /*painter.drawText(QRectF(posX+1000.0, posY, 500.0f, padding_upbottom),
                     Qt::AlignCenter, "CÓD.");*/
    painter.drawText(QRectF(posX+1000.0F, posY, 6000.0f, padding_upbottom),
                     Qt::AlignCenter, "DESCRIPCIÓN");
    painter.drawText(QRectF(posX+7000.0F, posY, 1000.0f, padding_upbottom),
                    Qt::AlignCenter, "P/U");
    painter.drawText(QRectF(posX+8000.0F, posY, 1000.0f, padding_upbottom),
                    Qt::AlignCenter, "IMPORTE");

    font.setBold(false);
    painter.setFont(font);
    i = 0;
    int old_posY = posY;

    //QPen myPen(Qt::black, 2, Qt::SolidLine);
    //myPen.setColor(Qt::black);
    myPen.setWidth(0);
    //myPen.setStyle(Qt::SolidLine);
    painter.setPen(myPen);
    // ////////////////////////////////////////////////////////////////////////////////////////////////////////////

    posY += 50.0F;
    qDebug()<<"for";
    for(int i=0; i<nombres.size(); i++){
        QString nombre = nombres[i];

        QString unidad = unidades[i];
        QString str_cantidad = cantidades[i];
        str_cantidad.replace(",", "");
        qDebug()<<"for";
        QString cantidad = QString().setNum(str_cantidad.toDouble(), 'f', 2);
        qDebug()<<"end for";
        QString str_precio = precios[i];
        str_precio.replace(",", "");
        QString precio = QString().setNum(str_precio.toDouble(), 'f', 2);
        double pu = str_precio.toDouble()/str_cantidad.toDouble();
        QString p_unit = QString().setNum(pu, 'f', 2);


        nombre.replace("\t", " ");
        nombre.replace("\n", " ");
        nombre.replace("\r", " ");

        float altura = 0.0F;
        int length_limit = 55;
        if(nombre.length() > length_limit){
            int recorrido = 0;
            while(recorrido < nombre.length()) {
                if(nombre[recorrido+length_limit-1] == ' '){
                    painter.drawText(QRectF(posX+1000.0F, posY += padding_upbottom, 6000.0f, padding_upbottom),
                                     Qt::AlignLeft, nombre.mid(recorrido, length_limit));
                    recorrido += length_limit;
                    altura += padding_upbottom;
                }else{
                    if(nombre[recorrido+length_limit] == ' '){
                        painter.drawText(QRectF(posX+1000.0F, posY += padding_upbottom, 6000.0f, padding_upbottom),
                                         Qt::AlignLeft, nombre.mid(recorrido, length_limit));
                        recorrido += length_limit;
                        altura += padding_upbottom;
                    }else{
                        int i = recorrido+length_limit-2, count=0;
                        while(nombre[i] != ' ' && i >= recorrido){
                            i--;
                            count++;
                        }
                        if(count == length_limit-1){
                            painter.drawText(QRectF(posX+1000.0F, posY += padding_upbottom, 6000.0f, padding_upbottom),
                                             Qt::AlignLeft, nombre.mid(recorrido, length_limit));
                            recorrido += length_limit;
                            altura += padding_upbottom;
                        }else{
                            painter.drawText(QRectF(posX+1000.0F, posY += padding_upbottom, 6000.0f, padding_upbottom),
                                             Qt::AlignLeft, nombre.mid(recorrido, length_limit-count-1));
                            recorrido += length_limit-count-1;
                            altura += padding_upbottom;
                        }
                    }
                }

            }

        }else{

            posY += padding_upbottom;
            painter.drawText(QRectF(posX+1000.0F, posY, 6000.0f, padding_upbottom),
                             Qt::AlignLeft, nombre);
            altura += padding_upbottom;
        }

        qDebug()<<"set";
        painter.drawText(QRectF(posX, posY-altura+padding_upbottom, 1000.0f, altura),
                        Qt::AlignLeft, cantidad);

        painter.drawText(QRectF(posX+500.0F, posY-altura+padding_upbottom, 1000.0f, altura),
                        Qt::AlignLeft, unidad);

        qDebug()<<"set precios";
        painter.drawText(QRectF(posX+7000.0F, posY-altura+padding_upbottom, 1000.0f, altura),
                        Qt::AlignRight | Qt::AlignTop, QString("%L1").arg(p_unit.toDouble(), 0, 'f', 2)+" ");
        //painter.drawRect(QRectF(posX+7000.0F, posY-altura+200.0F, 1000.0f, altura));

        painter.drawText(QRectF(posX+8000.0F, posY-altura+padding_upbottom, 1000.0f, altura),
                        Qt::AlignRight | Qt::AlignTop, QString("%L1").arg(precio.toDouble(), 0, 'f', 2)+" ");
        qDebug()<<"end set";
    }
    qDebug()<<"end for";
    // //////////////////////////////////////////////////////////////////////////////////////////////////

    //QPen myPen(Qt::black, 2, Qt::SolidLine);
    //myPen.setColor(Qt::black);
    myPen.setWidth(2);
    //myPen.setStyle(Qt::SolidLine);
    painter.setPen(myPen);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.setBackgroundMode(Qt::TransparentMode);
    QPainterPath path4;
    path4.addRoundedRect(QRectF(posX, old_posY + padding_upbottom, 9000.0f, posY-old_posY+100.0F), 50, 50);
    painter.fillPath(path4, QBrush(Qt::transparent));
    painter.drawPath(path4);

    //painter.setRenderHint(QPainter::Antialiasing);
    //painter.setBackgroundMode(Qt::TransparentMode);
    //path.addRoundedRect(QRectF(posX, posY+200.0F, 6950.0f, 450.0F), 50, 50);
    //painter.fillPath(path, QBrush(Qt::transparent));
    //painter.drawPath(path);

    font.setBold(true);
    painter.setFont(font);

    painter.drawText(QRectF(posX+50.0F, posY+450.0F, 9000.0f, 150.0F),
                    Qt::AlignLeft, SYSTEM->generate_cbc_value(total_importe, 0)+ " "+str_moneda);


    // //////////////////////////////////////////////////////////////////////////////////////////////////

    double val_total = total_importe;

    QPainterPath path_total;
    //painter.setRenderHint(QPainter::Antialiasing);
    //painter.setBackgroundMode(Qt::TransparentMode);
    path_total.addRoundedRect(QRectF(posX+7000.0F-250.0F, posY+200.0F+100.0F, 990.0f+250.0F, 550.0f), 50, 50);
    painter.fillPath(path_total, QBrush(QColor(220, 220, 220)));
    painter.drawPath(path_total);

    QPainterPath path_total_importe;

    path_total_importe.addRoundedRect(QRectF(posX+8010.0F, posY+200.0F+100.0F, 990.0f, 550.0f), 50, 50);
    painter.fillPath(path_total_importe, QBrush(QColor(255, 255, 255)));
    painter.drawPath(path_total_importe);


    QString simbolo_moneda;
    if(moneda == 0)
        simbolo_moneda = "S/ ";
    else
        simbolo_moneda = "$ ";
    font.setBold(true);
    painter.setFont(font);
    painter.drawText(QRectF(posX+7000.0F, (posY+=200.0F)+100.0F+50.0F, 1000.0f, padding_upbottom),
                    Qt::AlignRight, "Sub-Total "+simbolo_moneda);
    //painter.drawRect(QRectF(posX+7000.0F, posY, 1000.0f, padding_upbottom));

    painter.drawText(QRectF(posX+8000.0F, posY+100.0F+50.0F, 1000.0f, padding_upbottom),
                    Qt::AlignRight, QString("%L1").arg(val_total / (1.0 + 0.18), 0, 'f', 2)+" ");
    //painter.drawRect(QRectF(posX+8000.0F, posY, 1000.0f, padding_upbottom));

    painter.drawText(QRectF(posX+7000.0F, (posY+=padding_upbottom)+100.0F+50.0F, 1000.0f, padding_upbottom),
                    Qt::AlignRight, "IGV 18% "+simbolo_moneda);
    //painter.drawRect(QRectF(posX+7000.0F, posY, 1000.0f, padding_upbottom));

    painter.drawText(QRectF(posX+8000.0F, posY+100.0F+50.0F, 1000.0f, padding_upbottom),
                    Qt::AlignRight, QString("%L1").arg(val_total / (1.0 + 0.18)*0.18, 0, 'f', 2)+" ");
    //painter.drawRect(QRectF(posX+8000.0F, posY, 1000.0f, padding_upbottom));

    painter.drawText(QRectF(posX+7000.0F-250.0F, (posY+=padding_upbottom)+100.0F+50.0F, 1000.0f+250.0F, padding_upbottom),
                    Qt::AlignRight, "Importe Tot. "+simbolo_moneda);
    //painter.drawRect(QRectF(posX+7000.0F, posY, 1000.0f, padding_upbottom));

    painter.drawText(QRectF(posX+8000.0F, posY+100.0F+50.0F, 1000.0f, padding_upbottom),
                    Qt::AlignRight, QString("%L1").arg(val_total, 0, 'f', 2)+" ");
    //painter.drawRect(QRectF(posX+8000.0F, posY, 1000.0f, padding_upbottom));



    // ////////////////////////////////////////////////////////////////////////////////////////

    posY += padding_upbottom*3.0;
    if(documento.compare(TICKET) != 0){

        font.setBold(false);
        font.setPointSize(7);
        painter.setFont(font);
        painter.drawText(QRectF(posX, posY, 9000.0f, 450.0F),
                        Qt::AlignLeft, "* Una vez salida la mercadería no hay lugar de devolución ni cambio."
                                       "\n   La mercadería viaja por cuenta y riesgo del comprador."
                                       "\n   La Garantía queda inválida si no se protege.");
        font.setBold(true);
        font.setPointSize(8);

        QPainterPath path_resumen;
        path_resumen.addRoundedRect(QRectF(posX, posY, 7000.0f, 2000.0F), 50, 50);
        painter.fillPath(path_resumen, QBrush(Qt::transparent));
        painter.drawPath(path_resumen);

        path_resumen.addRoundedRect(QRectF(posX+7050.0F, posY, 2000.0f, 2000.0f), 50, 50);
        painter.fillPath(path_resumen, QBrush(QBrush(Qt::transparent)));
        painter.drawPath(path_resumen);

        //QString correo, contacto;
        /*if(SYSTEM->sistema == Sistema::PRINCIPAL){
            correo = "coorporacionmerycruz@gmail.com";
            contacto = "TELEF: TALLER 545923 CEL. 941083173";
        }else{
            correo = "coorporacionmerycruz@gmail.com";
            contacto = "TELEF: TALLER 545923 CEL. 941083173";
        }*/
        QString resumen;
        if(digestValue.length() != 0){
            resumen = "\nResumen: "+digestValue;
        }
        painter.drawText(QRectF(posX+50.0F, posY+450.0F, 7000.0f, 300.0F),
                        Qt::AlignLeft, "Representación impresa de la "+documento.toUpper()+" ELECTRÓNICA, "
                                       //"\nCorreo: "+correo+", "+contacto+""
                                       "\nAutorizado mediante Resolución de Intendencia No. 034-005-0005315"
                                       +resumen);
        QString tipo_documento_qrcode, tipo_documento;
        if(documento.compare(FACTURA) == 0) tipo_documento_qrcode = "1";
        if(documento.compare(BOLETA) == 0) tipo_documento_qrcode = "3";
        if(codigo_persona.length() == 11) tipo_documento = "6";
        if(codigo_persona.length() == 8) tipo_documento = "1";
        if(codigo_persona.length() == 0) tipo_documento = "0";
        QString text = str_ruc + " | " + tipo_documento_qrcode + " | " + serie + " | " +
            numero + " | " + QString("%L1").arg(val_total / (1.0 + 0.18)*0.18, 0, 'f', 2) + " | " +
            QString("%L1").arg(val_total, 0, 'f', 2) + " | " + fecha_emision.toString("dd-MM-yyyy") + " | " +
            tipo_documento + " | " + codigo_persona + " | " + digestValue + " | " + signatureValue;
        painter.drawImage(QRectF(posX+7075.0F, posY+25.0F, 1950.0f, 1950.0F),
                         SYSTEM->print_qrcode(text, ".svg"));


    }

    //float space = 450.0F + 600.0F;

    /*
    font.setBold(true);
    painter.setFont(font);
    painter.drawText(QRectF(posX+50.0F, 12800.0F+400.0F+30.0F, 2800.0f, padding_upbottom),
                    Qt::AlignLeft, "CUENTA BCO. CREDITO  ");
    painter.drawText(QRectF(posX+50.0F, padding_upbottom + 12800.0F+400.0F+30.0F, 2800.0f, padding_upbottom),
                    Qt::AlignLeft, "CUENTA BCO. CREDITO CCI  ");
    painter.drawText(QRectF(posX+50.0F, 400.0F + 12800.0F+400.0F+30.0F, 2800.0f, padding_upbottom),
                    Qt::AlignLeft, "CUENTA BCO. CAJA AREQUIPA  ");
    painter.drawText(QRectF(posX+50.0F, 550.0F + 12800.0F+400.0F+30.0F, 2800.0f, padding_upbottom),
                    Qt::AlignLeft, "CUENTA BCO. CAJA AREQUIPA CCI  ");

    space = 450.0F + 600.0F;

    painter.drawText(QRectF(posX+2800.0F, 12800.0F+400.0F+30.0F, 2800.0f, padding_upbottom),
                    Qt::AlignLeft, ": 215-1830120-0-77");
    painter.drawText(QRectF(posX+2800.0F, padding_upbottom + 12800.0F+400.0F+30.0F, 2800.0f, padding_upbottom),
                    Qt::AlignLeft, ": 00221500183012007722");
    painter.drawText(QRectF(posX+2800.0F, 400.0F + 12800.0F+400.0F+30.0F, 2800.0f, padding_upbottom),
                    Qt::AlignLeft, ": 00049184202100002001");
    painter.drawText(QRectF(posX+2800.0F, 550.0F + 12800.0F+400.0F+30.0F, 2800.0f, 150.0F),
                    Qt::AlignLeft, ": 803-060-110513859149-36");
*/

    painter.end();


    QFile::copy(QDir::currentPath() + "/" + fileName, QDir::currentPath() + "/../comprobantes/" + fileName);
    // ////////////////////////////////////////////////////////////////////////////////////////
    QString app_dir = QCoreApplication::applicationDirPath();

    QString cmp_release = app_dir.mid(app_dir.length()-8, 9);
    QString str_rel = "";
    //qDebug() << cmp_release << Qt::endl;
    if(cmp_release.compare("/release") == 0){
        str_rel = "/release";
        //qDebug() << str_rel << Qt::endl;
    }

    app_dir = app_dir.mid(0, app_dir.length() - str_rel.length());
    app_dir.replace("/","\\");
    app_dir = "\"" + app_dir + "\\" + fileName + "\"";

    //QString command = "\"C:\\Program Files\\SumatraPDF\\SumatraPDF.exe\" -print-to-default -silent " + app_dir;

    QString command = "\"C:\\Program Files (x86)\\Adobe\\Acrobat Reader DC\\Reader\\AcroRd32.exe\""
                      //" /p " + app_dir;
                    + QString(" ") + app_dir;

    qDebug() << command << Qt::endl;
    if(isPreview == 1)
        QProcess::startDetached("\"C:/Program Files (x86)/Adobe/Acrobat Reader DC/Reader/AcroRd32.exe\"",
                            QStringList()<<fileName);
}

void Sistema::generatePDF(QWidget* parent, QString comprobanteID)
{
    QString str_query;
    str_query = "(SELECT c.serie, c.numero, c.fecha_emision, c.delivery, c.vuelto, c.pago_item_nombre";
    str_query += ", c.direccion, c.nombre, cd.digestValue, '', 0, c.tipo_item_nombre";
    str_query += " FROM comprobante c LEFT JOIN comprobante_data cd ON c.id = cd.comprobante_id WHERE c.id='"+comprobanteID+"')";
    str_query += "UNION ALL";
    str_query += "(SELECT per.cod, per.nombre, per.direccion, per.tipo_item_nombre, '', '', '', '', '', '', '', '' FROM comprobante_has_persona com_h_per";
    str_query += " JOIN persona per ON per.cod = com_h_per.persona_cod";
    str_query += " WHERE com_h_per.comprobante_id='"+comprobanteID+"')";
    str_query += "UNION ALL";
    str_query += "(SELECT com_h_prod.cantidad, 'UND', com_h_prod.nombre, com_h_prod.precio, prod.codigo, com_h_prod.icbper, '', '', '', '', '', '' FROM comprobante_has_producto com_h_prod";
    str_query += " JOIN producto prod ON prod.id = com_h_prod.producto_id";
    str_query += " WHERE com_h_prod.comprobante_id='"+comprobanteID+"')";
    QSqlQuery query;

    qDebug()<<str_query<<endl;
    if(query.exec(str_query)){
        query.next();
        QString serie = query.value(0).toString();
        QString numero = query.value(1).toString();
        QDateTime dt = query.value(2).toDateTime();
        double delivery_query = query.value(3).toDouble();
        double vuelto_query = query.value(4).toDouble();
        QString pago_query = query.value(5).toString();
        QString direccion_query = query.value(6).toString();
        QString nombre_query = query.value(7).toString();
        QString digestValue = query.value(8).toString();
        QString contacto = query.value(9).toString();
        int moneda = query.value(10).toInt();
        QString documento = query.value(11).toString();

        query.next();
        QString cod = query.value(0).toString();
        //QString nombre_query = query.value(1).toString();
        //QString direccion_query = query.value(2).toString();
        QString tipo_persona = query.value(3).toString();

        if(tipo_persona.compare(Persona::cliente_eventual) == 0 || tipo_persona.compare(Persona::cliente_delivery) == 0){
            cod = "";
        }
        if(cod.compare("00000002") == 0){
            cod = "";
        }

        QString str_ruc = "20605340360";

        QString fileName = QString("VENTAS.PDF");
        if(documento.compare(BOLETA) == 0){
            fileName = QString(str_ruc+"-"+"03"+"-"+serie+"-"+numero+".PDF");
        }
        if(documento.compare(FACTURA) == 0){
            fileName = QString(str_ruc+"-"+"01"+"-"+serie+"-"+numero+".PDF");
        }
        if(documento.compare(NCREDITO) == 0){
            fileName = QString(str_ruc+"-"+"07"+"-"+serie+"-"+numero+".PDF");
        }
        QFile file(fileName);
        file.remove();
        QPrinter printer(QPrinter::HighResolution);

        printer.setOutputFormat(QPrinter::PdfFormat);
        printer.setOutputFileName(fileName);
        //printer.setResolution(524);
        printer.setPageSize(QPageSize(QPageSize::A4));

        //printer.setFullPage(true);
        printer.setPageMargins(QMarginsF(0, 0, 0, 0));

        QPainter painter;
        painter.begin(&printer);

        QPen myPen(Qt::black, 2, Qt::SolidLine);
        painter.setPen(myPen);

        float posX = 450.0F;
        float posY = 450.0F;

        painter.drawImage(QRectF(posX, posY, 6500.0f, 2400.0f),
                         QImage(":/new/Iconos/logo.png"));

        QFont font;
        painter.drawRect(QRectF(posX + 6500.0F + 150.0F, posY, 2350.0f, 2400.0f));

        font.setFamily("Times New Roman");
        font.setPointSize(10);
        font.setUnderline(false);
        font.setBold(true);
        painter.setFont(font);



        QString temp_documento;

        if(documento.compare(TICKET) == 0){
            temp_documento = "Pre-Venta";
        }
        if(documento.compare(BOLETA) == 0){
            temp_documento = QString()+BOLETA;
            painter.drawText(QRectF(posX + 6500.0F + 150.0F, posY+750.0F, 2350.0f, 200.0f),
                             Qt::AlignCenter, "ELECTRONICA");
        }
        if(documento.compare(FACTURA) == 0){
            temp_documento = QString()+FACTURA;
            painter.drawText(QRectF(posX + 6500.0F + 150.0F, posY+750.0F, 2350.0f, 200.0f),
                             Qt::AlignCenter, "ELECTRONICA");
        }
        if(documento.compare(NCREDITO) == 0){
            temp_documento = "NOTA DE CREDITO";
            painter.drawText(QRectF(posX + 6500.0F + 150.0F, posY+750.0F, 2350.0f, 200.0f),
                             Qt::AlignCenter, "ELECTRONICA");
        }
        painter.drawText(QRectF(posX + 6500.0F + 150.0F, posY+500.0F, 2350.0f, 200.0f),
                         Qt::AlignCenter, temp_documento.toUpper());

        painter.drawText(QRectF(posX + 6500.0F + 150.0F, posY+1000.0F, 2350.0f, 200.0f),
                         Qt::AlignCenter, "RUC: "+str_ruc);
        painter.drawText(QRectF(posX + 6500.0F + 150.0F, posY+1500.0F, 2350.0f, 200.0f),
                         Qt::AlignCenter, serie+" - "+numero);

        //  /////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
        posY = 450.0F + 2400.0F + 150.0F;

        painter.drawLine(QPointF(posX, posY), QPointF(9000.0f, posY));

        font.setFamily("Times New Roman");
        font.setPointSize(10);
        font.setUnderline(false);
        font.setBold(true);
        painter.setFont(font);
        painter.drawText(QRectF(posX, posY += 150.0F, 1500.0f, 200.0f),
                         Qt::AlignLeft, "Fecha Emision   ");
        font.setBold(false);
        painter.setFont(font);
        painter.drawText(QRectF(posX+1500.F, posY, 7500.0f, 200.0f),
                         Qt::AlignLeft, dt.date().toString("dd/MM/yyyy"));

        font.setFamily("Times New Roman");
        font.setPointSize(10);
        font.setUnderline(false);
        font.setBold(true);
        painter.setFont(font);

        painter.drawText(QRectF(posX, posY += 200.0F, 1500.0f, 200.0f),
                         Qt::AlignLeft, "Señor(es)   ");
        font.setBold(false);
        painter.setFont(font);
        painter.drawText(QRectF(posX+1500.0F, posY, 7500.0f, 200.0f),
                         Qt::AlignLeft, nombre_query);
        if(cod.length() == 8){
            font.setBold(true);
            painter.setFont(font);

            painter.drawText(QRectF(posX, posY += 200.0F, 1500.0f, 200.0f),
                             Qt::AlignLeft, "DNI     ");
            font.setBold(false);
            painter.setFont(font);
            painter.drawText(QRectF(posX+1500.0F, posY, 7500.0f, 200.0f),
                             Qt::AlignLeft, cod);
        }

        if(cod.length() == 11){
            font.setBold(true);
            painter.setFont(font);

            painter.drawText(QRectF(posX, posY += 200.0F, 1500.0f, 200.0f),
                         Qt::AlignLeft, "RUC   ");
            font.setBold(false);
            painter.setFont(font);
            painter.drawText(QRectF(posX+1500.0F, posY, 7500.0f, 200.0f),
                             Qt::AlignLeft, cod);
        }
        if(cod.length() != 11 || cod.length() != 8){

        }

        font.setBold(true);
        painter.setFont(font);
        painter.drawText(QRectF(posX, posY += 200.0F, 1500.0f, 200.0f),
                         Qt::AlignLeft, "Direccion   ");
        font.setBold(false);
        painter.setFont(font);
        painter.drawText(QRectF(posX+1500.0F, posY, 7500.0f, 200.0f),
                         Qt::AlignLeft, direccion_query);

        font.setBold(true);
        painter.setFont(font);
        painter.drawText(QRectF(posX, posY += 200.0F, 1500.0f, 200.0f),
                         Qt::AlignLeft, "Tel/Cel   ");
        font.setBold(false);
        painter.setFont(font);
        painter.drawText(QRectF(posX+1500.0F, posY, 7500.0f, 200.0f),
                         Qt::AlignLeft, contacto);

        font.setFamily("Times New Roman");
        font.setPointSize(20);
        font.setUnderline(false);
        painter.setFont(font);

        painter.drawLine(QPointF(posX, posY += 350.0F), QPointF(9000.0f, posY));

        posY += 150.0F;

        font.setFamily("Times New Roman");
        font.setPointSize(10);
        font.setUnderline(false);
        font.setBold(true);
        painter.setFont(font);
        painter.drawText(QRectF(posX, posY, 500.0f, 200.0f),
                         Qt::AlignLeft, "NUM");
        painter.drawRect(QRectF(posX, posY, 500.0f, 200.0f));

        painter.drawText(QRectF(posX+500.0F, posY, 4500.0f, 200.0f),
                         Qt::AlignLeft, "DESCRIPCION");
        painter.drawRect(QRectF(posX+500.0F, posY, 4500.0f, 200.0f));

        painter.drawText(QRectF(posX+5000.0F, posY, 1000.0f, 200.0f),
                        Qt::AlignLeft, "UNIDAD");
        painter.drawRect(QRectF(posX+5000.0F, posY, 1000.0f, 200.0f));

        painter.drawText(QRectF(posX+6000.0F, posY, 1000.0f, 200.0f),
                        Qt::AlignLeft, "CANTIDAD");
        painter.drawRect(QRectF(posX+6000.0F, posY, 1000.0f, 200.0f));

        painter.drawText(QRectF(posX+7000.0F, posY, 1000.0f, 200.0f),
                        Qt::AlignLeft, "P. UNIT");
        painter.drawRect(QRectF(posX+7000.0F, posY, 1000.0f, 200.0f));

        painter.drawText(QRectF(posX+8000.0F, posY, 1000.0f, 200.0f),
                        Qt::AlignLeft, "TOTAL");
        painter.drawRect(QRectF(posX+8000.0F, posY, 1000.0f, 200.0f));

        int i = 0;
        double total = 0.0, icbper= 0.0;
        while(query.next()){
            QString nombre = query.value(2).toString();
            QString unidad = query.value(1).toString();
            QString cantidad = QString().setNum(query.value(0).toString().toDouble(), ' ', 2);
            QString precio = QString().setNum(query.value(3).toString().toDouble(), ' ', 2);
            double pu = precio.toDouble()/cantidad.toDouble();
            QString p_unit = QString().setNum(pu, ' ', 2);
            total += precio.toDouble();

            icbper += query.value(5).toDouble();

            p_unit = QString("%L1").arg(p_unit.toDouble(), 0, 'f', 2);
            precio = QString("%L1").arg(precio.toDouble(), 0, 'f', 2);


            nombre.replace("\t", " ");
            nombre.replace("\n", " ");
            nombre.replace("\r", " ");

            float altura = 0.0F;
            int size = 35;
            if(nombre.length() > size){
                int recorrido = 0;
                while(recorrido < nombre.length()) {
                    if(nombre[recorrido+size-1] == ' '){
                        painter.drawText(QRectF(posX+500.0F, posY += 200.0F, 4500.0f, 200.0f),
                                         Qt::AlignLeft, nombre.mid(recorrido, size));
                        recorrido += size;
                        altura += 200.0F;
                    }else{
                        if(nombre[recorrido+size] == ' '){
                            painter.drawText(QRectF(posX+500.0F, posY += 200.0F, 4500.0f, 200.0f),
                                             Qt::AlignLeft, nombre.mid(recorrido, size));
                            recorrido += size;
                            altura += 200.0F;
                        }else{
                            if((recorrido+size) > nombre.length()){
                                painter.drawText(QRectF(posX+500.0F, posY += 200.0F, 4500.0f, 200.0f),
                                                 Qt::AlignLeft, nombre.mid(recorrido));
                                recorrido += size;
                                altura += 200.0F;
                                break;
                            }
                            int i = recorrido+size-2, count=0;
                            while(nombre[i] != ' ' && i >= recorrido){
                                i--;
                                count++;
                            }
                            if(count == size-1){
                                painter.drawText(QRectF(posX+500.0F, posY += 200.0F, 4500.0f, 200.0f),
                                                 Qt::AlignLeft, nombre.mid(recorrido, size));
                                recorrido += size;
                                altura += 200.0F;
                            }else{
                                painter.drawText(QRectF(posX+500.0F, posY += 200.0F, 4500.0f, 200.0f),
                                                 Qt::AlignLeft, nombre.mid(recorrido, size-count-1));
                                recorrido += size-count-1;
                                altura += 200.0F;
                            }
                        }
                    }

                }

            }else{

                posY += 200.0F;
                painter.drawText(QRectF(posX+500.0F, posY, 4500.0f, 200.0f),
                                 Qt::AlignLeft, nombre);
                altura += 200.0F;
            }

            font.setFamily("Times New Roman");
            font.setPointSize(10);
            font.setUnderline(false);
            font.setBold(true);
            painter.setFont(font);
            painter.drawText(QRectF(posX, posY-altura+200.0F, 500.0f, altura),
                             Qt::AlignLeft, QString().setNum(i+1));
            painter.drawRect(QRectF(posX, posY-altura+200.0F, 500.0f, altura));

            painter.drawRect(QRectF(posX+500.0F, posY-altura+200.0F, 4500.0f, altura));

            painter.drawText(QRectF(posX+5000.0F, posY-altura+200.0F, 1000.0f, altura),
                            Qt::AlignLeft, unidad);
            painter.drawRect(QRectF(posX+5000.0F, posY-altura+200.0F, 1000.0f, altura));

            painter.drawText(QRectF(posX+6000.0F, posY-altura+200.0F, 1000.0f, altura),
                            Qt::AlignLeft, cantidad);
            painter.drawRect(QRectF(posX+6000.0F, posY-altura+200.0F, 1000.0f, altura));

            painter.drawText(QRectF(posX+7000.0F, posY-altura+200.0F, 1000.0f, altura),
                            Qt::AlignLeft, p_unit);
            painter.drawRect(QRectF(posX+7000.0F, posY-altura+200.0F, 1000.0f, altura));

            painter.drawText(QRectF(posX+8000.0F, posY-altura+200.0F, 1000.0f, altura),
                            Qt::AlignRight, precio);
            painter.drawRect(QRectF(posX+8000.0F, posY-altura+200.0F, 1000.0f, altura));

            i++;
        }
        painter.drawText(QRectF(posX, posY+400.0F, 7000.0f, 150.0F),
                        Qt::AlignLeft, SYSTEM->generate_cbc_value(total, 0));

        // //////////////////////////////////////////////////////////////////////////////////////////////////
        font.setFamily("Times New Roman");
        font.setPointSize(10);
        font.setUnderline(false);
        font.setBold(true);
        painter.setFont(font);

        double val_total = total;

        QString str_moneda;
        if(moneda == 0)
            str_moneda = "S/.";
        else
            str_moneda = "$";
        painter.drawText(QRectF(posX+7000.0F, posY+=200.0F, 1000.0f, 200.0F),
                        Qt::AlignRight, "Sub-Total "+str_moneda);
        painter.drawRect(QRectF(posX+7000.0F, posY, 1000.0f, 200.0F));

        painter.drawText(QRectF(posX+8000.0F, posY, 1000.0f, 200.0F),
                        Qt::AlignRight, QString("%L1").arg(val_total / (1.0 + 0.18), 0, 'f', 2));
        painter.drawRect(QRectF(posX+8000.0F, posY, 1000.0f, 200.0F));

        painter.drawText(QRectF(posX+7000.0F, posY+=200.0F, 1000.0f, 200.0F),
                        Qt::AlignRight, "IGV "+str_moneda);
        painter.drawRect(QRectF(posX+7000.0F, posY, 1000.0f, 200.0F));

        painter.drawText(QRectF(posX+8000.0F, posY, 1000.0f, 200.0F),
                        Qt::AlignRight, QString("%L1").arg(val_total / (1.0 + 0.18)*0.18, 0, 'f', 2));
        painter.drawRect(QRectF(posX+8000.0F, posY, 1000.0f, 200.0F));

        painter.drawText(QRectF(posX+7000.0F, posY+=200.0F, 1000.0f, 200.0F),
                        Qt::AlignRight, "ICBPER "+str_moneda);
        painter.drawRect(QRectF(posX+7000.0F, posY, 1000.0f, 200.0F));

        painter.drawText(QRectF(posX+8000.0F, posY, 1000.0f, 200.0F),
                        Qt::AlignRight, QString("%L1").arg(icbper, 0, 'f', 2));
        painter.drawRect(QRectF(posX+8000.0F, posY, 1000.0f, 200.0F));

        painter.drawText(QRectF(posX+7000.0F, posY+=200.0F, 1000.0f, 200.0F),
                        Qt::AlignRight, "TOTAL "+str_moneda);
        painter.drawRect(QRectF(posX+7000.0F, posY, 1000.0f, 200.0F));

        painter.drawText(QRectF(posX+8000.0F, posY, 1000.0f, 200.0F),
                        Qt::AlignRight, QString("%L1").arg(val_total+icbper, 0, 'f', 2));
        painter.drawRect(QRectF(posX+8000.0F, posY, 1000.0f, 200.0F));

        if(digestValue.length() != 0)
            painter.drawText(QRectF(posX, posY+=400.0F, 9000.0f, 200.0F),
                            Qt::AlignCenter, "Hash: "+digestValue);

        painter.end();


        QFile::copy(QDir::currentPath() + "/" + fileName, QDir::currentPath() + "/../comprobantes/" + fileName);
        // ////////////////////////////////////////////////////////////////////////////////////////
        QString app_dir = QCoreApplication::applicationDirPath();

        QString cmp_release = app_dir.mid(app_dir.length()-8, 9);
        QString str_rel = "";
        //qDebug() << cmp_release << endl;
        if(cmp_release.compare("/release") == 0){
            str_rel = "/release";
            //qDebug() << str_rel << endl;
        }

        app_dir = app_dir.mid(0, app_dir.length() - str_rel.length());
        app_dir.replace("/","\\");
        app_dir = "\"" + app_dir + "\\" + fileName + "\"";

        //QString command = "\"C:\\Program Files\\SumatraPDF\\SumatraPDF.exe\" -print-to-default -silent " + app_dir;

        QString command = "\"C:\\Program Files (x86)\\Adobe\\Acrobat Reader DC\\Reader\\AcroRd32.exe\""
                        + QString(" ") + app_dir;
        //this->command = command;


    }
}
void Sistema::epson_vector_text(QVector<QString>& v, QString nombre, int n)
{
    nombre.replace("\t", " ");
    nombre.replace("\n", " ");
    nombre.replace("\r", " ");

    if(nombre.length() > n){
        int recorrido = 0;
        while(recorrido < nombre.length()) {
            if(nombre[recorrido+n-1] == ' '){
                v.push_back(nombre.mid(recorrido, n));
                recorrido += n;
            }else{
                if(nombre[recorrido+n] == ' '){
                    v.push_back(nombre.mid(recorrido, n));
                    recorrido += n;
                }else{
                    int i = recorrido+n-2, count=0;
                    while(nombre[i] != ' '){
                        i--;
                        count++;
                    }
                    if(count == n-1){
                        v.push_back(nombre.mid(recorrido, n));
                        recorrido += n;
                    }else{
                        v.push_back(nombre.mid(recorrido, n-count-1));
                        recorrido += n-count-1;
                    }
                }
            }

        }

    }else{
        v.push_back(nombre);
    }
}
void Sistema::generatePDF_epson(QWidget* parent, QDateTime fecha_inicio, QDateTime fecha_fin, QString cajero, int limit)
{
    QSqlQuery query1, query2, query3;
    float posYFinal = 0.0F;
    int limit_sum = 0;
    SYSTEM->generatePDF_epsonHelper_cab(parent, fecha_inicio, fecha_fin, cajero
                                    , query1, posYFinal, limit_sum, 1000);

    QProcess::execute("taskkill /IM AcroRd32.exe /F");
    QEventLoop eventLoop;
    QTimer tT;
    tT.setSingleShot(true);
    QObject::connect(&tT, SIGNAL(timeout()), &eventLoop, SLOT(quit()));
    tT.start(1000);
    eventLoop.exec();

    QString fileName = QString("REPORTE.PDF");

    QFile file(fileName);
    file.remove();

    QPrinter* printer = new QPrinter(QPrinter::HighResolution);

    //printer->setPageOrientation(QPageLayout::Landscape);
    printer->setOutputFormat(QPrinter::PdfFormat);
    printer->setOutputFileName(fileName);

    //posYFinal = 5400.0F*2.5+400.F;
    SYSTEM->generatePDF_epsonHelper_det(parent, fecha_inicio, fecha_fin, cajero
                                    , query3, posYFinal, limit_sum, limit);
    posYFinal = query3.size()/3600.0F*200.F*80.F+60.F;

    if(posYFinal > 80.0F){
        QPageSize pageSize;
        printer->setPageSize(QPageSize(QSizeF(80.0F, posYFinal)
                                       , QPageSize::Millimeter));
    }else{
        printer->setPageSize(QPageSize(QSizeF(80.0F, 80.81F)
                                       , QPageSize::Millimeter));
    }

    printer->setFullPage(true);
    printer->setPageMargins(QMarginsF(0, 0, 0, 0));

    QPainter painter;
    painter.begin(printer);


    QPen myPen(Qt::black, 2, Qt::SolidLine);
    painter.setPen(myPen);

    float width = 3800.0F;

    float posX = 300.0F;
    float posY = 50.0F;

    float sizePart = 1500.0F;
    float sizeDesc = 1700.0F;

    double cantidad = 0.0, total = 0.0;

    if(1){
        if(SYSTEM->sistema == SYSTEM->BENITA_CAYMA){
            painter.drawImage(QRectF(posX, posY, width-2.0f*posX-100.0F, 300.0f),
                             QImage(":/new/Iconos/logo_benita.png"));

        }else{
            if(SYSTEM->sistema == SYSTEM->AGUSTINA_MIRAFLORES){
                painter.drawImage(QRectF(posX, posY, width-2.0f*posX-100.0F, 300.0f),
                                 QImage(":/new/Iconos/logo_agustina.png"));
            }else{
                if(SYSTEM->sistema == SYSTEM->MORENA_MIRAFLORES){
                    painter.drawImage(QRectF(posX, posY, width-2.0f*posX-100.0F, 300.0f),
                                     QImage(":/new/Iconos/logo_morena_miraflores.png"));
                }else{
                    if(SYSTEM->sistema == SYSTEM->MORENA_CAYMA){
                        painter.drawImage(QRectF(posX, posY, width-2.0f*posX-100.0F, 300.0f),
                                         QImage(":/new/Iconos/logo_morena_cayma.png"));
                    }else{
                        if(SYSTEM->sistema == SYSTEM->BENITA_CAYMA_SEGUNDO_PISO){
                            painter.drawImage(QRectF(posX, posY, width-2.0f*posX-100.0F, 300.0f),
                                             QImage(":/new/Iconos/logo_benita_piso2.png"));

                        }else{
                            if(SYSTEM->sistema == SYSTEM->NEGRITA_LAMBRAMANI){
                                painter.drawImage(QRectF(posX, posY, width-2.0f*posX-100.0F, 300.0f),
                                                  QImage(":/new/Iconos/logo_negrita_lambramani.png"));
                                }else{
                                    painter.drawImage(QRectF(posX, posY, width-2.0f*posX-100.0F, 300.0f),
                                                     QImage(":/new/Iconos/logo_morenita_lambramani.png"));
                                }
                        }
                    }
                }
            }
        }

        posY += 350.0f;

        QFont font;
        font.setFamily("MS Shell Dlg 2");
        font.setPointSize(9);
        font.setUnderline(false);
        font.setBold(true);
        painter.setFont(font);

        painter.drawRect(QRectF(posX, posY, sizePart, 150.0f));
        painter.drawText(QRectF(posX+50.0F, posY, sizePart, 150.0f),
                                     Qt::AlignLeft | Qt::AlignCenter, "TUR. Y RESP.");

        painter.drawRect(QRectF(posX + sizePart + 100.0F, posY, sizePart, 150.0f));

        QString turno;
        /*
        QString turno;
        if(fecha_inicio.time().hour() >= 7 && fecha_inicio.time().hour() < 15){
            turno = "MAÑANA";
        }
        if(fecha_inicio.time().hour() >= 15 || fecha_inicio.time().hour() < 1){
            turno = "TARDE";
        }
        if(fecha_inicio.time().hour() >= 1 && fecha_inicio.time().hour() < 7){
            turno = "NOCHE";
        }*/
        if(SYSTEM->name_usuario.compare("mañana", Qt::CaseInsensitive) == 0)
            turno = "MAÑANA";
        if(SYSTEM->name_usuario.compare("tarde", Qt::CaseInsensitive) == 0)
            turno = "TARDE";
        if(SYSTEM->name_usuario.compare("noche", Qt::CaseInsensitive) == 0)
            turno = "NOCHE";

        painter.drawText(QRectF(posX + sizePart + 100.0F + 50.0F, posY, sizePart, 150.0f),
                                     Qt::AlignLeft | Qt::AlignCenter, cajero);


        posY += 200.0F;
        query1.seek(-1);
        while(query1.next()){
            QString serie = query1.value(0).toString();
            QString min_numero = query1.value(1).toString();
            QString max_numero = query1.value(2).toString();
            QString tipo = query1.value(3).toString();
            qDebug()<<tipo<<endl;

            painter.drawRect(QRectF(posX, posY, sizePart, 150.0f));
            painter.drawText(QRectF(posX+50.0F, posY, sizePart, 150.0f),
                                         Qt::AlignLeft | Qt::AlignCenter, tipo+" INICIO");

            painter.drawRect(QRectF(posX + sizePart + 100.0F, posY, sizePart, 150.0f));

            painter.drawText(QRectF(posX + sizePart + 100.0F + 50.0F, posY, sizePart, 150.0f),
                                         Qt::AlignLeft | Qt::AlignCenter, serie+"-"+min_numero);
            posY += 200.0F;

            painter.drawRect(QRectF(posX, posY, sizePart, 150.0f));
            painter.drawText(QRectF(posX+50.0F, posY, sizePart, 150.0f),
                                         Qt::AlignLeft | Qt::AlignCenter, tipo+" FIN");

            painter.drawRect(QRectF(posX + sizePart + 100.0F, posY, sizePart, 150.0f));

            painter.drawText(QRectF(posX + sizePart + 100.0F + 50.0F, posY, sizePart, 150.0f),
                                         Qt::AlignLeft | Qt::AlignCenter, serie+"-"+max_numero);
            posY += 200.0F;



        }
        painter.drawRect(QRectF(posX, posY, sizePart, 150.0f));
        painter.drawText(QRectF(posX+50.0F, posY, sizePart, 150.0f),
                                     Qt::AlignLeft | Qt::AlignCenter, "FECHA");

        painter.drawRect(QRectF(posX + sizePart + 100.0F, posY, sizePart, 150.0f));

        font.setFamily("MS Shell Dlg 2");
        font.setPointSize(6);
        font.setUnderline(false);
        font.setBold(true);
        painter.setFont(font);
        painter.drawText(QRectF(posX + sizePart + 100.0F + 50.0F, posY, sizePart, 150.0f),
                                     Qt::AlignLeft | Qt::AlignCenter, fecha_inicio.toString("d 'de' MMMM, yyyy"));
        font.setFamily("MS Shell Dlg 2");
        font.setPointSize(8);
        font.setUnderline(false);
        font.setBold(true);
        painter.setFont(font);
        posY += 200.0F;

        painter.drawRect(QRectF(posX, posY, sizePart, 150.0f));
        painter.drawText(QRectF(posX+50.0F, posY, sizePart, 150.0f),
                                     Qt::AlignLeft | Qt::AlignCenter, "HORA CIERRE");

        painter.drawRect(QRectF(posX + sizePart + 100.0F, posY, sizePart, 150.0f));

        painter.drawText(QRectF(posX + sizePart + 100.0F + 50.0F, posY, sizePart, 150.0f),
                                     Qt::AlignLeft | Qt::AlignCenter, fecha_fin.toString("hh:mm:ss a"));
        posY += 200.0F;


        SYSTEM->generatePDF_epsonHelper_tot(parent, fecha_inicio, fecha_fin, cajero
                                        , query2, posYFinal, limit_sum, 1000);
        if(1){
            query2.seek(0);

            QString total = QString().setNum(query2.value(0).toDouble(), ' ', 2);

            painter.drawRect(QRectF(posX, posY, sizePart, 150.0f));
            painter.drawText(QRectF(posX+50.0F, posY, sizePart, 150.0f),
                                         Qt::AlignLeft | Qt::AlignCenter, "TOTAL");

            painter.drawRect(QRectF(posX + sizePart + 100.0F, posY, sizePart, 150.0f));

            painter.drawText(QRectF(posX + sizePart + 100.0F + 50.0F, posY, sizePart, 150.0f),
                                         Qt::AlignLeft | Qt::AlignCenter, "S/."+total);
            posY += 200.0F;
        }

        posY += 100.0F;
        posY += 100.0F;

        int count = 0;
        if(1){
            QFont font;
            font.setFamily("MS Shell Dlg 2");
            font.setPointSize(8);
            font.setUnderline(false);
            font.setBold(true);
            painter.setFont(font);

            painter.drawRect(QRectF(posX, posY, sizeDesc, 200.0f));
            painter.drawText(QRectF(posX, posY, sizeDesc, 200.0f),
                                         Qt::AlignCenter, "DESCRIPCIÓN");

            painter.drawRect(QRectF(posX + sizeDesc, posY, 500.0f, 200.0f));

            painter.drawText(QRectF(posX + sizeDesc, posY, 500.0f, 200.0f),
                                         Qt::AlignCenter, "CANT.");

            painter.drawRect(QRectF(posX + sizeDesc + 500.0F, posY, 900.0f, 200.0f));

            painter.drawText(QRectF(posX + sizeDesc + 500.0F, posY, 900.0f, 200.0f),
                                         Qt::AlignCenter, "IMPORTE S/.");
            posY += 200.0F;

            SYSTEM->generatePDF_epsonHelper_det(parent, fecha_inicio, fecha_fin, cajero
                                            , query3, posYFinal, limit_sum, limit);
            query3.seek(-1);
            while(query3.next()){
                QString nombre = query3.value(0).toString();
                cantidad += query3.value(1).toDouble();
                total += query3.value(2).toDouble();

                QFont font;
                font.setFamily("MS Shell Dlg 2");
                font.setPointSize(6);
                font.setUnderline(false);
                font.setBold(true);
                painter.setFont(font);

                painter.drawRect(QRectF(posX, posY, sizeDesc, 200.0f));
                if((count%2) == 1)painter.fillRect(QRectF(posX, posY, sizeDesc, 200.0f), QBrush(Qt::lightGray));
                painter.drawText(QRectF(posX, posY, sizeDesc, 200.0f),
                                             Qt::AlignCenter, nombre);


                font.setFamily("MS Shell Dlg 2");
                font.setPointSize(8);
                font.setUnderline(false);
                font.setBold(true);
                painter.setFont(font);
                painter.drawRect(QRectF(posX + sizeDesc, posY, 500.0f, 200.0f));
                if((count%2) == 1)painter.fillRect(QRectF(posX + sizeDesc, posY, 500.0f, 200.0f), QBrush(Qt::lightGray));
                painter.drawText(QRectF(posX + sizeDesc, posY, 500.0f, 200.0f),
                                             Qt::AlignRight, QString().setNum(query3.value(1).toInt()));

                painter.drawRect(QRectF(posX + sizeDesc + 500.0F, posY, 900.0f, 200.0f));
                if((count%2) == 1)painter.fillRect(QRectF(posX + sizeDesc + 500.0F, posY, 900.0f, 200.0f), QBrush(Qt::lightGray));
                painter.drawText(QRectF(posX + sizeDesc + 500.0F, posY, 900.0f, 200.0f),
                                             Qt::AlignRight | Qt::AlignVCenter, "S/."+QString().setNum(query3.value(2).toDouble(), ' ', 2));

                count++;
                posY += 200.0F;
            }



        }


        font.setFamily("MS Shell Dlg 2");
        font.setPointSize(8);
        font.setUnderline(false);
        font.setBold(true);
        painter.setFont(font);

        painter.drawRect(QRectF(posX, posY, sizeDesc, 200.0f));
        if((count%2) == 1)painter.fillRect(QRectF(posX, posY, sizeDesc, 200.0f), QBrush(Qt::lightGray));
        painter.drawText(QRectF(posX, posY, sizeDesc, 200.0f),
                                     Qt::AlignCenter, "TOTALES");

        painter.drawRect(QRectF(posX + sizeDesc, posY, 500.0f, 200.0f));
        if((count%2) == 1)painter.fillRect(QRectF(posX + sizeDesc, posY, 500.0f, 200.0f), QBrush(Qt::lightGray));
        painter.drawText(QRectF(posX + sizeDesc, posY, 500.0f, 200.0f),
                                     Qt::AlignRight, QString().setNum(cantidad, ' ', 0));

        painter.drawRect(QRectF(posX + sizeDesc + 500.0F, posY, 900.0f, 200.0f));
        if((count%2) == 1)painter.fillRect(QRectF(posX + sizeDesc + 500.0F, posY, 900.0f, 200.0f), QBrush(Qt::lightGray));
        painter.drawText(QRectF(posX + sizeDesc + 500.0F, posY, 900.0f, 200.0f),
                                     Qt::AlignRight | Qt::AlignVCenter, "S/."+QString().setNum(total, ' ', 2));

        count++;
        //posY += 200.0F;

        painter.end();

        // ////////////////////////////////////////////////////////////////////////////////////////
        QString app_dir = QCoreApplication::applicationDirPath();

        QString cmp_release = app_dir.mid(app_dir.length()-8, 9);
        QString str_rel = "";
        //qDebug() << cmp_release << endl;
        if(cmp_release.compare("/release") == 0){
            str_rel = "/release";
            //qDebug() << str_rel << endl;
        }

        app_dir = app_dir.mid(0, app_dir.length() - str_rel.length());
        app_dir.replace("/","\\");
        app_dir = "\"" + app_dir + "\\" + fileName + "\"";
        QString command;

        if(SYSTEM->sistema == SYSTEM->BENITA_CAYMA){
            // BENITA CAYMA
            command = "\"C:\\Program Files\\SumatraPDF\\SumatraPDF.exe\" -print-to \"EPSON TM-T88V Receipt5\" -print-settings \"noscale\" -silent " + app_dir;
        }else{
            // AGUSTINA MIRAFLORES
            if(SYSTEM->sistema == SYSTEM->AGUSTINA_MIRAFLORES){
                // AGUSTINA MIRAFLORES
                command = "\"C:\\Program Files\\SumatraPDF\\SumatraPDF.exe\" -print-to \"EPSON TM-T88V Receipt\" -print-settings \"noscale\" -silent " + app_dir;
            }else{
                if(SYSTEM->sistema == SYSTEM->MORENA_CAYMA){
                    // MORENA CAYMA
                    command = "\"C:\\Program Files\\SumatraPDF\\SumatraPDF.exe\" -print-to \"EPSON TM-T20II Receipt5\" -print-settings \"noscale\" -silent " + app_dir;
                }else{
                    if(SYSTEM->sistema == SYSTEM->MORENA_MIRAFLORES){
                        // MORENA MIRAFLORES
                        command = "\"C:\\Program Files\\SumatraPDF\\SumatraPDF.exe\" -print-to \"EPSON TM-T88V Receipt\" -print-settings \"noscale\" -silent " + app_dir;
                    }else{
                        if(SYSTEM->sistema == SYSTEM->BENITA_CAYMA_SEGUNDO_PISO){
                            // MORENA MIRAFLORES
                            command = "\"C:\\Program Files\\SumatraPDF\\SumatraPDF.exe\" -print-to \"EPSON TM-T88V Receipt\" -print-settings \"noscale\" -silent " + app_dir;
                        }else{
                            if(SYSTEM->sistema == SYSTEM->NEGRITA_LAMBRAMANI){
                                // NEGRITA LAMBRAMANI
                                command = "\"C:\\Program Files\\SumatraPDF\\SumatraPDF.exe\" -print-to \"EPSON TM-T20II Receipt5\" -print-settings \"noscale\" -silent " + app_dir;
                            }else{
                                // MORENITA LAMBRAMANI
                                command = "\"C:\\Program Files\\SumatraPDF\\SumatraPDF.exe\" -print-to \"EPSON TM-T20II Receipt5 (1)\" -print-settings \"noscale\" -silent " + app_dir;
                            }
                        }
                    }
                }
            }
        }

        qDebug()<<command<<endl;
        //QString command = "\"C:\\Program Files (x86)\\Adobe\\Acrobat Reader DC\\Reader\\AcroRd32.exe\""+ QString(" ") + app_dir+"";
        QProcess* p = new QProcess(parent);
        p->start(command);
    }
    {
        SYSTEM->epson_directCut();


        //int temp_limit_sum = limit_sum = limit;
        limit_sum = limit;
        limit += 50;
        SYSTEM->generatePDF_epsonHelper_det(parent, fecha_inicio, fecha_fin, cajero
                                        , query3, posYFinal, limit_sum, limit);

        query3.seek(-1);
        while(query3.next()){
            query3.previous();
            QString fileName = QString("REPORTE_"+QString().setNum(limit_sum)+"_"+QString().setNum(limit)+".PDF");

            QFile file(fileName);
            file.remove();

            QPrinter* printer = new QPrinter(QPrinter::HighResolution);

            //printer->setPageOrientation(QPageLayout::Landscape);
            printer->setOutputFormat(QPrinter::PdfFormat);
            printer->setOutputFileName(fileName);

            //posYFinal = 5400.0F*2.5+400.F;

            posYFinal = query3.size()/3600.0F*200.F*80.F+25.F;

            if(posYFinal > 80.0F){
                QPageSize pageSize;
                printer->setPageSize(QPageSize(QSizeF(80.0F, posYFinal)
                                               , QPageSize::Millimeter));
            }else{
                printer->setPageSize(QPageSize(QSizeF(80.0F, 80.81F)
                                               , QPageSize::Millimeter));
            }
            printer->setFullPage(true);
            printer->setPageMargins(QMarginsF(0, 0, 0, 0));

            QPainter painter;
            painter.begin(printer);


            QPen myPen(Qt::black, 2, Qt::SolidLine);
            painter.setPen(myPen);

            float width = 3800.0F;

            float posX = 300.0F;
            float posY = 50.0F;

            float sizePart = 1500.0F;
            float sizeDesc = 1700.0F;

            QFont font;
            font.setFamily("MS Shell Dlg 2");
            font.setPointSize(8);
            font.setUnderline(false);
            font.setBold(true);
            painter.setFont(font);


            painter.drawRect(QRectF(posX, posY, sizeDesc, 200.0f));
            painter.drawText(QRectF(posX, posY, sizeDesc, 200.0f),
                                         Qt::AlignCenter, "DESCRIPCIÓN");

            painter.drawRect(QRectF(posX + sizeDesc, posY, 500.0f, 200.0f));

            painter.drawText(QRectF(posX + sizeDesc, posY, 500.0f, 200.0f),
                                         Qt::AlignCenter, "CANT.");

            painter.drawRect(QRectF(posX + sizeDesc + 500.0F, posY, 900.0f, 200.0f));

            painter.drawText(QRectF(posX + sizeDesc + 500.0F, posY, 900.0f, 200.0f),
                                         Qt::AlignCenter, "IMPORTE S/.");
            posY += 200.0F;
            int count = 0;
            query3.seek(-1);
            while(query3.next()){
                QString nombre = query3.value(0).toString();
                cantidad += query3.value(1).toDouble();
                total += query3.value(2).toDouble();

                font.setFamily("MS Shell Dlg 2");
                font.setPointSize(6);
                font.setUnderline(false);
                font.setBold(true);
                painter.setFont(font);

                painter.drawRect(QRectF(posX, posY, sizeDesc, 200.0f));
                if((count%2) == 1)painter.fillRect(QRectF(posX, posY, sizeDesc, 200.0f), QBrush(Qt::lightGray));
                painter.drawText(QRectF(posX, posY, sizeDesc, 200.0f),
                                             Qt::AlignCenter, nombre);

                font.setFamily("MS Shell Dlg 2");
                font.setPointSize(8);
                font.setUnderline(false);
                font.setBold(true);
                painter.setFont(font);

                painter.drawRect(QRectF(posX + sizeDesc, posY, 500.0f, 200.0f));
                if((count%2) == 1)painter.fillRect(QRectF(posX + sizeDesc, posY, 500.0f, 200.0f), QBrush(Qt::lightGray));
                painter.drawText(QRectF(posX + sizeDesc, posY, 500.0f, 200.0f),
                                             Qt::AlignRight, QString().setNum(query3.value(1).toInt()));

                painter.drawRect(QRectF(posX + sizeDesc + 500.0F, posY, 900.0f, 200.0f));
                if((count%2) == 1)painter.fillRect(QRectF(posX + sizeDesc + 500.0F, posY, 900.0f, 200.0f), QBrush(Qt::lightGray));
                painter.drawText(QRectF(posX + sizeDesc + 500.0F, posY, 900.0f, 200.0f),
                                             Qt::AlignRight | Qt::AlignVCenter, "S/."+QString().setNum(query3.value(2).toDouble(), ' ', 2));

                count++;
                posY += 200.0F;
            }


            font.setFamily("MS Shell Dlg 2");
            font.setPointSize(8);
            font.setUnderline(false);
            font.setBold(true);
            painter.setFont(font);

            painter.drawRect(QRectF(posX, posY, sizeDesc, 200.0f));
            if((count%2) == 1)painter.fillRect(QRectF(posX, posY, sizeDesc, 200.0f), QBrush(Qt::lightGray));
            painter.drawText(QRectF(posX, posY, sizeDesc, 200.0f),
                                         Qt::AlignCenter, "TOTALES");

            painter.drawRect(QRectF(posX + sizeDesc, posY, 500.0f, 200.0f));
            if((count%2) == 1)painter.fillRect(QRectF(posX + sizeDesc, posY, 500.0f, 200.0f), QBrush(Qt::lightGray));
            painter.drawText(QRectF(posX + sizeDesc, posY, 500.0f, 200.0f),
                                         Qt::AlignRight, QString().setNum(cantidad, ' ', 0));

            painter.drawRect(QRectF(posX + sizeDesc + 500.0F, posY, 900.0f, 200.0f));
            if((count%2) == 1)painter.fillRect(QRectF(posX + sizeDesc + 500.0F, posY, 900.0f, 200.0f), QBrush(Qt::lightGray));
            painter.drawText(QRectF(posX + sizeDesc + 500.0F, posY, 900.0f, 200.0f),
                                         Qt::AlignRight | Qt::AlignVCenter, "S/."+QString().setNum(total, ' ', 2));

            count++;

            painter.end();
            // ////////////////////////////////////////////////////////////////////////////////////////
            QString app_dir = QCoreApplication::applicationDirPath();

            QString cmp_release = app_dir.mid(app_dir.length()-8, 9);
            QString str_rel = "";
            //qDebug() << cmp_release << endl;
            if(cmp_release.compare("/release") == 0){
                str_rel = "/release";
                //qDebug() << str_rel << endl;
            }

            app_dir = app_dir.mid(0, app_dir.length() - str_rel.length());
            app_dir.replace("/","\\");
            app_dir = "\"" + app_dir + "\\" + fileName + "\"";
            QString command;

            if(SYSTEM->sistema == SYSTEM->BENITA_CAYMA){
                // BENITA CAYMA
                command = "\"C:\\Program Files\\SumatraPDF\\SumatraPDF.exe\" -print-to \"EPSON TM-T88V Receipt5\" -print-settings \"noscale\" -silent " + app_dir;
            }else{
                // AGUSTINA MIRAFLORES
                if(SYSTEM->sistema == SYSTEM->AGUSTINA_MIRAFLORES){
                    // AGUSTINA MIRAFLORES
                    command = "\"C:\\Program Files\\SumatraPDF\\SumatraPDF.exe\" -print-to \"EPSON TM-T88V Receipt\" -print-settings \"noscale\" -silent " + app_dir;
                }else{
                    if(SYSTEM->sistema == SYSTEM->MORENA_CAYMA){
                        // MORENA CAYMA
                        command = "\"C:\\Program Files\\SumatraPDF\\SumatraPDF.exe\" -print-to \"EPSON TM-T20II Receipt5\" -print-settings \"noscale\" -silent " + app_dir;
                    }else{
                        if(SYSTEM->sistema == SYSTEM->MORENA_MIRAFLORES){
                            // MORENA MIRAFLORES
                            command = "\"C:\\Program Files\\SumatraPDF\\SumatraPDF.exe\" -print-to \"EPSON TM-T88V Receipt\" -print-settings \"noscale\" -silent " + app_dir;
                        }else{
                            if(SYSTEM->sistema == SYSTEM->BENITA_CAYMA_SEGUNDO_PISO){
                                // MORENA MIRAFLORES
                                command = "\"C:\\Program Files\\SumatraPDF\\SumatraPDF.exe\" -print-to \"EPSON TM-T88V Receipt\" -print-settings \"noscale\" -silent " + app_dir;
                            }else{
                                if(SYSTEM->sistema == SYSTEM->NEGRITA_LAMBRAMANI){
                                    // NEGRITA LAMBRAMANI
                                    command = "\"C:\\Program Files\\SumatraPDF\\SumatraPDF.exe\" -print-to \"EPSON TM-T20II Receipt5\" -print-settings \"noscale\" -silent " + app_dir;
                                }else{
                                    // MORENITA LAMBRAMANI
                                    command = "\"C:\\Program Files\\SumatraPDF\\SumatraPDF.exe\" -print-to \"EPSON TM-T20II Receipt5 (1)\" -print-settings \"noscale\" -silent " + app_dir;
                                }
                            }
                        }
                    }
                }
            }

            qDebug()<<command<<endl;
            //QString command = "\"C:\\Program Files (x86)\\Adobe\\Acrobat Reader DC\\Reader\\AcroRd32.exe\""+ QString(" ") + app_dir+"";
            QProcess* p = new QProcess(parent);
            p->start(command);

            SYSTEM->epson_directCut();

            limit_sum += limit;
            SYSTEM->generatePDF_epsonHelper_det(parent, fecha_inicio, fecha_fin, cajero
                                            , query3, posYFinal, limit_sum, limit);
            query3.seek(-1);

        }
    }
}
void Sistema::generatePDF_epsonHelper_cab(QWidget* parent, QDateTime fecha_inicio, QDateTime fecha_fin, QString cajero
                                      , QSqlQuery& query1
                                      , float& posY, int limit_sum, int limit)
{
    QString str_query;
    str_query = "SELECT c.serie, MIN(c.numero), MAX(c.numero), c.tipo_item_nombre FROM comprobante c";
    str_query += " WHERE c.fecha_emision BETWEEN '"+fecha_inicio.toString("yyyy-MM-dd hh:mm:ss")+"'";
    str_query += " AND '"+fecha_fin.toString("yyyy-MM-dd hh:mm:ss")+"'";
    str_query += " AND c.operacion_item_nombre = '"+QString(VENTA)+"'";
    str_query += " AND c.cajero_usuario_id = '"+SYSTEM->id_usuario+"'";
    str_query += " GROUP BY c.tipo_item_nombre, c.serie";
    //str_query += " LIMIT "+QString().setNum(limit_sum)+", "+QString().setNum(limit);
    //str_query += " AND c.cajero = '"+cajero+"'";

    qDebug()<<str_query<<endl;
    if(query1.exec(str_query)){
        query1.next();


    }
}
void Sistema::generatePDF_epsonHelper_tot(QWidget* parent, QDateTime fecha_inicio, QDateTime fecha_fin, QString cajero
                                      , QSqlQuery& query2
                                      , float& posY, int limit_sum, int limit)
{
    QString str_query;
    str_query = "SELECT SUM(IF(c.tipo_item_nombre = 'NCredito', ch.precio*-1, ch.precio)) FROM comprobante c";
    str_query += " JOIN comprobante_has_producto ch ON ch.comprobante_id = c.id";
    str_query += " WHERE c.fecha_emision BETWEEN '"+fecha_inicio.toString("yyyy-MM-dd hh:mm:ss")+"'";
    str_query += " AND '"+fecha_fin.toString("yyyy-MM-dd hh:mm:ss")+"'";
    str_query += " AND c.operacion_item_nombre = '"+QString(VENTA)+"'";
    str_query += " AND c.estado_item_nombre = '"+QString(ACTIVO)+"'";
    str_query += " AND c.cajero_usuario_id = '"+SYSTEM->id_usuario+"'";

    if(query2.exec(str_query)){
        query2.next();

    }

}
void Sistema::generatePDF_epsonHelper_det(QWidget* parent, QDateTime fecha_inicio, QDateTime fecha_fin, QString cajero
                                      , QSqlQuery& query3
                                      , float& posY, int limit_sum, int limit)
{
    QString str_query;
    str_query = "SELECT ch.nombre, SUM(IF(c.tipo_item_nombre = 'NCredito', ch.cantidad*-1, ch.cantidad)), SUM(IF(c.tipo_item_nombre = 'NCredito', ch.precio*-1, ch.precio)) FROM comprobante c";
    str_query += " JOIN comprobante_has_producto ch ON ch.comprobante_id = c.id";
    str_query += " WHERE c.fecha_emision BETWEEN '"+fecha_inicio.toString("yyyy-MM-dd hh:mm:ss")+"'";
    str_query += " AND '"+fecha_fin.toString("yyyy-MM-dd hh:mm:ss")+"'";
    str_query += " AND c.operacion_item_nombre = '"+QString(VENTA)+"'";
    str_query += " AND c.estado_item_nombre = '"+QString(ACTIVO)+"'";
    str_query += " AND c.cajero_usuario_id = '"+SYSTEM->id_usuario+"'";
    str_query += " GROUP BY ch.nombre";
    str_query += " LIMIT "+QString().setNum(limit_sum)+", "+QString().setNum(limit);

    qDebug()<<str_query<<endl;
    if(query3.exec(str_query)){
        query3.next();
    }

}
void Sistema::epson_directCut()
{
    QFile file("print_cut.dat");
    if (!file.open(QFile::WriteOnly)) {

        return;
    }
    QDataStream out(&file);
    out.setVersion(QDataStream::Qt_4_8);

    SYSTEM->epson_paperCut(out);

    file.close();

    QString app_dir = QCoreApplication::applicationDirPath();

    QString cmp_release = app_dir.mid(app_dir.length()-8, 9);
    QString str_rel = "";

    if(cmp_release.compare("/release") == 0){
        str_rel = "/release";
    }

    app_dir = app_dir.mid(0, app_dir.length() - str_rel.length());
    app_dir.replace("/","\\");
    app_dir = "\"" + app_dir + "\\" + file.fileName() + "\"";

    // AGUSTINA MIRAFLORES
    // QString lpt_print = "\"\\\\localhost\\EPSON TM-T88V Receipt\"";
    // BENITA CAYMA
    QString lpt_print = "\"\\\\localhost\\EPSON TM-T88V Receipt5\"";

    QString command = "copy /b " + app_dir
                        + " " + lpt_print + " < nul";

    {
        QString app_dir = QCoreApplication::applicationDirPath();

        QString cmp_release = app_dir.mid(app_dir.length()-8, 9);
        QString str_rel = "";
        if(cmp_release.compare("/release") == 0){
            str_rel = "/release";
        }

        app_dir = app_dir.mid(0, app_dir.length() - str_rel.length());
        app_dir = "\""+ app_dir + "\"/chp.exe cmd /c ";
        command = app_dir + command;
    }

    QProcess::execute(command);
}
QImage& Sistema::print_qrcode(const QString& text, const QString& format)
{           // User-supplied text
    const QrCode::Ecc errCorLvl = QrCode::Ecc::LOW;  // Error correction level

    // Make and print the QR Code symbol
    const QrCode qr = QrCode::encodeText(text.toStdString().c_str(), errCorLvl);
    QFile file;
    file.setFileName("qrcode"+format);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text))
        return *new QImage();
    file.flush();
    QTextStream out(&file);
    out << QString(qr.toSvgString(4).c_str());
    file.close();

    QImage* result = new QImage("qrcode"+format);

    return *result;
}
