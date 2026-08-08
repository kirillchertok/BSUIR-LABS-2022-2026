#include "dialogcost.h"
#include "ui_dialogcost.h"

Dialogcost::Dialogcost(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::Dialogcost)
{
    ui->setupUi(this);
}

Dialogcost::~Dialogcost()
{
    delete ui;
}

/*void Dialogcost::on_pushButton_clicked()
{

}*/

