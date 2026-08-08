 #include "mainwindow.h"
#include <iostream>
#include "./ui_mainwindow.h"
#include "product.h"
#include "dialogprod.h"
#include "ui_dialogprod.h"
#include "dialogcost.h"
#include "ui_dialogcost.h"
#include "dialog.h"
#include "ui_dialog.h"
#include "dialogsearch.h"
#include "ui_dialogsearch.h"
#include <algorithm>
#include <cstddef>
#include <iterator>
#include <memory>
#include <QFileDialog>
#include <fstream>
#include <QTableWidgetItem>
#include <QMessageBox>
#include <QGridLayout>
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
    ui->pushButton_7->setEnabled(false);
    ui->pushButton_8->setEnabled(false);
    ui->pushButton_9->setEnabled(false);
}

MainWindow::~MainWindow()
{
    delete ui;
}
template <class T>
struct element
{
    T information;
    element<T> * next;
    element<T> * prev;
};
template <class T>
class list
{
private:
    element<T>* begin;
    element<T>* end;
    int count;
public:
    list<T>()
    {
        begin = nullptr;
        end = nullptr;
        count = 0;
    }
    ~list<T>()
    {
        clear();
    }
    int getcount()
    {
        return count;
    }
    bool checkindex(int index)
    {
        return (index >= 0) && (index < count);
    }
    void changeelem(T inf , int index)
    {
        element<T>* item = move(index);
        item->information = inf;
    }
    void _delete(int index)
    {
        if(count == 0) return;
        if(!(checkindex(index))) return;
        element<T>* item = move(index);
        element<T>* itemnext = item->next;
        element<T>* itemprev = item->prev;
        if((count > 1) && (itemnext != nullptr))
        {
            itemnext->prev = itemprev;
        }
        if((count > 1) && (itemprev != nullptr))
        {
            itemprev->next = itemnext;
        }
        if(index == 0)
        {
            begin = itemnext;
        }
        if(index == count - 1)
        {
            end = itemprev;
        }
        delete item;
        count--;
    }
    void clear()
    {
        int n = count;
        for(int i = 0 ; i < n ; i++)
        {
            _delete(0);
        }
        begin = nullptr;
        end = nullptr;
        count = 0;
    }
    void create(T inf)
    {
        element<T>* elem = new element<T>;
        if(count == 0)
        {
            elem->next = nullptr;
            elem->prev = nullptr;
            elem->information = inf;
            begin = end = elem;
            count++;
        }
        else
        {
            elem->next = nullptr;
            elem->information = inf;
            elem->prev = end;
            end->next = elem;
            end = elem;
            count++;
        }
    }
    void insert(T inf,int index)
    {
        if(!(checkindex(index))) return;
        if(index == 0)
        {
            element<T>* item = new element<T>;
            item->information = inf;
            item->next = begin;
            item->prev = nullptr;
            begin->prev = item;
            begin = item;
            count++;
        }
        if(index == count)
        {
            element<T>* item = new element<T>;
            item->information = inf;
            item->next = nullptr;
            item->prev = end;
            if(end != nullptr)
            {
                end->next = item;
            }
            end = item;
            count++;
        }
        if(index != 0 && index != count)
        {
            element<T>* itemprev = move(index - 1);
            element<T>* itemnow = move(index);
            element<T>* item = new element<T>;
            item->prev = itemprev;
            item->next = itemnow;
            item->information = inf;
            itemprev->next = item;
            itemnow->prev = item;
            count++;
        }

    }
    element<T>* move(int index)
    {
        element<T>* t ;
        if(count / 2 >= index)
        {
            t = begin;
            for(int i = 0; i < index ; ++i)
            {
                t = t->next;
            }
        }
        else
        {
            t = end;
            for(int i = count - 1 ; i > index ; i--)
            {
                t = t->prev;
            }
        }
        return t;
    }
    T getelemnt(int index)
    {
        if(!(checkindex(index)))
        {
            throw "Incorrect index";
        }
        element<T>* item = move(index);
        return item->information;
    }
    T& operator [](int ind)
    {
        return getelemnt(ind);
    }
};
void checkdate(std::string date)
{
    if(date[2] != '.' || date[5] != '.')
    {
        throw "Invalid information";
    }
    try {
         int day = stoi(date.substr(0,2));
         int month = stoi(date.substr(3,2));
         int year = stoi(date.substr(6,4));
    } catch (...) {
        throw "Invalid information";
    }
}
void checkint(std::string s)
{
    try {
        int in_t = stoi(s);
    } catch (...) {
        throw "Invalid information";
    }
}
list<product> products;
list<product> products_1;
int n = 0;
QString filename;
bool empty;
void MainWindow::scanfile()
{
    ui->pushButton_2->setEnabled(false);
    ui->pushButton_3->setEnabled(false);
    ui->pushButton_4->setEnabled(false);
    ui->pushButton_5->setEnabled(false);
    ui->pushButton_6->setEnabled(false);
    ui->pushButton_7->setEnabled(false);
    ui->pushButton_8->setEnabled(false);
    ui->pushButton_9->setEnabled(false);
    QString fileName = QFileDialog::getOpenFileName(this, tr("Open File"), "/", tr("Text Docs (*.txt)"));
    std::fstream file;
    file.open(fileName.toStdString(),std::ios::in);
    std::string name;
    std::string amount;
    std::string cost;
    std::string date;
    product a;
    try {
        while(!file.eof())
        {
            file >> name;
            if(name[0])
            {
            file >> amount;
            file >> cost;
            file >> date;
            checkint(cost);
            checkint(amount);
            checkdate(date);
            a.setname(name);
            a.setamount(stoi(amount));
            a.setcost(stoi(cost));
            a.setdate(date);
            if(a.getamount() == 0)
            {
                products_1.create(a);
            }
            products.create(a);
            n++;
            ui->pushButton_2->setEnabled(true);
            ui->pushButton_3->setEnabled(true);
            ui->pushButton_4->setEnabled(true);
            ui->pushButton_5->setEnabled(true);
            ui->pushButton_6->setEnabled(true);
            ui->pushButton_7->setEnabled(true);
            ui->pushButton_8->setEnabled(true);
            ui->pushButton_9->setEnabled(true);
            empty = false;
            }
            else if(!name[0])
            {
                QMessageBox::information(this,"","Вы открыли пустой файл");
                ui->pushButton_2->setEnabled(true);
                ui->pushButton_3->setEnabled(true);
                ui->pushButton_4->setEnabled(true);
                empty = true;
                products.clear();
            }
            filename = fileName;
        }
    } catch (...) {
        QMessageBox::critical(this,"Ошибка","Ошибка чтения файла");
        products.clear();
    }
    file.close();
}
void MainWindow::showproducts()
{
    try {
        ui->tableWidget->setColumnCount(4);
        ui->tableWidget->setRowCount(products.getcount());
        QStringList headers;
        headers.append("Наименование");
        headers.append("Количество на складе");
        headers.append("Цена");
        headers.append("Дата поставки");
        ui->tableWidget->setHorizontalHeaderLabels(headers);
        product b;
        for(int i = 0 ; i < products.getcount() ; i++)
        {
            b = products.getelemnt(i);
            ui->tableWidget->setItem(i,0,new QTableWidgetItem(QString::fromStdString(b.getname())));
            ui->tableWidget->setItem(i,1,new QTableWidgetItem(QString::number(b.getamount())));
            ui->tableWidget->setItem(i,2,new QTableWidgetItem(QString::number(b.getcost())));
            ui->tableWidget->setItem(i,3,new QTableWidgetItem(QString::fromStdString(b.getdate())));
        }
        ui->tableWidget->resizeColumnsToContents();
        ui->tableWidget->resizeRowsToContents();
    } catch (...) {
        QMessageBox::critical(this,"Ошибка","Ошибка чтения файла");
    }
}
void MainWindow::on_pushButton_clicked()
{
    scanfile();
    showproducts();
}
void MainWindow::on_tableWidget_itemDoubleClicked(QTableWidgetItem *item)
{
    try {
        int index = 0;
        product b;
        for (int i = 0; i < products.getcount(); ++i)
        {
            b = products.getelemnt(i);
            if (QString::fromStdString(b.getname()) == ui->tableWidget->currentItem()->text())
            {
                index = i;
                break;
            }
        }
        QWidget* window = new QWidget();
        window->move(QPoint(190,230));
        window->resize(405,130);
        QTableWidget* tablewidget = new QTableWidget();
        QGridLayout* layout = new QGridLayout(window);
        layout->addWidget(tablewidget,0,0);
        tablewidget->setColumnCount(4);
        tablewidget->setRowCount(1);
        QStringList headers;
        headers.append("Наименование");
        headers.append("Количество на складе");
        headers.append("Цена");
        headers.append("Дата поставки");
        tablewidget->setHorizontalHeaderLabels(headers);
        b = products.getelemnt(index);
        tablewidget->setItem(0,0,new QTableWidgetItem(QString::fromStdString(b.getname())));
        tablewidget->setItem(0,1,new QTableWidgetItem(QString::number(b.getamount())));
        tablewidget->setItem(0,2,new QTableWidgetItem(QString::number(b.getcost())));
        tablewidget->setItem(0,3,new QTableWidgetItem(QString::fromStdString(b.getdate())));
        tablewidget->resizeColumnsToContents();
        window->show();
    } catch (...) {
        QMessageBox::critical(this,"Ошибка","");
    }
}
bool isleapint(int year)
{
    if(!(year % 400) || (!(year % 4) && (year % 100)))
    {
        return true;
    }
    else
    {
        return false;
    }
}
int translatetodays(std::string s)
{
    int days = 0;
    int dayinmoth[12] = {31,28,31,30,31,30,31,31,30,31,30,31};
    int dayinmotLeap[12] = {31,29,31,30,31,30,31,31,30,31,30,31};
    int year = stoi(s.substr(6,4));
    int month = stoi(s.substr(3,2));
    int day = stoi(s.substr(0,2));
    int year_kostyl = 0;
    while(year_kostyl != year)
    {
        if(isleapint(year_kostyl))
        {
            days += 366;
        }
        else
        {
            days += 365;
        }
        year_kostyl++;
    }
    if(isleapint(year))
    {
        for(int i = 0 ; i < month - 1; i++)
        {
            days += dayinmotLeap[i];
        }
    }
    else
    {
        for(int i = 0 ; i < month - 1; i++)
        {
            days += dayinmoth[i];
        }
    }
    days += day;
    return days;
}
std::string infin;
void Dialogprod::on_pushButton_clicked()
{
    ui->tableWidget->clear();
    try {
        infin = ui->lineEdit->text().toStdString();
        checkint(infin);
        QString qdate = QDate::currentDate().toString("dd.MM.yyyy");
        std::string date = qdate.toStdString();
        int currentdays = translatetodays(date);
        product b;
        int * arr = new int[products.getcount()];
        ui->tableWidget->setColumnCount(4);
        int n = 1;
        ui->tableWidget->setRowCount(n);
        QStringList headers;
        headers.append("Наименование");
        headers.append("Количество на складе");
        headers.append("Цена");
        headers.append("Дата поставки");
        ui->tableWidget->setHorizontalHeaderLabels(headers);
        for(int i = 0 ; i < products.getcount() ; i++)
        {
            b = products.getelemnt(i);
            arr[i] = currentdays - translatetodays(b.getdate());
        }
        int daysinint = stoi(infin);
        int arr_element;
        product a;
        for(int i = 0 ; i < products.getcount() ; i++)
        {
            arr_element = arr[i];
            if(daysinint < arr_element)
            {
                ui->tableWidget->setRowCount(n);
                a = products.getelemnt(i);
                ui->tableWidget->setItem(n - 1,0,new QTableWidgetItem(QString::fromStdString(a.getname())));
                ui->tableWidget->setItem(n - 1,1,new QTableWidgetItem(QString::number(a.getamount())));
                ui->tableWidget->setItem(n - 1,2,new QTableWidgetItem(QString::number(a.getcost())));
                ui->tableWidget->setItem(n - 1,3,new QTableWidgetItem(QString::fromStdString(a.getdate())));
                n++;
            }
        }
        ui->tableWidget->resizeColumnsToContents();
        if(n == 1)
        {
            QMessageBox::information(this,"","Нет таких элементов");
        }
        delete[] arr;
    } catch (...) {
        QMessageBox::critical(this,"Ошибка","Некорректный ввод");
    }
}
void Dialogcost::on_pushButton_clicked()
{
    try {
        ui->tableWidget->clear();
        infin = ui->lineEdit->text().toStdString();
        checkint(infin);
        int n = 1;
        ui->tableWidget->setColumnCount(4);
        ui->tableWidget->setRowCount(n);
        QStringList headers;
        headers.append("Наименование");
        headers.append("Количество на складе");
        headers.append("Цена");
        headers.append("Дата поставки");
        ui->tableWidget->setHorizontalHeaderLabels(headers);
        product a;
        for(int i = 0 ; i < products.getcount() ; i++)
        {
            a = products.getelemnt(i);
            if(stoi(infin) > a.getcost())
            {
                ui->tableWidget->setRowCount(n);
                ui->tableWidget->setItem(n - 1,0,new QTableWidgetItem(QString::fromStdString(a.getname())));
                ui->tableWidget->setItem(n - 1,1,new QTableWidgetItem(QString::number(a.getamount())));
                ui->tableWidget->setItem(n - 1,2,new QTableWidgetItem(QString::number(a.getcost())));
                ui->tableWidget->setItem(n - 1,3,new QTableWidgetItem(QString::fromStdString(a.getdate())));
                n++;
            }
        }
        ui->tableWidget->resizeColumnsToContents();
        if(n == 1)
        {
            QMessageBox::information(this,"","Нет таких элементов");
        }
    } catch (...) {
        QMessageBox::critical(this,"Ошибка","Некорректный ввод");
    }
}
void MainWindow::on_pushButton_6_clicked()
{
    Dialogcost a;
    a.setModal(true);
    a.exec();
}
void MainWindow::on_pushButton_5_clicked()
{
    Dialogprod a;
    a.setModal(true);
    a.exec();
}
void MainWindow::on_pushButton_7_clicked()
{
    if(products_1.getcount() == 0)
    {
        QMessageBox::information(this,"","Нет таких элементов");
    }
    else
    {
        QWidget* window = new QWidget();
        window->move(QPoint(190,230));
        window->resize(405,130);
        QGridLayout* layout = new QGridLayout(window);
        QTableWidget* tablewidget = new QTableWidget();
        layout->addWidget(tablewidget,0,0);
        tablewidget->setColumnCount(4);
        tablewidget->setRowCount(products_1.getcount());
        QStringList headers;
        headers.append("Наименование");
        headers.append("Количество на складе");
        headers.append("Цена");
        headers.append("Дата поставки");
        tablewidget->setHorizontalHeaderLabels(headers);
        product b;
        for(int i = 0 ; i < products_1.getcount() ; i++)
        {
            b = products_1.getelemnt(i);
            tablewidget->setItem(i,0,new QTableWidgetItem(QString::fromStdString(b.getname())));
            tablewidget->setItem(i,1,new QTableWidgetItem(QString::number(b.getamount())));
            tablewidget->setItem(i,2,new QTableWidgetItem(QString::number(b.getcost())));
            tablewidget->setItem(i,3,new QTableWidgetItem(QString::fromStdString(b.getdate())));
        }
        tablewidget->resizeColumnsToContents();
        window->show();

    }
}
bool sorthelp(product a , product b)
{
    if(a.getcost() <= b.getcost())
    {
        return true;
    }
    else
    {
        return false;
    }
}
template<typename T>
void merge_sort(T array[], std::size_t size) noexcept
{
    if (size > 1)
    {
        std::size_t const left_size = size / 2;
        std::size_t const right_size = size - left_size;

        merge_sort(&array[0], left_size);
        merge_sort(&array[left_size], right_size);

        std::size_t lidx = 0, ridx = left_size, idx = 0;
        T* tmp_array(new T[size]);

        while (lidx < left_size || ridx < size)
        {
            if (sorthelp(array[lidx],array[ridx]))
            {
                tmp_array[idx++] = std::move(array[lidx]);
                lidx++;
            }
            else
            {
                tmp_array[idx++] = std::move(array[ridx]);
                ridx++;
            }

            if (lidx == left_size)
            {
                std::copy(std::make_move_iterator(&array[ridx]),
                          std::make_move_iterator(&array[size]),
                          &tmp_array[idx]);
                break;
            }
            if (ridx == size)
            {
                std::copy(std::make_move_iterator(&array[lidx]),
                          std::make_move_iterator(&array[left_size]),
                          &tmp_array[idx]);
                break;
            }
        }

        std::copy(std::make_move_iterator(tmp_array),
                  std::make_move_iterator(&tmp_array[size]),
                  array);
    }
}

void MainWindow::on_pushButton_9_clicked()
{
    try {
        auto arr = new product[products.getcount()];
        for(int i = 0 ; i < products.getcount() ; i++)
        {
            arr[i] = products.getelemnt(i);
        }
        merge_sort(arr,products.getcount());
        for(int i = 0 ; i < products.getcount() ; i++)
        {
            products.changeelem(arr[i],i);
        }
        delete[] arr;
        ui->tableWidget->clear();
        showproducts();
    } catch (...) {
        QMessageBox::critical(this,"Ошибка","Ошибка чтения файла");
    }
}

std::string namein;
int amountin;
int costin;
std::string datein;

void Dialog::on_pushButton_clicked()
{
    try {
        namein = ui->lineEdit_3->text().toStdString();
        checkint(ui->lineEdit->text().toStdString());
        amountin = stoi(ui->lineEdit->text().toStdString());
        checkint(ui->lineEdit_2->text().toStdString());
        costin = stoi(ui->lineEdit_2->text().toStdString());
        checkdate(ui->lineEdit_4->text().toStdString());
        datein = ui->lineEdit_4->text().toStdString();
        window()->close();
    } catch (...) {
        QMessageBox::critical(this,"Ошибка","Некорректный ввод");
    }
}

void MainWindow::on_pushButton_2_clicked()
{
    Dialog a;
    a.setModal(true);
    a.exec();
    product newproduct;
    try {
        newproduct.setname(namein);
        newproduct.setamount(amountin);
        newproduct.setcost(costin);
        newproduct.setdate(datein);
        products.create(newproduct);
        if(newproduct.getamount() == 0)
        {
            products_1.create(newproduct);
        }
        ui->tableWidget->clear();
        showproducts();
        std::fstream file;
        file.open(filename.toStdString(), std::ios::app);
        if(!empty)
        {
        file << "\n";
        }
        file << newproduct.getname() << "\n";
        file << newproduct.getamount() << "\n";
        file << newproduct.getcost() << "\n";
        file << newproduct.getdate();
        file.close();
        ui->pushButton_5->setEnabled(true);
        ui->pushButton_6->setEnabled(true);
        ui->pushButton_7->setEnabled(true);
        ui->pushButton_8->setEnabled(true);
        ui->pushButton_9->setEnabled(true);
    } catch (...) {
        QMessageBox::critical(this,"Ошибка","");
    }
}

void MainWindow::on_pushButton_4_clicked()
{
    try {
        int deleterow = ui->tableWidget->currentRow();
        products._delete(deleterow);
        ui->tableWidget->clear();
        showproducts();
        std::fstream file;
        file.open(filename.toStdString(),std::ios::trunc | std::ios::out);
        product a;
        for(int i = 0 ; i < products.getcount() ; i++)
        {
            a = products.getelemnt(i);
            file << a.getname() << "\n";
            file << a.getamount() << "\n";
            file << a.getcost() << "\n";
            if(i == products.getcount() - 1)
            {
            file << a.getdate();
            }
            else
            {
                file << a.getdate() << "\n";
            }
        }
        file.close();
        if(products.getcount() == 0)
        {
            ui->pushButton_5->setEnabled(false);
            ui->pushButton_6->setEnabled(false);
            ui->pushButton_7->setEnabled(false);
            ui->pushButton_8->setEnabled(false);
            ui->pushButton_9->setEnabled(false);
        }
    } catch (...) {
        QMessageBox::critical(this,"Ошибка","");
    }
}

void MainWindow::on_pushButton_3_clicked()
{
    try {
        int changerow = ui->tableWidget->currentRow();
        Dialog a;
        a.setModal(true);
        a.exec();
        product changeitem;
        changeitem.setname(namein);
        changeitem.setamount(amountin);
        changeitem.setcost(costin);
        changeitem.setdate(datein);
        products.changeelem(changeitem,changerow);
        ui->tableWidget->clear();
        showproducts();
        std::fstream file;
        file.open(filename.toStdString(),std::ios::trunc | std::ios::out);
        product b;
        for(int i = 0 ; i < products.getcount() ; i++)
        {
            b = products.getelemnt(i);
            file << b.getname() << "\n";
            file << b.getamount() << "\n";
            file << b.getcost() << "\n";
            if(i == products.getcount() - 1)
            {
            file << b.getdate();
            }
            else
            {
                file << b.getdate() << "\n";
            }
        }
        file.close();
    } catch (...) {
        QMessageBox::critical(this,"Ошибка","");
    }
}
std::string nameinsearach;
int amountinsearch;
int costintsearach;
std::string dateinsearch;
void Dialogsearch::on_pushButton_clicked()
{
    int rowcount = 1;
    int count = 0;
    ui->tableWidget->setColumnCount(4);
    //ui->tableWidget->setRowCount(rowcount);
    QStringList headers;
    headers.append("Наименование");
    headers.append("Количество на складе");
    headers.append("Цена");
    headers.append("Дата поставки");
    ui->tableWidget->setHorizontalHeaderLabels(headers);
    QString parametr = ui->comboBox->currentText();
    if(parametr == "Название")
    {
        nameinsearach = ui->lineEdit->text().toStdString();
        count = 0;
        product a;
        for(int i = 0 ; i < products.getcount() ; i++)
        {
            a = products.getelemnt(i);
            if(a.getname() == nameinsearach)
            {
                ui->tableWidget->setRowCount(rowcount);
                ui->tableWidget->setItem(rowcount - 1,0,new QTableWidgetItem(QString::fromStdString(a.getname())));
                ui->tableWidget->setItem(rowcount - 1,1,new QTableWidgetItem(QString::number(a.getamount())));
                ui->tableWidget->setItem(rowcount - 1,2,new QTableWidgetItem(QString::number(a.getcost())));
                ui->tableWidget->setItem(rowcount - 1,3,new QTableWidgetItem(QString::fromStdString(a.getdate())));
                rowcount++;
                count++;
            }
        }
        rowcount = 0;
        ui->tableWidget->resizeColumnsToContents();
        if(count == 0)
        {
            QMessageBox::information(this,"","Элементов с таким именем нет");
        }
    }
    if(parametr == "Количество")
    {
        amountinsearch = stoi(ui->lineEdit->text().toStdString());
        count = 0;
        product a;
        for(int i = 0 ; i < products.getcount() ; i++)
        {
            a = products.getelemnt(i);
            if(a.getamount() == amountinsearch)
            {
                ui->tableWidget->setRowCount(rowcount);
                ui->tableWidget->setItem(rowcount - 1,0,new QTableWidgetItem(QString::fromStdString(a.getname())));
                ui->tableWidget->setItem(rowcount - 1,1,new QTableWidgetItem(QString::number(a.getamount())));
                ui->tableWidget->setItem(rowcount - 1,2,new QTableWidgetItem(QString::number(a.getcost())));
                ui->tableWidget->setItem(rowcount - 1,3,new QTableWidgetItem(QString::fromStdString(a.getdate())));
                rowcount++;
                count++;
            }
        }
        rowcount = 0;
        ui->tableWidget->resizeColumnsToContents();
        if(count == 0)
        {
            QMessageBox::information(this,"","Элементов с таким именем нет");
        }
    }
    if(parametr == "Цена")
    {
        costintsearach = stoi(ui->lineEdit->text().toStdString());
        count = 0;
        product a;
        for(int i = 0 ; i < products.getcount() ; i++)
        {
            a = products.getelemnt(i);
            if(a.getcost() == costintsearach)
            {
                ui->tableWidget->setRowCount(rowcount);
                ui->tableWidget->setItem(rowcount - 1,0,new QTableWidgetItem(QString::fromStdString(a.getname())));
                ui->tableWidget->setItem(rowcount - 1,1,new QTableWidgetItem(QString::number(a.getamount())));
                ui->tableWidget->setItem(rowcount - 1,2,new QTableWidgetItem(QString::number(a.getcost())));
                ui->tableWidget->setItem(rowcount - 1,3,new QTableWidgetItem(QString::fromStdString(a.getdate())));
                rowcount++;
                count++;
            }
        }
        rowcount = 0;
        ui->tableWidget->resizeColumnsToContents();
        if(count == 0)
        {
            QMessageBox::information(this,"","Элементов с таким именем нет");
        }
    }
    if(parametr == "Дата поступления")
    {
        dateinsearch = ui->lineEdit->text().toStdString();
        count = 0;
        product a;
        for(int i = 0 ; i < products.getcount() ; i++)
        {
            a = products.getelemnt(i);
            if(a.getdate() == dateinsearch)
            {
                ui->tableWidget->setRowCount(rowcount);
                ui->tableWidget->setItem(rowcount - 1,0,new QTableWidgetItem(QString::fromStdString(a.getname())));
                ui->tableWidget->setItem(rowcount - 1,1,new QTableWidgetItem(QString::number(a.getamount())));
                ui->tableWidget->setItem(rowcount - 1,2,new QTableWidgetItem(QString::number(a.getcost())));
                ui->tableWidget->setItem(rowcount - 1,3,new QTableWidgetItem(QString::fromStdString(a.getdate())));
                rowcount++;
                count++;
            }
        }
        rowcount = 0;
        ui->tableWidget->resizeColumnsToContents();
        if(count == 0)
        {
            QMessageBox::information(this,"","Элементов с таким именем нет");
        }
    }
}
void MainWindow::on_pushButton_8_clicked()
{
    Dialogsearch a;
    a.setModal(true);
    a.exec();
}

