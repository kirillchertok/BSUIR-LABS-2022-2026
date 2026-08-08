#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include "add_change.h"
#include "./ui_add_change.h"
#include "expression.h"
#include <fstream>
#include <QMessageBox>
#include <QTableWidgetItem>
int n = 1;
expression* expressions = new expression[n];
template <typename T>
void my_realloc(T *&arr, size_t size, size_t new_size)
{
    T *new_arr = new T [new_size];
    size = size < new_size ? size : new_size;
    for (size_t i = 0; i < size; ++i)
    {
        new_arr[i] = arr[i];
    }
    delete [] arr;
    arr = new_arr;
}
void checkexperssion(std::string s)
{
    int count = 0;
    for(int i = 0 ; i < s.length() ; i++)
    {
        if(s[i] != 'a' && s[i] != 'b' && s[i] != 'c' && s[i] != 'd' && s[i] != 'e' && s[i] != '+' && s[i] != '-' && s[i] != '*' && s[i] != '/' && s[i] != '(' && s[i] != ')')
        {
            count++;
        }
    }
    if(count != 0)
    {
        throw "Invalid information";
    }
}
void checkdouble(std::string str )
{
    try {
        double a = stod(str);
    } catch (...) {
        throw "Invalid information";
    }
}
std::string filename;
void MainWindow::gettests()
{
    std::fstream file;
    filename = "C:\\253506\\OAiP\\2\\lab2\\task3\\expressions.txt";
    file.open("C:\\253506\\OAiP\\2\\lab2\\task3\\expressions.txt",std::ios::in);
    int newsize;
    std::string expr;
    std::string a;
    std::string b;
    std::string c;
    std::string d;
    std::string e;
    try {
        while(!file.eof())
        {
            file >> expr;
            checkexperssion(expr);
            file >> a;
            checkdouble(a);
            file >> b;
            checkdouble(b);
            file >> c;
            checkdouble(c);
            file >> d;
            checkdouble(d);
            file >> e;
            checkdouble(e);
            expressions[n - 1].setnormal(QString::fromStdString(expr));
            expressions[n - 1].seta(stod(a));
            expressions[n - 1].setb(stod(b));
            expressions[n - 1].setc(stod(c));
            expressions[n - 1].setd(stod(d));
            expressions[n - 1].sete(stod(e));
            newsize = n + 1;
            my_realloc(expressions,n,newsize);
            n++;
        }
        file.close();
        ui->tableWidget->setColumnCount(8);
        ui->tableWidget->setRowCount(n - 1);
        QStringList headres;
        headres.append("Инфиксная форма");
        headres.append("Постфикская форма");
        headres.append("a");
        headres.append("b");
        headres.append("c");
        headres.append("d");
        headres.append("e");
        headres.append("Результат");
        ui->tableWidget->setHorizontalHeaderLabels(headres);
        for(int i = 0 ; i < n - 1 ; i++)
        {
            ui->tableWidget->setItem(i,0,new QTableWidgetItem(expressions[i].getnormal()));
            ui->tableWidget->setItem(i,1,new QTableWidgetItem(expressions[i].getpostfix()));
            ui->tableWidget->setItem(i,2,new QTableWidgetItem(QString::number(expressions[i].geta(),'g',3)));
            ui->tableWidget->setItem(i,3,new QTableWidgetItem(QString::number(expressions[i].getb(),'g',3)));
            ui->tableWidget->setItem(i,4,new QTableWidgetItem(QString::number(expressions[i].getc(),'g',3)));
            ui->tableWidget->setItem(i,5,new QTableWidgetItem(QString::number(expressions[i].getd(),'g',3)));
            ui->tableWidget->setItem(i,6,new QTableWidgetItem(QString::number(expressions[i].gete(),'g',3)));
            ui->tableWidget->setItem(i,7,new QTableWidgetItem(QString::number(expressions[i].calculate(),'g',4)));
        }
        ui->tableWidget->resizeColumnsToContents();
    } catch (...) {
        QMessageBox::critical(this,"Ошибка","Ошибка чтения файла");
    }
}
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    gettests();
}

MainWindow::~MainWindow()
{
    delete ui;
}
std::string inputexpr;
double inputa;
double inputb;
double inputc;
double inputd;
double inpute;
void add_change::on_pushButton_clicked()
{
    try {
        checkexperssion(ui->lineEdit->text().toStdString());
        inputexpr = ui->lineEdit->text().toStdString();
        checkdouble(ui->lineEdit_2->text().toStdString());
        inputa = ui->lineEdit_2->text().toDouble();
        checkdouble(ui->lineEdit_3->text().toStdString());
        inputb = ui->lineEdit_3->text().toDouble();
        checkdouble(ui->lineEdit_4->text().toStdString());
        inputc = ui->lineEdit_4->text().toDouble();
        checkdouble(ui->lineEdit_5->text().toStdString());
        inputd = ui->lineEdit_5->text().toDouble();
        checkdouble(ui->lineEdit_6->text().toStdString());
        inpute = ui->lineEdit_6->text().toDouble();
        window()->close();
    } catch (...) {
        QMessageBox::critical(this,"","Ошибка ввода");
    }
}
void MainWindow::on_pushButton_clicked()
{
    add_change a;
    a.setModal(true);
    a.exec();
    expressions[n - 1].setnormal(QString::fromStdString(inputexpr));
    expressions[n - 1].seta(inputa);
    expressions[n - 1].setb(inputb);
    expressions[n - 1].setc(inputc);
    expressions[n - 1].setd(inputd);
    expressions[n - 1].sete(inpute);
    int newsize = n + 1;
    my_realloc(expressions,n,newsize);
    n++;
    ui->tableWidget->setRowCount(n - 1);
    ui->tableWidget->setItem(n - 2,0,new QTableWidgetItem(expressions[n - 2].getnormal()));
    ui->tableWidget->setItem(n - 2,1,new QTableWidgetItem(expressions[n - 2].getpostfix()));
    ui->tableWidget->setItem(n - 2,2,new QTableWidgetItem(QString::number(expressions[n - 2].geta(),'g',3)));
    ui->tableWidget->setItem(n - 2,3,new QTableWidgetItem(QString::number(expressions[n - 2].getb(),'g',3)));
    ui->tableWidget->setItem(n - 2,4,new QTableWidgetItem(QString::number(expressions[n - 2].getc(),'g',3)));
    ui->tableWidget->setItem(n - 2,5,new QTableWidgetItem(QString::number(expressions[n - 2].getd(),'g',3)));
    ui->tableWidget->setItem(n - 2,6,new QTableWidgetItem(QString::number(expressions[n - 2].gete(),'g',3)));
    ui->tableWidget->setItem(n - 2,7,new QTableWidgetItem(QString::number(expressions[n - 2].calculate(),'g',4)));
}


void MainWindow::on_pushButton_3_clicked()
{
    int row = ui->tableWidget->currentRow();
    add_change a;
    a.setModal(true);
    a.exec();
    expressions[row].setnormal(QString::fromStdString(inputexpr));
    expressions[row].seta(inputa);
    expressions[row].setb(inputb);
    expressions[row].setc(inputc);
    expressions[row].setd(inputd);
    expressions[row].sete(inpute);
    ui->tableWidget->clear();
    ui->tableWidget->setColumnCount(8);
    ui->tableWidget->setRowCount(n - 1);
    QStringList headres;
    headres.append("Инфиксная форма");
    headres.append("Постфикская форма");
    headres.append("a");
    headres.append("b");
    headres.append("c");
    headres.append("d");
    headres.append("e");
    headres.append("Результат");
    ui->tableWidget->setHorizontalHeaderLabels(headres);
    for(int i = 0 ; i < n - 1 ; i++)
    {
        ui->tableWidget->setItem(i,0,new QTableWidgetItem(expressions[i].getnormal()));
        ui->tableWidget->setItem(i,1,new QTableWidgetItem(expressions[i].getpostfix()));
        ui->tableWidget->setItem(i,2,new QTableWidgetItem(QString::number(expressions[i].geta(),'g',3)));
        ui->tableWidget->setItem(i,3,new QTableWidgetItem(QString::number(expressions[i].getb(),'g',3)));
        ui->tableWidget->setItem(i,4,new QTableWidgetItem(QString::number(expressions[i].getc(),'g',3)));
        ui->tableWidget->setItem(i,5,new QTableWidgetItem(QString::number(expressions[i].getd(),'g',3)));
        ui->tableWidget->setItem(i,6,new QTableWidgetItem(QString::number(expressions[i].gete(),'g',3)));
        ui->tableWidget->setItem(i,7,new QTableWidgetItem(QString::number(expressions[i].calculate(),'g',4)));
    }
    ui->tableWidget->resizeColumnsToContents();
}

