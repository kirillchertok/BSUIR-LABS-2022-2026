#include "dialogsearch.h"
#include "ui_dialogsearch.h"

Dialogsearch::Dialogsearch(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::Dialogsearch)
{
    ui->setupUi(this);
}

Dialogsearch::~Dialogsearch()
{
    delete ui;
}

/*void Dialogsearch::on_pushButton_clicked()
{

}*/

