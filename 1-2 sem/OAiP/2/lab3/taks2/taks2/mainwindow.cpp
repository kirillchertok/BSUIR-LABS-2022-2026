#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include "dialogadd.h"
#include "./ui_dialogadd.h"
#include "C:/253506/OAiP/2/lab3/veclib/vector/vector.h"
#include "pair.cpp"
#include <QMessageBox>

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

vector<pair<vector<int>, vector<pair<int, double>>>> matrix;
vector<pair<int, double>> secondNew;
vector<int> firstNew;
void checkint(std::string s)
{
    try {
        int in_t = stoi(s);
    } catch (...) {
        throw "Invalid information";
    }
}
void checkdouble(std::string s)
{
    try {
        double doubl_e = stod(s);
    } catch (...) {
        throw "Invalid information";
    }
}
void Dialogadd::on_pushButton_clicked()
{
    try {
        std::string first = ui->lineEdit->text().toStdString();
        checkint(first);
        std::string second_1 = ui->lineEdit_2->text().toStdString();
        checkint(second_1);
        std::string second_2 = ui->lineEdit_3->text().toStdString();
        checkdouble(second_2);
        firstNew.push_back(stoi(first));
        secondNew.push_back(make_pair(stoi(second_1),stod(second_2)));
        window()->close();
    } catch (...) {
        QMessageBox::critical(this,"Ошибка","Ошибка ввода");
    }
}
QString toString1 (vector<int> vec) {
    QString help;
    for (int i = 0; i < vec.size(); ++i) {
        help += QString::number(vec[i]);
        help += ' ';
    }
    return help;
}

QString toString2(vector<pair<int, double>> vec) {
    QString help;

    for (int i = 0; i < vec.size(); ++i) {
        help += QString::number(vec[i].first()) + " " + QString::number(vec[i].second());
        help += ' ';
    }
    return help;
}
void MainWindow::on_pushButton_clicked()
{
    Dialogadd a;
    a.setModal(true);
    a.exec();
    matrix.push_back(make_pair(firstNew,secondNew));
    ui->listWidget->clear();
    ui->listWidget_2->clear();
    for(int i = 0 ; i < matrix.size() ; i++)
    {
        ui->listWidget->addItem(toString1(matrix[i].first()));
        ui->listWidget_2->addItem(toString2(matrix[i].second()));
    }
}

