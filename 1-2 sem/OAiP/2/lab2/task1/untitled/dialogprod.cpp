#include "dialogprod.h"
#include "ui_dialogprod.h"

Dialogprod::Dialogprod(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::Dialogprod)
{
    ui->setupUi(this);
}

Dialogprod::~Dialogprod()
{
    delete ui;
}

/*void Dialogprod::on_pushButton_clicked()
{

}*/

