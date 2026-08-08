#include "newdialog.h"
#include "ui_newdialog.h"

newdialog::newdialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::newdialog)
{
    ui->setupUi(this);
}

newdialog::~newdialog()
{
    delete ui;
}

/*void newdialog::on_pushButton_clicked()
{

}*/

