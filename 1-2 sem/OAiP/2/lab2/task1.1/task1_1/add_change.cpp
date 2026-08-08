#include "add_change.h"
#include "ui_add_change.h"

add_change::add_change(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::add_change)
{
    ui->setupUi(this);
}

add_change::~add_change()
{
    delete ui;
}

/*void add_change::on_pushButton_clicked()
{

}*/

