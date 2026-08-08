#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include "newdialog.h"
#include "./ui_newdialog.h"
#include "C:/253506/OAiP/2/lab3/veclib/vector/vector.h"
#include "QMessageBox"
vector<vector<int>> subsequences;
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    ui->tableWidget->setColumnCount(2);
    ui->tableWidget->setRowCount(0);
    QStringList headers;
    headers.append("Последовательность");
    headers.append("Медиана");
    ui->tableWidget->setHorizontalHeaderLabels(headers);
    ui->tableWidget->resizeColumnsToContents();
}

MainWindow::~MainWindow()
{
    delete ui;
}
QString vectortostring(vector<int> vec)
{
    QString res;
    for(int i = 0 ; i < vec.size(); i++)
    {
        res.push_back(QString::number(vec[i]));
        res.push_back(' ');
    }
    return res;
}
void checkqstr(QString qstr)
{
    try {
        std::string str = qstr.toStdString();
        int check;
        for(int i = 0 ; i + 2 < str.size() ; i = i + 2)
        {
            check = stoi(str.substr(i,1));
        }
    } catch (...) {
        throw "Invalid information";
    }
}
vector<int> stringtovector(QString qstr)
{
    vector<int> res;
    try {
        checkqstr(qstr);
        std::string str = qstr.toStdString();
        int i;
        for(i = 0 ; i + 2 < str.size() ; i = i + 2)
        {
            res.push_back(stoi(str.substr(i,1)));
        }
        if(i + 1 == str.size())
        {
            res.push_back(stoi(str.substr(i,1)));
        }
        return res;
    } catch (...) {
        throw "Invalid information";
    }
}
vector<int> inputvec;
void newdialog::on_pushButton_clicked()
{
    try {
        QString input = ui->lineEdit->text();
        inputvec = stringtovector(input);
        window()->close();
    } catch (...) {
        QMessageBox::critical(this,"Ошибка","Ошибка ввода");
        throw;
    }
}

vector<int> findmedian(vector<int> vec)
{
    vector<int> resault;
    vector<int> help;
    int i = 0;
    int j = 0;
    while(i < vec.size())
    {
        j = 0;
        while(j < 3 && i < vec.size())
        {
            help.push_back(vec[i]);
            i++;
            j++;
        }
        if(help.size() == 3)
        {
            if(help[0] >= help[1] && help[0] <= help[2] || help[0] <= help[1] && help[0] >= help[2])
            {
                resault.push_back(help[0]);
            }
            else
            {
                if(help[1] >= help[0] && help[1] <= help[2] || help[1] <= help[0] && help[1] >= help[2])
                {
                    resault.push_back(help[1]);
                }
                else
                {
                    resault.push_back(help[2]);
                }
            }
        }
        if(help.size() == 2)
        {
            resault.push_back((help[0] + help[1])/2);
        }
        if(help.size() == 1)
        {
            resault.push_back(help[0]);
        }
        help.clear();
    }
    return resault;
}
void MainWindow::on_pushButton_clicked()
{
    newdialog a;
    a.setModal(true);
    a.exec();
    subsequences.push_back(inputvec);
    ui->tableWidget->setRowCount(subsequences.size());
    ui->tableWidget->setItem(subsequences.size() - 1,0,new QTableWidgetItem(vectortostring(subsequences[subsequences.size() - 1])));
    ui->tableWidget->setItem(subsequences.size() - 1,1,new QTableWidgetItem(vectortostring(findmedian(subsequences[subsequences.size() - 1]))));
    ui->tableWidget->resizeColumnsToContents();
}

