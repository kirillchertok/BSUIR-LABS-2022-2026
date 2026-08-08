#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include "QMessageBox"
#include <fstream>
#include "QFileDialog"
#include "QFile"
#include "QTextStream"
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    ui->pushButton->setEnabled(false);
    ui->pushButton_2->setEnabled(false);
}

MainWindow::~MainWindow()
{
    delete ui;
}
struct element
{
    element * next;
    int inf;
};
class Stack{
private:
    element * top;
    int size;
public:
    Stack()
    {
        size = 0;
        element* top = new element();
        top->next = nullptr;
    }
    ~Stack()
    {
        size = 0;
        element * help = top;
        for(int i = 0 ; i < size ; i++)
        {
            element* zxc = help->next;
            delete help;
            help = zxc;
        }
    }
    void add(int newinf)
    {
        element* newelement = new element();
        newelement->inf = newinf;
        if(size > 0)
        {
            newelement->next = top;
            top = newelement;
        }
        else
        {
            newelement->next = nullptr;
            top = newelement;
        }
        size++;
    }
    void pop()
    {
        if(size > 0)
        {
            element* help = top->next;
            if(top)
            {
                delete top;
                top = help;
                size--;
            }
        }
    }
    int getsize()
    {
        return size;
    }
    int gettop()
    {
        return top->inf;
    }
};

void MainWindow::on_comboBox_activated(int index)
{
    if(index == 0)
    {
        ui->pushButton_2->setEnabled(false);
        ui->pushButton->setEnabled(false);
    }
    if(index == 1)
    {
        ui->pushButton_2->setEnabled(false);
        ui->pushButton->setEnabled(true);
    }
}
QString filename;
bool fileopen = false;
void MainWindow::on_pushButton_clicked()
{
    fileopen = true;
    QString fileName = QFileDialog::getOpenFileName(this, tr("Open File"), "/", tr("Text Docs (*.txt)"));
    filename = fileName;
    QFile file(fileName);
    file.open(QIODevice::ReadOnly | QIODevice::Text);
    QTextStream input(&file);
    ui->textEdit->setText(input.readAll());
    ui->pushButton_2->setEnabled(true);
}

void MainWindow::on_pushButton_2_clicked()
{
    QString str = ui->textEdit->toPlainText();
    Stack figure;
    Stack square;
    Stack circle;
    int inderrfigure;
    int inderrsquare;
    int inderrcircle;
    bool errorfigure;
    char checkarr [7] = {'{','}','[',']','(',')','\0'};
    bool check = true;
    if(check)//figure
    {
        int i;
        for(i = 0; i < str.size(); i++)
        {
            if(str[i] == checkarr[0])
            {
                figure.add(i);
            }
            if(str[i] == checkarr[1])
            {
                if(figure.getsize() > 0)
                {
                    figure.pop();
                }
                else
                {
                    check = false;
                    inderrfigure = i + 1;
                    break;
                }
            }
        }
        if(figure.getsize() > 0)
        {
            check = false;
            while(figure.getsize() != 1)
            {
                figure.pop();
            }
            inderrfigure = figure.gettop() + 1;
        }
        if(check)
        {
            figure.~Stack();
            ui->listWidget->clear();
            ui->listWidget->addItem("Все хорошо");
        }
        else
        {
            int row = 1;
            int column = 1;
            for(int j = 0 ; j < inderrfigure - 1 ; j++)
            {
                if(str[j] == '\n')
                {
                    row++;
                    column = 1;
                }
                else
                {
                    column++;
                }
            }
            ui->listWidget->clear();
            ui->listWidget->addItem("Ошибка в " + QString::number(row) + " строке , " + QString::number(column) + " столбце");
        }
    }
    if(check)//square
    {
        int i;
        for(i = 0; i < str.size(); i++)
        {
            if(str[i] == checkarr[2])
            {
                square.add(i);
            }
            if(str[i] == checkarr[3])
            {
                if(square.getsize() > 0)
                {
                    square.pop();
                }
                else
                {
                    check = false;
                    inderrsquare = i + 1;
                    break;
                }
            }
        }
        if(square.getsize() > 0)
        {
            check = false;
            while(square.getsize() != 1)
            {
                square.pop();
            }
            inderrsquare = square.gettop() + 1;
        }
        if(check)
        {
            square.~Stack();
            ui->listWidget->clear();
            ui->listWidget->addItem("Все хорошо");
        }
        else
        {
            int row = 1;
            int column = 1;
            for(int j = 0 ; j < inderrsquare - 1 ; j++)
            {
                if(str[j] == '\n')
                {
                    row++;
                    column = 1;
                }
                else
                {
                    column++;
                }
            }
            ui->listWidget->clear();
            ui->listWidget->addItem("Ошибка в " + QString::number(row) + " строке , " + QString::number(column) + " столбце");
        }
    }
    if(check)//circle
    {
        int i;
        for(i = 0; i < str.size(); i++)
        {
            if(str[i] == checkarr[4])
            {
                circle.add(i);
            }
            if(str[i] == checkarr[5])
            {
                if(circle.getsize() > 0)
                {
                    circle.pop();
                }
                else
                {
                    check = false;
                    inderrcircle = i + 1;
                    break;
                }
            }
        }
        if(circle.getsize() > 0)
        {
            check = false;
            while(circle.getsize() != 1)
            {
                circle.pop();
            }
            inderrcircle = circle.gettop() + 1;
        }
        if(check)
        {
            circle.~Stack();
            ui->listWidget->clear();
            ui->listWidget->addItem("Все хорошо");
        }
        else
        {
            int row = 1;
            int column = 1;
            for(int j = 0 ; j < inderrcircle - 1 ; j++)
            {
                if(str[j] == '\n')
                {
                    row++;
                    column = 1;
                }
                else
                {
                    column++;
                }
            }
            ui->listWidget->clear();
            ui->listWidget->addItem("Ошибка : " + QString::number(row) + " строке , " + QString::number(column) + " столбце");
        }
    }
}

void MainWindow::on_textEdit_textChanged()
{
    ui->pushButton_2->setEnabled(true);
    if(fileopen)
    {
        QFile file(filename);
        file.open(QIODevice::Truncate | QIODevice::WriteOnly | QIODevice::Text);
        QTextStream input(&file);
        input << ui->textEdit->toPlainText();
        file.close();
    }
}

