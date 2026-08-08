#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include "deque.cpp"
#include <stdlib.h>
#include <time.h>
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
}

MainWindow::~MainWindow()
{
    delete ui;
}

Deque<int> deque;

QString toline()
{
    QString res;
    for (const auto& el : deque)
    {
        res += QString::number(el) + " ";
    }
    return res;
}

void MainWindow::on_pushButton_clicked()
{
    int add = ui->lineEdit->text().toInt();
    deque.push_front(add);
    ui->textBrowser->append(toline());
}

void MainWindow::on_pushButton_2_clicked()
{
    int add = ui->lineEdit_2->text().toInt();
    deque.push_back(add);
    ui->textBrowser->append(toline());
}

void MainWindow::on_pushButton_3_clicked()
{
    deque.pop_back();
    ui->textBrowser->append(toline());
}

void MainWindow::on_pushButton_4_clicked()
{
    deque.pop_front();
    ui->textBrowser->append(toline());
}

void MainWindow::on_pushButton_5_clicked()
{
    ui->textBrowser->append(QString::number(deque.getsize()));
}


void MainWindow::on_pushButton_6_clicked()
{
    if(deque.empty() == true)
    {
        ui->textBrowser->append("Очередь пустая");
    }
    else
    {
        ui->textBrowser->append("Очередь не пустая");
    }
}


void MainWindow::on_pushButton_7_clicked()
{
    Deque<int> a;
    a.push_back(1);
    a.push_back(2);
    a.pop_front();
    for (int i = 0; i < 100; ++i) {
        a.push_back(i);
        a.pop_front();
        //std::cout << a.getcapacity();
    }
    //std::cout << a.getsize();
    ui->textBrowser->append(QString::number(a.getsize()));
}

