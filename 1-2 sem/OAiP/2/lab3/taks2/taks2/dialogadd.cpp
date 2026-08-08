#include "dialogadd.h"
#include "ui_dialogadd.h"

Dialogadd::Dialogadd(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::Dialogadd)
{
    ui->setupUi(this);
}

Dialogadd::~Dialogadd()
{
    delete ui;
}

/*void Dialogadd::on_pushButton_clicked()
{

}*/

