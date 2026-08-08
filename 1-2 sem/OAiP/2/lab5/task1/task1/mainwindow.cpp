#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include "taskqueue.cpp"
#include <iostream>
#include <stdlib.h>
#include <time.h>
//#include <memory>
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
}

taskqueue<int> queuq;
MainWindow::~MainWindow()
{
    delete ui;
}

QString tostring(taskqueue<int> other)
{
    QString res;
    for(size_t i = 0 ; i < 10; i++)
    {
        res += QString::number(other.getend());
        res += " ";
        other.pop();
    }
    //std::reverse(res.begin(),res.end());
    return res;
}
void MainWindow::on_pushButton_clicked()
{
    taskqueue<int> tosee;
    int num;
    srand(time(NULL));
    for(size_t i = 0 ; i < 10 ; i++)
    {
        num = rand() % 100 + 1;
        queuq.push_back(num);
        tosee.push_back(num);
    }
    ui->textBrowser->append(tostring(tosee));
}

void MainWindow::on_pushButton_2_clicked()
{
    int index = ui->lineEdit->text().toInt();
    ui->lineEdit->clear();
    std::pair elem = queuq.moveforward(index);
    ui->textBrowser->append("Вы сдинулись вперед на " + QString::number(index));
    ui->textBrowser->append("Текущий элемент находится на позиции " + QString::number(elem.second + 1) + " Элемент имеет значение = " + QString::number(elem.first));
}


void MainWindow::on_pushButton_3_clicked()
{
    int index = ui->lineEdit_2->text().toInt();
    ui->lineEdit_2->clear();
    std::pair elem = queuq.moveback(index);
    ui->textBrowser->append("Вы сдинулись вперед на " + QString::number(index));
    ui->textBrowser->append("Текущий элемент находится на позиции " + QString::number(elem.second + 1) + " Элемент имеет значение = " + QString::number(elem.first));
}

