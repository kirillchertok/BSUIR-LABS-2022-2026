#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include "map.h"
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
}

map<int,QString> tree;
MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::Show()
{
    ui->treeWidget->clear();
    ui->treeWidget->setColumnCount(1);
    QTreeWidgetItem *rootItem = new QTreeWidgetItem(ui->treeWidget);
    ui->treeWidget->addTopLevelItem(rootItem);
    addNode(tree.getroot(), rootItem);
}

void MainWindow::on_pushButton_clicked()
{
    QString key = ui->lineEdit->text();
    tree.insert(key.toInt(),key);
    Show();
}

void MainWindow::on_pushButton_2_clicked()
{
    int key = ui->lineEdit_3->text().toInt();
    tree.erase(key);
    Show();
}


void MainWindow::on_pushButton_3_clicked()
{
    for(int i = 1 ; i < 18 ; i++)
    {
        QString numq = QString::number(i);
        tree.insert(i,numq);
        Show();
    }
}

