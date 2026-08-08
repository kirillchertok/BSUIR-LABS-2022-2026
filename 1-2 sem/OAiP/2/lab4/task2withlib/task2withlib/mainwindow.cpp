#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include "strlib.h"
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    ui->lineEdit_4->setText("Не нужно вводить");
    ui->lineEdit_4->setReadOnly(true);
}

MainWindow::~MainWindow()
{
    delete ui;
}

String basic_string;

void MainWindow::on_comboBox_currentIndexChanged(int index)
{
    ui->lineEdit->clear();
    ui->lineEdit->setReadOnly(false);
    ui->lineEdit_2->clear();
    ui->lineEdit_2->setReadOnly(false);
    ui->lineEdit_3->clear();
    ui->lineEdit_3->setReadOnly(false);
    ui->lineEdit_4->clear();
    ui->lineEdit_4->setReadOnly(false);
    if(ui->comboBox->currentIndex() == 0
            || ui->comboBox->currentIndex() == 1
            || ui->comboBox->currentIndex() == 3
            || ui->comboBox->currentIndex() == 5
            || ui->comboBox->currentIndex() == 6
            || ui->comboBox->currentIndex() == 9
            || ui->comboBox->currentIndex() == 10)
    {
        ui->lineEdit_4->setText("Не нужно вводить");
        ui->lineEdit_4->setReadOnly(true);
    }
    else if(ui->comboBox->currentIndex() == 2
            || ui->comboBox->currentIndex() == 4
            || ui->comboBox->currentIndex() == 7
            || ui->comboBox->currentIndex() == 8
            || ui->comboBox->currentIndex() == 9
            || ui->comboBox->currentIndex() == 11)
    {
        ui->lineEdit_3->setText("Не нужно вводить");
        ui->lineEdit_4->setReadOnly(true);
        ui->lineEdit_4->setText("Не нужно вводить");
        ui->lineEdit_4->setReadOnly(true);
    }
    else if(ui->comboBox->currentIndex() == 12)
    {
        ui->lineEdit_2->setText("Не нужно вводить");
        ui->lineEdit_2->setReadOnly(true);
    }
    else if(ui->comboBox->currentIndex() == 13)
    {
        ui->lineEdit->setText("Не нужно вводить");
        ui->lineEdit->setReadOnly(true);
        ui->lineEdit_2->setText("Не нужно вводить");
        ui->lineEdit_2->setReadOnly(true);
        ui->lineEdit_4->setText("Не нужно вводить");
        ui->lineEdit_4->setReadOnly(true);
    }
    else if(ui->comboBox->currentIndex() == 14)
    {
        ui->lineEdit_2->setText("Не нужно вводить");
        ui->lineEdit_2->setReadOnly(true);
        ui->lineEdit_3->setText("Не нужно вводить");
        ui->lineEdit_3->setReadOnly(true);
        ui->lineEdit_4->setText("Не нужно вводить");
        ui->lineEdit_4->setReadOnly(true);
    }
}


void MainWindow::on_pushButton_2_clicked()
{
    ui->listWidget->clear();
    const char* firststr;
    char* firststrcopy;
    const char* secstr;
    char* secstrcopy;
    int firstnum;
    int secnum;
    firststr = ui->lineEdit->text().toStdString().c_str();
    firststrcopy = const_cast<char*>(firststr);
    secstr = ui->lineEdit_2->text().toStdString().c_str();
    secstrcopy = const_cast<char*>(secstr);
    firstnum = ui->lineEdit_3->text().toInt();
    secnum = ui->lineEdit_4->text().toInt();
    if(ui->comboBox->currentIndex() == 0)
    {
        ui->listWidget->addItem(QString::fromUtf8(static_cast<const char*>(basic_string.memcpy(firststrcopy,secstr,firstnum))));
    }
    else if(ui->comboBox->currentIndex() == 1)
    {
        ui->listWidget->addItem(QString::fromUtf8(static_cast<const char*>(basic_string.memmove(firststrcopy,secstr,firstnum))));
    }
    else if(ui->comboBox->currentIndex() == 2)
    {
        ui->listWidget->addItem(QString::fromUtf8(static_cast<const char*>(basic_string.strcpy(firststrcopy,secstr))));
    }
    else if(ui->comboBox->currentIndex() == 3)
    {
        ui->listWidget->addItem(QString::fromUtf8(static_cast<const char*>(basic_string.strncpy(firststrcopy,secstr,firstnum))));
    }
    else if(ui->comboBox->currentIndex() == 4)
    {
        ui->listWidget->addItem(QString::fromLocal8Bit(static_cast<const char*>(basic_string.strcat(firststrcopy,secstr))));
    }
    else if(ui->comboBox->currentIndex() == 6)
    {
        ui->listWidget->addItem(QString::fromUtf8(static_cast<const char*>(basic_string.strncat(firststrcopy,secstr,firstnum))));
    }
    else if(ui->comboBox->currentIndex() == 7)
    {
        ui->listWidget->addItem(QString::number(basic_string.memcmp(firststrcopy,secstr,firstnum)));
    }
    else if(ui->comboBox->currentIndex() == 8)
    {
        ui->listWidget->addItem(QString::number(basic_string.strcmp(firststrcopy,secstr)));
    }
    else if(ui->comboBox->currentIndex() == 8)
    {
        ui->listWidget->addItem(QString::number(basic_string.strcoll(firststrcopy,secstr)));
    }
    else if(ui->comboBox->currentIndex() == 9)
    {
        ui->listWidget->addItem(QString::number(basic_string.strncmp(firststrcopy,secstr,firstnum)));
    }
    else if(ui->comboBox->currentIndex() == 10)
    {
        ui->listWidget->addItem(QString::fromLocal8Bit(reinterpret_cast<const char*>(basic_string.strxfrm(firststrcopy,secstr,firstnum))));
    }
    else if(ui->comboBox->currentIndex() == 11)
    {
        ui->listWidget->addItem(QString::fromLocal8Bit(reinterpret_cast<const char*>(basic_string.strtok(firststrcopy,secstr))));
    }
    else if(ui->comboBox->currentIndex() == 12)
    {
        ui->listWidget->addItem(QString::fromUtf8(static_cast<const char*>(basic_string.memset(firststrcopy,firstnum,secnum))));
    }
    else if(ui->comboBox->currentIndex() == 13)
    {
        ui->listWidget->addItem(QString::fromLocal8Bit(reinterpret_cast<const char*>(basic_string.strerror(firstnum))));
    }
    else if(ui->comboBox->currentIndex() == 14)
    {
        ui->listWidget->addItem(QString::number(basic_string.strlen(firststrcopy)));
    }
}
