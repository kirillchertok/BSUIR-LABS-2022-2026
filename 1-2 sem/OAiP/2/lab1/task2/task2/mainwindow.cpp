#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include "menu.h"
#include "orders.h"
#include "dialog.h"
#include "ui_dialog.h"
#include "dialogmax.h"
#include "dialogbill.h"
#include "ui_dialogbill.h"
#include <fstream>
#include <QTableWidgetItem>
#include <QFileDialog>
#include <QMessageBox>
QTableWidget* tablewidget_1;
QString filename;
Menu * menu = new Menu[4];
int n = 1;
Orders * orders = new Orders[n];
void MainWindow::scanmenu()
{
    try {
        std::fstream file;
        file.open("C:\\253506\\OAiP\\2\\lab1\\task2\\menu.txt",std::ios::in);
        int i = 0;
        Menu m;
        std::string name;
        std::string description;
        std::string bred;
        int cost;
        while(!(file.eof()))
        {
            file >> name;
            m.setname(name);
            file >> description;
            m.setdescription(description);
            file >> cost;
            m.setcost(cost);
            file >> bred;
            menu[i] = m;
            i++;
        }
        file.close();
    } catch (...) {
        QMessageBox::critical(this,"Ошибка","Ошибка чтения файла(меню)");
        delete[] menu;
        menu = new Menu[4];
    }
}
void MainWindow::showmenu()
{
    delete tablewidget_1;
    tablewidget_1 = new QTableWidget(this);
    tablewidget_1->move(QPoint(20, 90));
    tablewidget_1->resize(191, 165);
    tablewidget_1->show();
    tablewidget_1->setColumnCount(3);
    tablewidget_1->setRowCount(4);
    QStringList headers;
            headers.append("Название");
            headers.append("Описание");
            headers.append("Цена");
    tablewidget_1->setHorizontalHeaderLabels(headers);
    tablewidget_1->setShowGrid(true);
    for(int i = 0 ; i < 4 ; i++)
    {
        tablewidget_1->setItem(i,0,new QTableWidgetItem(QString::fromStdString(menu[i].getname())));
        tablewidget_1->setItem(i,1,new QTableWidgetItem(QString::fromStdString(menu[i].getdescription())));
        tablewidget_1->setItem(i,2,new QTableWidgetItem(QString::number(menu[i].getcost())));
    }
    tablewidget_1->resizeColumnsToContents();
}
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    ui->pushButton->setEnabled(true);
    ui->pushButton_2->setEnabled(false);
    ui->pushButton_3->setEnabled(false);
    ui->pushButton_4->setEnabled(false);
    ui->pushButton_5->setEnabled(false);
    ui->pushButton_6->setEnabled(false);
    ui->pushButton_7->setEnabled(true);
    scanmenu();
    showmenu();
}

MainWindow::~MainWindow()
{
    delete ui;
}

template< typename T >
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

void quicksort(int left , int right)
{
    int i = left;
    int j = right;
    int mid = menu[(left + right) / 2].getcost();
    do
    {
        while(menu[i].getcost() < mid)
        {
            i++;
        }
        while(menu[j].getcost() > mid)
        {
            j--;
        }
        if(i <= j)
        {
            std::swap(menu[i],menu[j]);
            i++;
            j--;
        }
    }while(i < j);
    if(left < j)
    {
        quicksort(left,j);
    }
    if(i < right)
    {
        quicksort(i,right);
    }
}

void checkint(int n)
{
    char numbers[10] = {'0','1','2','3','4','5','6','7','8','9'};
    QString s = QString::number(n);
    std::string stds = s.toStdString();
    int count;
    for(int i = 0 ; i < stds.size();i++)
    {
        count = 0;
        for(int j = 0 ; j < 10 ; j++)
        {
            if(stds[i] == numbers[j])
            {
                count++;
            }
        }
        if(count != 1)
        {
            throw "Incorrect information";
        }
    }
}
void checkdishname(std::string s)
{
    int count = 0;
    for(int i = 0 ;i < 4 ;i++)
    {
        if(s == menu[i].getname())
        {
            count++;
        }
    }
    if(count != 1)
    {
        throw "Incorrect information";
    }
}
QTableWidget * tablewidget;
void MainWindow::scanorders()
{
    QString fileName = QFileDialog::getOpenFileName(this, tr("Open File"), "/", tr("Text Docs (*.txt)"));
    std::fstream file;
    file.open(fileName.toStdString(),std::ios::in);
    Orders qwe;
    std::string num;
    int number;
    int table;
    std::string name;
    int count;
    try {
        while(!file.eof())
        {
            file >> num;
            if(num[0])
            {
            number = stoi(num);
            checkint(number);
            qwe.setordernum(number);
            file >> table;
            checkint(table);
            qwe.settablenum(table);
            file >> name;
            checkdishname(name);
            qwe.setdishname(name);
            file >> count;
            checkint(count);
            qwe.setamount(count);
            orders[n-1] = qwe;
            my_realloc(orders,n,n+1);
            ++n;
            ui->pushButton->setEnabled(true);
            ui->pushButton_2->setEnabled(true);
            ui->pushButton_3->setEnabled(true);
            ui->pushButton_4->setEnabled(true);
            ui->pushButton_5->setEnabled(true);
            ui->pushButton_6->setEnabled(true);
            ui->pushButton_7->setEnabled(true);
            }
            else if(!num[0])
            {
                ui->pushButton->setEnabled(true);
                ui->pushButton_2->setEnabled(true);
                ui->pushButton_3->setEnabled(true);
                ui->pushButton_4->setEnabled(true);
                ui->pushButton_7->setEnabled(true);
                delete[] orders;
                n = 1;
                orders = new Orders[n];
            }
            filename = fileName;
        }
    } catch (...) {
        QMessageBox::critical(this,"Ошибка","Ошибка чтения файла");
    }
    file.close();
    delete tablewidget;
    tablewidget = new QTableWidget(this);
}
void MainWindow::showorders()
{
    delete tablewidget;
    tablewidget = new QTableWidget(this);
    tablewidget->move(QPoint(250, 91));
    tablewidget->resize(430, 380);
    tablewidget->show();
    tablewidget->setColumnCount(4);
    tablewidget->setRowCount(n-1);
    QStringList headers;
            headers.append("Номер заказа");
            headers.append("Номер стола");
            headers.append("Название блюда");
            headers.append("Колличество порций");
    tablewidget->setHorizontalHeaderLabels(headers);
    tablewidget->setShowGrid(true);
    for(int i = 0 ; i < n - 1 ; i++)
    {
        tablewidget->setItem(i,0,new QTableWidgetItem(QString::number(orders[i].getordernum())));
        tablewidget->setItem(i,1,new QTableWidgetItem(QString::number(orders[i].gettablenum())));
        tablewidget->setItem(i,2,new QTableWidgetItem(QString::fromStdString(orders[i].getdishname())));
        tablewidget->setItem(i,3,new QTableWidgetItem(QString::number(orders[i].getamount())));
    }
    tablewidget->resizeColumnsToContents();
}
void MainWindow::on_pushButton_clicked()
{
    scanorders();
    showorders();
}
int order_1;
int table_1;
std::string dish;
int amount_1;
void Dialog::on_pushButton_dialog_clicked()
{
    try {
        order_1 = ui->lineEdit->text().toInt();
        checkint(order_1);
        table_1 = ui->lineEdit_2->text().toInt();
        checkint(table_1);
        dish = ui->lineEdit_3->text().toStdString();
        checkdishname(dish);
        amount_1 = ui->lineEdit_4->text().toInt();
        checkint(amount_1);
        window()->close();
    } catch (...) {
        QMessageBox::critical(this,"Ошибка","Ошибка в вводе заказа");
    }
}

void MainWindow::on_pushButton_4_clicked()
{
    int row = tablewidget->currentRow();
    for (int i = row; i < n; i++)
    {
        std::swap(orders[i], orders[i + 1]);
        if (i + 1 == n - 1)
        {
            break;
        }
    }
    n--;
    std::fstream file;
    file.open(filename.toStdString(),std::ios::trunc|std::ios::out);
    for(int i = 0 ; i < n - 1 ; i++)
    {
        file << orders[i].getordernum() << "\n";
        file << orders[i].gettablenum() << "\n";
        file << orders[i].getdishname() << "\n";
        if(i != n - 2)
        {
        file << orders[i].getamount() << "\n";
        }
        else
        {
            file << orders[i].getamount();
        }
    }
    file.close();
    showorders();
}

void MainWindow::on_pushButton_3_clicked()
{
    Dialog a;
    a.setModal(true);
    a.exec();
    int row = tablewidget->currentRow();
    Orders order;
    order.setordernum(order_1);
    order.settablenum(table_1);
    order.setdishname(dish);
    order.setamount(amount_1);
    orders[row] = order;
    std::fstream file;
    file.open(filename.toStdString(),std::ios::trunc|std::ios::out);
    for(int i = 0 ; i < n - 1 ; i++)
    {
        file << orders[i].getordernum() << "\n";
        file << orders[i].gettablenum() << "\n";
        file << orders[i].getdishname() << "\n";
        if(i != n - 2)
        {
        file << orders[i].getamount() << "\n";
        }
        else
        {
            file << orders[i].getamount();
        }
    }
    file.close();
    showorders();
}

void MainWindow::on_pushButton_2_clicked()
{
    Dialog a;
    a.setModal(true);
    a.exec();
    Orders order;
    order.setordernum(order_1);
    order.settablenum(table_1);
    order.setdishname(dish);
    order.setamount(amount_1);
    orders[n - 1] = order;
    std::fstream file;
    file.open(filename.toStdString(),std::ios::app);
    file << "\n";
    file << orders[n - 1].getordernum() << "\n";
    file << orders[n - 1].gettablenum() << "\n";
    file << orders[n - 1].getdishname() << "\n";
    file << orders[n - 1].getamount();
    my_realloc(orders,n,n+1);
    n++;
    file.close();
    showorders();
}

void MainWindow::on_pushButton_7_clicked()
{
    quicksort(0,3);
    showmenu();
}

struct max
{
public:
    int count;
    std::string name_1;
};
max arr[4];
void quicksort_1( int left , int right)
{
    int i = left;
    int j = right;
    int mid = arr[(left+right)/2].count;
    do
    {
        while(arr[i].count < mid)
        {
            i++;
        }
        while(arr[j].count > mid)
        {
            j--;
        }
        if(i <= j)
        {
            std::swap(arr[i],arr[j]);
            i++;
            j--;
        }
    }while(i < j);
    if(left < j)
    {
        quicksort_1(left,j);
    }
    if(i < right)
    {
        quicksort_1(i,right);
    }
}
QTableWidget* tablewidgetmax;
void Dialogmax::on_pushButton_dialogmax_clicked()
{
    //delete tablewidgetmax;
    tablewidgetmax = new QTableWidget(this);
    tablewidgetmax->move(QPoint(80, 40));
    tablewidgetmax->resize(250, 192);
    tablewidgetmax->show();
    tablewidgetmax->setColumnCount(2);
    tablewidgetmax->setRowCount(4);
    QStringList headers;
            headers.append("Название блюда");
            headers.append("Количество порций");
    tablewidgetmax->setHorizontalHeaderLabels(headers);
    tablewidgetmax->setShowGrid(true);
    for(int i = 0 ; i < 4 ;i++)
    {
        arr[i].count = 0;
    }
    for(int i = 0 ; i < 4 ; i++)
    {
        arr[i].name_1 = menu[i].getname();
    }
    for(int i = 0 ; i < n - 1 ; i++)
    {
        for(int j = 0 ; j < n - 1 ; j++)
        {
        if(arr[i].name_1 == orders[j].getdishname())
        {
            arr[i].count += orders[j].getamount();
        }
        }
    }
    quicksort_1(0,3);
    for(int i = 3 ; i >= 0 ; i--)
    {
        tablewidgetmax->setItem(3 - i,0,new QTableWidgetItem(QString::fromStdString(arr[i].name_1)));
        tablewidgetmax->setItem(3 - i,1,new QTableWidgetItem(QString::number(arr[i].count)));
    }
    tablewidgetmax->resizeColumnsToContents();
    //window()->close();
}
void MainWindow::on_pushButton_6_clicked()
{
    Dialogmax a;
    a.setModal(true);
    a.exec();
}

void Dialogbill::on_pushButton_bills_clicked()
{
    ui->listWidget->clear();
    int * arr = new int[n-1];
    int j = 0;
    for(int i = 0 ; i < n - 1 ; i++)
    {
        j = 0;
        while(orders[i].getdishname() != menu[j].getname())
        {
            j++;
        }
        int amount = orders[i].getamount();
        int cost = menu[j].getcost();
        arr[i] = cost * amount;
        ui->listWidget->addItem(QString::number(orders[i].getordernum()) + " Заказ --- " + QString::number(arr[i]));
    }
    delete[] arr;
}

void MainWindow::on_pushButton_5_clicked()
{
    Dialogbill a;
    a.setModal(true);
    a.exec();
}

