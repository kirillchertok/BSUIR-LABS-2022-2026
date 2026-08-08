#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include "tree.cpp"
int rowscount;
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    ui->tableWidget->setColumnCount(2);
        QStringList headers;
            headers.append("Number");
            headers.append("Name");
        ui->tableWidget->setHorizontalHeaderLabels(headers);
        ui->tableWidget->setSelectionMode(QAbstractItemView::SingleSelection);
        ui->tableWidget->horizontalHeader()->setStretchLastSection(true);
        QVector<QString> names = {"Паша","Кирилл","Артур","Лиза","Алина"};
        for (int i = 0; i < names.size(); ++i) {
            ui->tableWidget->insertRow(i);
            ui->tableWidget->setItem(i, 0, new QTableWidgetItem(QString::number(i)));
            ui->tableWidget->setItem(i, 1, new QTableWidgetItem(names[i]));
        }
        rowscount = names.size();
}
tree Tree;
MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::ShowTree() {
    ui->treeWidget->clear();
    ui->treeWidget->setColumnCount(1);
    QTreeWidgetItem *rootItem = new QTreeWidgetItem(ui->treeWidget);
    ui->treeWidget->addTopLevelItem(rootItem);
    Tree.addNode(Tree.get_root(), rootItem);
}

void MainWindow::on_pushButton_3_clicked()
{
    Tree.clear();
    for (int i = 0; i < ui->tableWidget->rowCount(); ++i)
    {
        Tree.insert(ui->tableWidget->item(i, 1)->text().toStdString(),ui->tableWidget->item(i, 0)->text().toInt());
    }
    ShowTree();
}

void MainWindow::on_pushButton_5_clicked()
{
    QString res;
    Tree.printinorder(Tree.get_root(),res);
    ui->textBrowser->setText(res);
}

void MainWindow::on_pushButton_6_clicked()
{
    QString res;
    Tree.printpostorder(Tree.get_root(),res);
    ui->textBrowser->setText(res);
}

void MainWindow::on_pushButton_7_clicked()
{
    QString res;
    Tree.printpreorder(Tree.get_root(),res);
    ui->textBrowser->setText(res);
}


void MainWindow::on_pushButton_2_clicked()
{
    int index = ui->lineEdit->text().toInt();
    std::string str = ui->lineEdit_2->text().toStdString();
    Tree.insert(str,index);
    ui->tableWidget->insertRow(rowscount);
    ui->tableWidget->setItem(rowscount, 0, new QTableWidgetItem(QString::number(index)));
    ui->tableWidget->setItem(rowscount, 1, new QTableWidgetItem(QString::fromStdString(str)));
    rowscount++;
    ShowTree();
}

void MainWindow::on_pushButton_clicked()
{
    int index = ui->lineEdit_3->text().toInt();
    Tree.erase(index);
    ShowTree();
}

void MainWindow::on_pushButton_4_clicked()
{
    int index = ui->lineEdit_4->text().toInt();
    ui->textBrowser->setText(Tree.find(index));
}

void MainWindow::on_pushButton_8_clicked()
{
    ui->textBrowser->setText(QString::number(Tree.countright()));
}


void MainWindow::on_pushButton_9_clicked()
{
    srand(time(NULL));
    for(int i = 0 ; i < 15 ; i++)
    {
        int key = rand() % 100;
        std::string s = "xz";
        Tree.insert(s,key);
    }
    ShowTree();
}

