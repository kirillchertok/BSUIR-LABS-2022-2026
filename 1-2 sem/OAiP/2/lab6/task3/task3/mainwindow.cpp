#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include "stacktable.cpp"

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
stacktable<int,int,16> sttable;
Solve solve;

void MainWindow::Show()
{
    ui->listWidget->clear();
    auto stacks = sttable.getinf();
    for (const auto &var : stacks)
    {
        if (var.size())
        {
            ui->listWidget->addItem(var);
        }
        else
        {
            ui->listWidget->addItem("null");
        }
     }
}
void MainWindow::ShowSolve()
{
    ui->listWidget->clear();
    auto stacks = solve.getinfsolve();
    for (const auto &var : stacks)
    {
        if (var.size())
        {
            ui->listWidget->addItem(var);
        }
        else
        {
            ui->listWidget->addItem("Нет элементов");
        }
     }
}
void MainWindow::on_pushButton_clicked()
{
    int value = ui->lineEdit_3->text().toInt();
    int key = ui->lineEdit->text().toInt();
    sttable.insert(value,key);
    Show();
}

void MainWindow::on_pushButton_3_clicked()
{
    int key = ui->lineEdit_4->text().toInt();
    if(sttable.getsize() > 0)
    {
        sttable.erase(key);
        Show();
    }
    else
    {
        ui->listWidget->clear();
        ui->listWidget->addItem("В таблице нет элементов");
    }
}

void MainWindow::on_pushButton_2_clicked()
{
    int key = ui->lineEdit_2->text().toInt();
    ui->listWidget->clear();
    ui->listWidget->addItem(QString::number(sttable.find(key)));
}


void MainWindow::on_pushButton_4_clicked()
{
    ui->listWidget->clear();
    solve.createrandom();
    ShowSolve();
    ui->listWidget->addItem("Значение минального ключа = "  + QString::number(solve.getminkey()));

}

