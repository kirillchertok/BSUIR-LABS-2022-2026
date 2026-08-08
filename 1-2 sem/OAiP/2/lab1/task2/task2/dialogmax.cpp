#include "dialogmax.h"
#include "ui_dialogmax.h"
#include <QTableWidgetItem>
//#include "menu.h"
//#include "mainwindow.cpp"
Dialogmax::Dialogmax(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::Dialogmax)
{
    ui->setupUi(this);
}

Dialogmax::~Dialogmax()
{
    delete ui;
}

/*void Dialogmax::on_pushButton_clicked()
{

}*/

