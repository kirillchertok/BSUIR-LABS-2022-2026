#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include "C:/253506/OAiP/2/lab3/veclib/vector/vector.h"
#include <QMessageBox>
vector<int> vec;
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    ui->pushButton->setEnabled(true);
    ui->lineEdit_2->setText("Не нужно вводить");
    ui->lineEdit_2->setReadOnly(true);
    ui->lineEdit_3->setText("Не нужно вводить");
    ui->lineEdit_3->setReadOnly(true);
    ui->lineEdit_4->setText("Не нужно вводить");
    ui->lineEdit_4->setReadOnly(true);
}

MainWindow::~MainWindow()
{
    delete ui;
}
void checkint(std::string s)
{
    try {
        int in_t = stoi(s);
    } catch (...) {
        throw;
    }
}
void MainWindow::showvector()
{
    ui->listWidget->clear();
    QString res;
    for(int i = 0 ; i < vec.size(); i++)
    {
        res.push_back(QString::number(vec[i]));
        if(i != vec.size() - 1)
        {
            res.push_back(' ');
        }
    }
    ui->listWidget->addItem(res);
}
void checkindex(int ind)
{
    if(ind <= 0 || ind > vec.size())
    {
        throw;
    }
}
void MainWindow::push()
{
    try {
        checkint(ui->lineEdit->text().toStdString());
        int elem = stoi(ui->lineEdit->text().toStdString());
        vec.push_back(elem);
        showvector();
        ui->lineEdit->clear();
    } catch (...) {
        QMessageBox::critical(this,"Ошибка","Ошибка ввода");
    }
}
void MainWindow::erase()
{
    try {
        if(vec.size() != 0)
        {
        checkint(ui->lineEdit_2->text().toStdString());
        checkindex(stoi(ui->lineEdit_2->text().toStdString()));
        int index = stoi(ui->lineEdit_2->text().toStdString());
        auto iter = vec.begin();
        for(int i = 0 ; i < index; i++)
        {
            iter++;
        }
        vec.erase(iter);
        showvector();
        ui->lineEdit_2->clear();
        }
        else
        {
            QMessageBox::critical(this,"Ошибка","В векторе нет элементов");
        }
    } catch (...) {
        QMessageBox::critical(this,"Ошибка","Ошибка ввода");
    }
}
void MainWindow::erase_many()
{
    try {
        if(vec.size() != 0)
        {
            checkint(ui->lineEdit_3->text().toStdString());
            checkint(ui->lineEdit_4->text().toStdString());
            checkindex(stoi(ui->lineEdit_3->text().toStdString()));
            checkindex(stoi(ui->lineEdit_4->text().toStdString()));
            int indexstart = stoi(ui->lineEdit_3->text().toStdString());
            int indexend = stoi(ui->lineEdit_4->text().toStdString());
            auto iterstart = vec.begin();
            auto iterend = vec.begin();
            for(int i = 0 ; i < indexstart -1 ; i++)
            {
                iterstart++;
            }
            for(int i = 0 ; i < indexend - 1; i++)
            {
                iterend++;
            }
            vec.erase(iterstart,iterend);
            showvector();
            ui->lineEdit_3->clear();
            ui->lineEdit_4->clear();
        }
        else
        {
            QMessageBox::critical(this,"Ошибка","В векторе нет элементов");
        }
    } catch (...) {
        QMessageBox::critical(this,"Ошибка","Ошибка ввода");
    }
}
void MainWindow::insert()
{
    try {
        checkint(ui->lineEdit->text().toStdString());
        checkint(ui->lineEdit_2->text().toStdString());
        checkindex(stoi(ui->lineEdit_2->text().toStdString()));
        int elem = stoi(ui->lineEdit->text().toStdString());
        int index = stoi(ui->lineEdit_2->text().toStdString());
        auto iter = vec.begin();
        for(int i = 0 ; i < index - 1; i++)
        {
            iter++;
        }
        vec.insert(iter,elem);
        showvector();
        ui->lineEdit->clear();
        ui->lineEdit_2->clear();
    } catch (...) {
        QMessageBox::critical(this,"Ошибка","Ошибка ввода");
    }
}
void MainWindow::on_pushButton_clicked()
{
    if(ui->comboBox->currentIndex() == 0)
    {
        push();
    }
    if(ui->comboBox->currentIndex() == 1)
    {
        if(vec.size() != 0)
        {
            vec.pop_back();
            showvector();
        }
        else
        {
            QMessageBox::critical(this,"Ошибка","В векторе нет элементов");
        }
    }
    if(ui->comboBox->currentIndex() == 2)
    {
        erase();
    }
    if(ui->comboBox->currentIndex() == 3)
    {
        erase_many();
    }
    if(ui->comboBox->currentIndex() == 4)
    {
        insert();
    }
    if(ui->comboBox->currentIndex() == 5)
    {
        int size = vec.size();
        ui->listWidget->clear();
        ui->listWidget->addItem("Размер вектора = " + QString::number(size));
    }
    if(ui->comboBox->currentIndex() == 6)
    {
        int capacity = vec.capacity();
        ui->listWidget->clear();
        ui->listWidget->addItem("Выделено памяти под " + QString::number(capacity) + "элементов");
    }
    if(ui->comboBox->currentIndex() == 7)
    {
        vec.clear();
        ui->listWidget->clear();
        showvector();
    }
}

void MainWindow::on_comboBox_currentIndexChanged(int index)
{
    ui->lineEdit->clear();
    ui->lineEdit_2->clear();
    ui->lineEdit_3->clear();
    ui->lineEdit_4->clear();
    if(ui->comboBox->currentIndex() == 0)
    {
        ui->lineEdit->setReadOnly(false);
        ui->lineEdit_2->setText("Не нужно вводить");
        ui->lineEdit_2->setReadOnly(true);
        ui->lineEdit_3->setText("Не нужно вводить");
        ui->lineEdit_3->setReadOnly(true);
        ui->lineEdit_4->setText("Не нужно вводить");
        ui->lineEdit_4->setReadOnly(true);
    }
    if(ui->comboBox->currentIndex() == 1)
    {
        ui->lineEdit->setText("Не нужно вводить");
        ui->lineEdit->setReadOnly(true);
        ui->lineEdit_2->setText("Не нужно вводить");
        ui->lineEdit_2->setReadOnly(true);
        ui->lineEdit_3->setText("Не нужно вводить");
        ui->lineEdit_3->setReadOnly(true);
        ui->lineEdit_4->setText("Не нужно вводить");
        ui->lineEdit_4->setReadOnly(true);
    }
    if(ui->comboBox->currentIndex() == 2)
    {
        ui->lineEdit->setText("Не нужно вводить");
        ui->lineEdit->setReadOnly(true);
        ui->lineEdit_2->setReadOnly(false);
        ui->lineEdit_3->setText("Не нужно вводить");
        ui->lineEdit_3->setReadOnly(true);
        ui->lineEdit_4->setText("Не нужно вводить");
        ui->lineEdit_4->setReadOnly(true);
    }
    if(ui->comboBox->currentIndex() == 3)
    {
        ui->lineEdit->setText("Не нужно вводить");
        ui->lineEdit->setReadOnly(true);
        ui->lineEdit_2->setText("Не нужно вводить");
        ui->lineEdit_2->setReadOnly(true);
        ui->lineEdit_3->setReadOnly(false);
        ui->lineEdit_4->setReadOnly(false);
    }
    if(ui->comboBox->currentIndex() == 4)
    {
        ui->lineEdit->setReadOnly(false);
        ui->lineEdit_2->setReadOnly(false);
        ui->lineEdit_3->setText("Не нужно вводить");
        ui->lineEdit_3->setReadOnly(true);
        ui->lineEdit_4->setText("Не нужно вводить");
        ui->lineEdit_4->setReadOnly(true);
    }
    if(ui->comboBox->currentIndex() == 5)
    {
        ui->lineEdit->setText("Не нужно вводить");
        ui->lineEdit->setReadOnly(true);
        ui->lineEdit_2->setText("Не нужно вводить");
        ui->lineEdit_2->setReadOnly(true);
        ui->lineEdit_3->setText("Не нужно вводить");
        ui->lineEdit_3->setReadOnly(true);
        ui->lineEdit_4->setText("Не нужно вводить");
        ui->lineEdit_4->setReadOnly(true);
    }
    if(ui->comboBox->currentIndex() == 6)
    {
        ui->lineEdit->setText("Не нужно вводить");
        ui->lineEdit->setReadOnly(true);
        ui->lineEdit_2->setText("Не нужно вводить");
        ui->lineEdit_2->setReadOnly(true);
        ui->lineEdit_3->setText("Не нужно вводить");
        ui->lineEdit_3->setReadOnly(true);
        ui->lineEdit_4->setText("Не нужно вводить");
        ui->lineEdit_4->setReadOnly(true);
    }
    if(ui->comboBox->currentIndex() == 7)
    {
        ui->lineEdit->setText("Не нужно вводить");
        ui->lineEdit->setReadOnly(true);
        ui->lineEdit_2->setText("Не нужно вводить");
        ui->lineEdit_2->setReadOnly(true);
        ui->lineEdit_3->setText("Не нужно вводить");
        ui->lineEdit_3->setReadOnly(true);
        ui->lineEdit_4->setText("Не нужно вводить");
        ui->lineEdit_4->setReadOnly(true);
    }
}

