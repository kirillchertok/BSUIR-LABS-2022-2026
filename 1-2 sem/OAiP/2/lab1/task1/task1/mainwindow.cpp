#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include "dialog.h"
#include "ui_dialog.h"
#include <QDate>
#include <string>
#include <QFileDialog>
#include <QString>
#include<fstream>
#include <stdlib.h>
#include <QMessageBox>
#include <QListWidget>
#include <QTableWidgetItem>
void checkinformation(std::string s)
{
    char numbers[10] = {'0','1','2','3','4','5','6','7','8','9'};
    int count;
    if(s[2] != '.' || s[5] != '.' || s.size() != 10)
    {
        throw "Incorrect information";
    }
    for(int i = 0 ; i < s.size() ; i++)
    {
        if(i != 2 && i != 5)
        {
            count = 0;
            for(int j = 0 ; j < 10 ; j++)
            {
                if(s[i] == numbers[j])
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
    ui->pushButton_6->setEnabled(true);
    ui->pushButton_7->setEnabled(false);
    ui->pushButton_8->setEnabled(false);
    ui->pushButton_9->setEnabled(false);
}

MainWindow::~MainWindow()
{
    delete ui;
}
class Date
{
private :
    int day;
    int month;
    int year;
public:
    int getday()
    {
        return day;
    }
    int getmonth()
    {
        return month;
    }
    int getyear()
    {
        return year;
    }
    void setday(int day_1)
    {
        day_1 = day;
    }
    void setmonth(int month_1)
    {
        month_1 = month;
    }
    void setyear(int year_1)
    {
        year_1 = year;
    }
    bool isLeap()
    {
        if ((!(year % 4) && (year % 100)) || !(year % 400))
        {
            return true;
        }
        return false;
    }
    void normalisation()
    {
        int dayinmoth[12] = {31,28,31,30,31,30,31,31,30,31,30,31};
        int dayinmotLeap[12] = {31,29,31,30,31,30,31,31,30,31,30,31};
        if(month == 2)
        {
            if(isLeap())
            {
                if(day > 29)
                {
                    ++month;
                    day = day - 29;
                }
            }
            else
            {
                if(day > 28)
                {
                    ++month;
                    day = day - 28;
                }
            }
        }
        else
        {
            if(month == 4 || month == 6 || month == 9 || month == 11)
            {
                if(day > 30)
                {
                    ++month;
                    day = day - 30;
                }
            }
            else
            {
                if(day > 31)
                {
                    ++month;
                    day = day - 31;
                }
            }
        }
        if(month > 12)
        {
            ++year;
            month = month - 12;
        }
        if(day == 0)
        {
            month--;
            if(isLeap())
            {
                day = dayinmotLeap[month];
            }
            else
            {
                day = dayinmoth[month];
            }
        }
        if(month == 0)
        {
            year--;
            month = 12;
            day = dayinmoth[11];
        }
    }
    Date NextDay()
    {
        Date nextday = *this;
        nextday.day++;
        nextday.normalisation();
        return nextday;
    }
    Date  PreviousDay()
    {
        Date previousday = *this;
        previousday.day--;
        previousday.normalisation();
        return previousday;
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
    int translatetodays()
    {
        long long days = 0;
        int dayinmoth[12] = {31,28,31,30,31,30,31,31,30,31,30,31};
        int dayinmotLeap[12] = {31,29,31,30,31,30,31,31,30,31,30,31};
        int year1 = 0;
        while(year1 != year)
        {
        if(year != 0)
        {
        if(isleapint(year1))
        {
            days += 366;
        }
        else
        {
            days += 365;
        }
        }
        year1++;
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
    QString tosting()
    {
      QString s,s1,s2;
      if(day <= 9)
      {
          s += "0";
      }
      if(month <= 9)
      {
          s1 += "0";
      }
      if(year <= 9)
      {
          s2 += "000";
      }
      else if(year <= 99)
      {
          s2 += "00";
      }
      else if(year <= 999)
      {
          s2 += "0";
      }
      s += QString::number(day);
      s1 += QString::number(month);
      s2 += QString::number(year);
      s += ".";
      s += s1;
      s += ".";
      s += s2;
      return s;
    }
    std::string fromqstringtostring(QString s)
    {
        std::string s1 = s.toStdString();
        return s1;
    }
    Date fromstring(std::string& date)
    {
        Date newdate;
        newdate.day = stoi(date.substr(0, 2));
        newdate.month = stoi(date.substr(3, 2));
        newdate.year = stoi(date.substr(6, 4));
        return newdate;
    }
    short WeekNumber()
    {
        QString date = QDate::currentDate().toString("dd.MM.yyyy");
        date.replace(6,4,"0000");
        std::string s = fromqstringtostring(date);
        Date newdate = fromstring(s);
        return newdate.translatetodays() / 7 + 1;
    }
    int DaysTillYourBithday(Date bithdaydate)
    {
        QString curdate = QDate::currentDate().toString("dd.MM.yyyy");
        std::string s = fromqstringtostring(curdate);
        s.replace(6,4,"0000");
        Date currentdate = fromstring(s);
        int curdateindays = currentdate.translatetodays();
        bithdaydate.year = 0;
        int bithday = bithdaydate.translatetodays();
        if(curdateindays <= bithday)
        {
            return bithday - curdateindays;
        }
        else
        {
            return -(bithday - curdateindays);
        }
    }
    int Duration (Date date)
    {
        QString curdate = QDate::currentDate().toString("dd.MM.yyyy");
        std::string s = fromqstringtostring(curdate);
        checkinformation(s);
        Date currentdate = fromstring(s);
        int curdateindays = currentdate.translatetodays();
        int dateindays = date.translatetodays();
        if(curdateindays >= dateindays)
        {
            return curdateindays - dateindays;
        }
        else
        {
            return dateindays - curdateindays;
        }
    }
};
int n = 1;
Date *dates = new Date[n];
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
void fromstring_1(const std::string& date,Date &newdate)
{
    newdate.setday(stoi(date.substr(0, 2)));
    newdate.setday(stoi(date.substr(3, 2)));
    newdate.setday(stoi(date.substr(6, 4)));
}
QString fileName;
QTableWidget * tablewidget;
void MainWindow::scanfile()
{
    QString filename = QFileDialog::getOpenFileName(this, tr("Open File"), "/", tr("Text Docs (*.txt)"));
    std::fstream file;
    file.open(filename.toStdString(),std::ios::in);
    try {
        while(!file.eof())
        {
            std::string date1;
            file >> date1;
            if(date1[0])
            {
            checkinformation(date1);
            Date date_1;
            date_1 = date_1.fromstring(date1);
            dates[n-1] = date_1;
            size_t b;
            b = n + 1;
            my_realloc(dates,n,b);
            n++;
            ui->pushButton->setEnabled(true);
            ui->pushButton_2->setEnabled(true);
            ui->pushButton_3->setEnabled(true);
            ui->pushButton_4->setEnabled(true);
            ui->pushButton_5->setEnabled(true);
            ui->pushButton_6->setEnabled(true);
            ui->pushButton_7->setEnabled(true);
            ui->pushButton_8->setEnabled(true);
            ui->pushButton_9->setEnabled(true);
            }
            else if(!date1[0])
            {
                ui->pushButton->setEnabled(true);
                ui->pushButton_8->setEnabled(true);
                ui->pushButton_9->setEnabled(true);
                n = 1;
                delete[] dates;
                dates = new Date[n];
            }
            fileName = filename;
        }
    } catch (...) {
        QMessageBox::critical(this,"Ошибка","Ошибка чтения");
        //n = 1;
        //delete[] dates;
        //dates = new Date[n];
    }
    file.close();
    delete tablewidget;
    tablewidget = new QTableWidget(this);
    showdates();
}

void MainWindow::on_pushButton_clicked()
{
    ui->listWidget->clear();
    scanfile();
    QString s;
    for(int i = 0 ; i < n - 1 ;i++)
    {
        s = dates[i].tosting();
        ui->listWidget->addItem(s);
    }
}
std::string fromqstringtostring_1(QString s)
{
    std::string s1 = s.toStdString();
    return s1;
}
void MainWindow::on_pushButton_2_clicked()
{
    try {
        ui->listWidget_2->clear();
        QString qstr = ui->listWidget->currentItem()->text();
        std::string s1 = fromqstringtostring_1(qstr);
        Date date;
        date = date.fromstring(s1);
        ui->listWidget_2->addItem("Следующий день для даты " + qstr + " -- " +(date.NextDay()).tosting());
    } catch (...) {
        QMessageBox::critical(this,"Ошибка","");
    }
}


void MainWindow::on_pushButton_3_clicked()
{
    try {
        ui->listWidget_2->clear();
        QString qstr = ui->listWidget->currentItem()->text();
        std::string s1 = fromqstringtostring_1(qstr);
        Date date;
        date = date.fromstring(s1);
        ui->listWidget_2->addItem("Предыдущий день для даты " + qstr + " -- "+ (date.PreviousDay()).tosting());
    } catch (...) {
        QMessageBox::critical(this,"Ошибка","");
    }
}

void MainWindow::on_pushButton_4_clicked()
{
    try {
        ui->listWidget_2->clear();
        QString qstr = ui->listWidget->currentItem()->text();
        std::string s1 = fromqstringtostring_1(qstr);
        Date date;
        date = date.fromstring(s1);
        if(date.isLeap())
        {
            ui->listWidget_2->addItem("Високосный");
        }
        else
        {
            ui->listWidget_2->addItem("Не високосный");
        }
    } catch (...) {
        QMessageBox::critical(this,"Ошибка","");
    }
}


void MainWindow::on_pushButton_5_clicked()
{
    try {
        ui->listWidget_2->clear();
        Date date;
        ui->listWidget_2->addItem("Номер текущей недели - " + QString::number(date.WeekNumber()));
    } catch (...) {
        QMessageBox::critical(this,"Ошибка","");
    }
}


void MainWindow::on_pushButton_7_clicked()
{
    try {
        ui->listWidget_2->clear();
        QString qstr = ui->listWidget->currentItem()->text();
        std::string s1 = fromqstringtostring_1(qstr);
        Date date;
        date = date.fromstring(s1);
        Date date_1;
        ui->listWidget_2->addItem(QString::number(date_1.Duration(date)));
    } catch (...) {
        QMessageBox::critical(this,"Ошибка","");
    }
}

std::string datein;
void Dialog::on_pushButton_dialog_clicked()
{
    try {
        QString s = ui->lineEdit->text();
        checkinformation(fromqstringtostring_1(s));
        datein = fromqstringtostring_1(s);
        window()->close();
    } catch (...) {
        QMessageBox::critical(this,"Ошибка","Ошибка в дате");
    }
}

void MainWindow::on_pushButton_6_clicked()
{
    ui->listWidget_2->clear();
    Dialog b("Введите дату рождения");
    b.setModal(true);
    b.exec();
    Date d;
    Date datebirth = d.fromstring(datein);
    int duration = d.DaysTillYourBithday(datebirth);
    ui->listWidget_2->addItem("Разница между вашим днем рожения и сегодняшним днем = " + QString::number(duration - 1));
}


void MainWindow::on_pushButton_8_clicked()
{
    ui->listWidget_2->clear();
    Dialog b("Введите измененную дату");
    b.setModal(true);
    b.exec();
    try {
        std::fstream file;
        file.open(fileName.toStdString(),std::ios::out | std::ios::in);
        int i = ui->listWidget->currentRow();
        file.seekp(12 * i, std::ios::beg);
        file.write(datein.c_str(), 10);
        file.close();
        Date d;
        dates[i] = d.fromstring(datein);
        ui->listWidget->clear();
        QString s;
        for(int i = 0 ; i < n - 1 ;i++)
        {
            s = dates[i].tosting();
            ui->listWidget->addItem(s);
        }
        delete tablewidget;
        tablewidget = new QTableWidget(this);
        showdates();
    } catch (...) {
        QMessageBox::critical(this,"Ошибка","Ошибка в дате");
    }
}


void MainWindow::on_pushButton_9_clicked()
{
    ui->listWidget_2->clear();
    Dialog b("Введите дату , которую хотите добавить");
    b.setModal(true);
    b.exec();
    try {
        std::fstream file;
        file.open(fileName.toStdString(),std::ios::app);
        file << "\n" << datein;
        file.close();
        Date date_1;
        date_1 = date_1.fromstring(datein);
        dates[n-1] = date_1;
        size_t k;
        k = n + 1;
        my_realloc(dates,n,k);
        n++;
        ui->listWidget->clear();
        QString s;
        for(int i = 0 ; i < n - 1 ;i++)
        {
            s = dates[i].tosting();
            ui->listWidget->addItem(s);
        }
        delete tablewidget;
        tablewidget = new QTableWidget(this);
        showdates();
    } catch (...) {
        QMessageBox::critical(this,"Ошибка","Ошибка в дате");
    }
}

void MainWindow::showdates()
{
    tablewidget->move(QPoint(215, 60));
    tablewidget->resize(371, 451);
    tablewidget->show();
    tablewidget->setColumnCount(3);
    tablewidget->setRowCount(n - 1);
    QStringList headers;
            headers.append("Дата");
            headers.append("Следующий день");
            headers.append("Разница в днях с следующей");
    tablewidget->setHorizontalHeaderLabels(headers);
    tablewidget->setShowGrid(true);
    for(int i = 0 ; i < n - 1 ; i++)
    {
        tablewidget->setItem(i,0,new QTableWidgetItem(dates[i].tosting()));
        tablewidget->setItem(i,1,new QTableWidgetItem(dates[i].NextDay().tosting()));
        if(i != n - 2)
        {
        tablewidget->setItem(i,2,new QTableWidgetItem(QString::number(abs(dates[i].translatetodays() - dates[i+1].translatetodays()))));
        }
        else
        {
            tablewidget->setItem(i,2,new QTableWidgetItem("Нет следующей даты"));
        }
    }
    tablewidget->resizeColumnsToContents();
}

