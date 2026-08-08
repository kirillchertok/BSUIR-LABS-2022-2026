#include "dialogbill.h"
#include "ui_dialogbill.h"

Dialogbill::Dialogbill(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::Dialogbill)
{
    ui->setupUi(this);
}

Dialogbill::~Dialogbill()
{
    delete ui;
}

/*void Dialogbill::on_pushButton_bills_clicked()
{

}*/

