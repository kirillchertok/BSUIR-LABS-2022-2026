#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include "abiturient.h"
#include "add_change.h"
#include "./ui_add_change.h"
#include "search.h"
#include "ui_search.h"
#include <QFileDialog>
#include <fstream>
#include <QMessageBox>
#include <QTableWidgetItem>
#include <QGridLayout>
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    ui->pushButton_2->setEnabled(false);
    ui->pushButton_3->setEnabled(false);
    ui->pushButton_4->setEnabled(false);
    ui->pushButton_5->setEnabled(false);
    ui->pushButton_6->setEnabled(false);
    ui->pushButton_7->setEnabled(false);
    ui->pushButton_8->setEnabled(false);
}

MainWindow::~MainWindow()
{
    delete ui;
}
template <class T>
struct element
{
   T inf;
   int next;
   int prev;
};
template <class T>
class list
{
private:
    element<T> * arr;
    int start;
    int end;
    int size;
public:
    ~list()
    {
        arr = nullptr;
        start = 0;
        end = 0;
        size = 0;
    }
    bool checkindex(int index)
    {
        return (index <= size) && (index >= 0);
    }
    int move(int index)
    {
        int search;
        if(size / 2 <= index)
        {
            search = start;
            for(int i = 0 ; i < index ; i++)
            {
                search = arr[search].next;
            }
        }
        else
        {
            search = end;
            for(int i = end ; i > index ; i--)
            {
                search = arr[search].prev;
            }
        }
        return search;
    }
    void create(T inf)
    {
        element<T> * newarr = new element<T> [size + 1];
        for(int i = 0 ; i < size ; i++)
        {
            newarr[i] = arr[i];
        }
        newarr[size].inf = inf;
        delete[] arr;
        if(size == 0)
        {
            newarr[size].prev = -1;
            newarr[size].next = -1;
            start = end = size;
        }
        else
        {
            newarr[size].next = -1;
            newarr[size].prev = end;
            newarr[end].next = size;
            end = size;
        }
        size++;
        arr = newarr;
    }
    void add(T inf,  int index)
    {
        if(!checkindex(index))
        {
            return;
        }
        if(index == end)
        {
            create(inf);
            return;
        }
        else if(index == start)
        {
            element<T> * newarr = new element<T> [size + 1];
            newarr[0].inf = inf;
            for(int i = 0 ; i < size ; i++)
            {
                newarr[i + 1] = arr[i];
            }
            size++;
            newarr[0].prev = 0;
            newarr[1].prev = 0;
            end = size;
            delete[] arr;
            arr = newarr;
        }
    }
    void deletebyindex(int index)
    {
        if(!checkindex(index) || !size)
        {
            return;
        }
        if(index == 0)
        {
              arr[move(index + 1)].prev = -1;
              start = move(index + 1);
        }
        else if(index == size - 1)
        {
            arr[move(index)].next = -1;
            end = move(index - 1);
        }
        else if(index != 0 && index != size - 1)
        {
            int nextelem = arr[move(index)].next;
            int prevelem = arr[move(index)].prev;
            arr[move(index - 1)].next = nextelem;
            arr[move(index + 1)].prev = prevelem;
        }
        size--;
    }
    void deleteall()
    {
        delete[] arr;
        size = 0;
        start = -1;
        end = -1;
    }
    int getsize()
    {
        return size;
    }
    T getelemnt(int index)
    {
        if(!(checkindex(index)))
        {
            throw "Incorrect index";
        }
        return arr[move(index)].inf;
    }
    void change(T infor ,int index)
    {
        arr[move(index)].inf = infor;
    }
};

QString filename;
list<abiturient> abiturients;
list<abiturient> notpassabiturients;
double minaverage;
bool empty;
void checkint(std::string s)
{
    try {
        int in_t = stoi(s);
    } catch (...) {
        throw "Invalid information";
    }
}
void MainWindow::on_pushButton_clicked()
{
    ui->pushButton_2->setEnabled(false);
    ui->pushButton_3->setEnabled(false);
    ui->pushButton_4->setEnabled(false);
    ui->pushButton_5->setEnabled(false);
    ui->pushButton_6->setEnabled(false);
    ui->pushButton_7->setEnabled(false);
    ui->pushButton_8->setEnabled(false);
    abiturients.deleteall();
    QString fileName = QFileDialog::getOpenFileName(this, tr("Open File"), "/", tr("Text Docs (*.txt)"));
    std::fstream file;
    std::string name;
    std::string adress;
    std::string mathexam;
    std::string physicsexam;
    std::string russianexam;
    double average;
    abiturient a;
    if(fileName.length())
    {
    file.open(fileName.toStdString(),std::ios::in);
    try {
        while(!file.eof())
        {
            file >> name;
            if(name[0])
            {
                a.setname(name);
                file >> adress;
                a.setadress(adress);
                file >> mathexam;
                checkint(mathexam);
                a.setmath(stoi(mathexam));
                file >> physicsexam;
                checkint(physicsexam);
                a.setphysics(stoi(physicsexam));
                file >> russianexam;
                checkint(russianexam);
                a.setrussian(stoi(russianexam));
                average = (stoi(mathexam) + stoi(physicsexam) + stoi(russianexam)) / 3.0;
                a.setaverage(average);
                abiturients.create(a);
                ui->pushButton_2->setEnabled(true);
                empty = false;
            }
            else if (!name[0])
            {
                QMessageBox::information(this,"","Вы открыли пустой файл");
                ui->pushButton_2->setEnabled(true);
                empty = true;
            }
        }
        filename = fileName;
    } catch (...) {
        QMessageBox::critical(this,"Ошибка","Ошибка чтения файла");
        abiturients.deleteall();
    }
    }
    else
    {
        return;
    }
}

void MainWindow::showabiturients()
{
    ui->tableWidget->clear();
    ui->tableWidget->setColumnCount(6);
    ui->tableWidget->setRowCount(abiturients.getsize());
    QStringList headers;
    headers.append("Имя");
    headers.append("Адресс");
    headers.append("Математика");
    headers.append("Физика");
    headers.append("Русский");
    headers.append("Средний балл");
    ui->tableWidget->setHorizontalHeaderLabels(headers);
    for(int i = 0 ; i < abiturients.getsize() ; i++)
    {
        ui->tableWidget->setItem(i,0, new QTableWidgetItem(QString::fromStdString(abiturients.getelemnt(i).getname())));
        ui->tableWidget->setItem(i,1, new QTableWidgetItem(QString::fromStdString(abiturients.getelemnt(i).getadress())));
        ui->tableWidget->setItem(i,2, new QTableWidgetItem(QString::number(abiturients.getelemnt(i).getmath())));
        ui->tableWidget->setItem(i,3, new QTableWidgetItem(QString::number(abiturients.getelemnt(i).getphyisics())));
        ui->tableWidget->setItem(i,4, new QTableWidgetItem(QString::number(abiturients.getelemnt(i).getrussian())));
        ui->tableWidget->setItem(i,5, new QTableWidgetItem(QString::number(abiturients.getelemnt(i).getaverage(),'g',2)));
    }
    ui->tableWidget->resizeColumnsToContents();
}
void checkdouble(QString qstr )
{
    try {
        std::string check = qstr.toStdString();
        double a = stod(check);
    } catch (...) {
        throw "Invalid information";
    }
}

void MainWindow::on_pushButton_2_clicked()
{
    try {
        QString input = ui->lineEdit->text();
        std::string check = input.toStdString();
        if(check[0])
        {
        checkdouble(input);
        minaverage = input.toDouble();
        ui->pushButton_3->setEnabled(true);
        ui->pushButton_4->setEnabled(true);
        ui->pushButton_5->setEnabled(true);
        ui->pushButton_6->setEnabled(true);
        ui->pushButton_7->setEnabled(true);
        ui->pushButton_8->setEnabled(true);
        for(int i = 0 ; i < abiturients.getsize(); i++)
        {
            if(abiturients.getelemnt(i).getaverage() < minaverage)
            {
                notpassabiturients.create(abiturients.getelemnt(i));
                abiturients.deletebyindex(i);
            }
        }
        showabiturients();
        }
        else
        {
            QMessageBox::critical(this,"Ошибка","Вы ничего не ввели");
        }
    } catch (...) {
        QMessageBox::critical(this,"","Ошибка ввода");
        ui->lineEdit->clear();
    }
}


void MainWindow::on_pushButton_8_clicked()
{
    if(notpassabiturients.getsize() == 0)
    {
        QMessageBox::information(this,"","Таких абитуриентов нет");
    }
    else
    {
        QWidget* window = new QWidget();
        window->move(QPoint(190,230));
        window->resize(600,130);
        QGridLayout* layout = new QGridLayout(window);
        QTableWidget* tablewidget = new QTableWidget();
        layout->addWidget(tablewidget,0,0);
        tablewidget->setColumnCount(6);
        tablewidget->setRowCount(notpassabiturients.getsize());
        QStringList headers;
        headers.append("Имя");
        headers.append("Адресс");
        headers.append("Математика");
        headers.append("Физика");
        headers.append("Русский");
        headers.append("Средний балл");
        tablewidget->setHorizontalHeaderLabels(headers);
        for(int i = 0 ; i < notpassabiturients.getsize() ; i++)
        {
            tablewidget->setItem(i,0, new QTableWidgetItem(QString::fromStdString(notpassabiturients.getelemnt(i).getname())));
            tablewidget->setItem(i,1, new QTableWidgetItem(QString::fromStdString(notpassabiturients.getelemnt(i).getadress())));
            tablewidget->setItem(i,2, new QTableWidgetItem(QString::number(notpassabiturients.getelemnt(i).getmath())));
            tablewidget->setItem(i,3, new QTableWidgetItem(QString::number(notpassabiturients.getelemnt(i).getphyisics())));
            tablewidget->setItem(i,4, new QTableWidgetItem(QString::number(notpassabiturients.getelemnt(i).getrussian())));
            tablewidget->setItem(i,5, new QTableWidgetItem(QString::number(notpassabiturients.getelemnt(i).getaverage(),'g',2)));
        }
        ui->tableWidget->resizeColumnsToContents();
        window->show();
    }
}
bool check;
abiturient inputinf;
std::string name;
std::string adress;
int math;
int physics;
int russian;
void add_change::on_pushButton_clicked()
{
    check = true;
    try {
        name = ui->lineEdit_2->text().toStdString();
        adress = ui->lineEdit->text().toStdString();
        checkint(ui->lineEdit_3->text().toStdString());
        math = stoi(ui->lineEdit_3->text().toStdString());
        checkint(ui->lineEdit_4->text().toStdString());
        physics = stoi(ui->lineEdit_4->text().toStdString());
        checkint(ui->lineEdit_5->text().toStdString());
        russian = stoi(ui->lineEdit_5->text().toStdString());
        window()->close();
    }
    catch (...)
    {
        QMessageBox::critical(this, "Ошибка", "Неверный ввод");
        check = false;
        ui->lineEdit_3->clear();
        ui->lineEdit_4->clear();
        ui->lineEdit_5->clear();
    }
}
void MainWindow::on_pushButton_7_clicked()
{
    add_change a;
    a.setModal(true);
    a.exec();
    try {
        if(check)
        {
        inputinf.setname(name);
        inputinf.setadress(adress);
        inputinf.setmath(math);
        inputinf.setphysics(physics);
        inputinf.setrussian(russian);
        inputinf.setaverage((math + physics + russian) / 3.0);
        std::fstream file;
        file.open(filename.toStdString(), std::ios::app);
        if (abiturients.getsize() != 0)
        {
            file << "\n";
        }
        file << inputinf.getname() << "\n";
        file << inputinf.getadress() << "\n";
        file << inputinf.getmath() << "\n";
        file << inputinf.getphyisics() << "\n";
        file << inputinf.getrussian();
        file.close();
        abiturients.create(inputinf);
        showabiturients();
        }
    } catch (...) {
        QMessageBox::critical(this,"Ошибка","");
    }

}


void MainWindow::on_pushButton_4_clicked()
{
    add_change a;
    a.setModal(true);
    a.exec();
    try {
        if(check)
        {
        int row = ui->tableWidget->currentRow();
        std::fstream file;
        file.open(filename.toStdString(), std::ios::out | std::ios::trunc);
        abiturients.change(inputinf,row);
        for (int i = 0; i < abiturients.getsize(); i++)
        {
            file << abiturients.getelemnt(i).getname() << "\n";
            file << abiturients.getelemnt(i).getadress() << "\n";
            file << abiturients.getelemnt(i).getmath() << "\n";
            file << abiturients.getelemnt(i).getphyisics() << "\n";
            if (i != abiturients.getsize() - 1)
            {
                file << abiturients.getelemnt(i).getrussian() << "\n";
            }
            else
            {
                file << abiturients.getelemnt(i).getrussian();
            }
        }
        showabiturients();
        file.close();
        }
    } catch (...) {
        QMessageBox::critical(this,"Ошибка","");
    }
}


void MainWindow::on_pushButton_3_clicked()
{
    int row = ui->tableWidget->currentRow();
    std::fstream file;
    file.open(filename.toStdString(), std::ios::out | std::ios::trunc);
    abiturients.deletebyindex(row);
    for (int i = 0; i < abiturients.getsize(); i++)
    {
        file << abiturients.getelemnt(i).getname() << "\n";
        file << abiturients.getelemnt(i).getadress() << "\n";
        file << abiturients.getelemnt(i).getmath() << "\n";
        file << abiturients.getelemnt(i).getphyisics() << "\n";
        if (i != abiturients.getsize() - 1)
        {
            file << abiturients.getelemnt(i).getrussian() << "\n";
        }
        else
        {
            file << abiturients.getelemnt(i).getrussian();
        }
    }
    showabiturients();
    file.close();
}

void search::on_pushButton_clicked()
{
    std::string parametr = ui->comboBox->currentText().toStdString();
    bool check = false;
    int rows = 0;
    ui->tableWidget->setColumnCount(6);
    ui->tableWidget->setRowCount(rows);
    QStringList headers;
    headers.append("Имя");
    headers.append("Адрес");
    headers.append("Математика");
    headers.append("Физика");
    headers.append("Русский");
    headers.append("Средний балл");
    ui->tableWidget->setHorizontalHeaderLabels(headers);
    if (parametr == "Фамилия")
    {
        //ui->tableWidget->clear();
        rows = 0;
        check = false;
        //ui->label->setText("Введите фамилию студента");
        std::string name = ui->lineEdit->text().toStdString();
        for (int i = 0; i < abiturients.getsize(); i++)
        {
            if (name == abiturients.getelemnt(i).getname())
            {
                ui->tableWidget->setRowCount(++rows);
                check = true;
                ui->tableWidget->setItem(rows - 1, 0, new QTableWidgetItem(QString::fromStdString(abiturients.getelemnt(i).getname())));
                ui->tableWidget->setItem(rows - 1, 1, new QTableWidgetItem(QString::fromStdString(abiturients.getelemnt(i).getadress())));
                ui->tableWidget->setItem(rows - 1, 2, new QTableWidgetItem(QString::number(abiturients.getelemnt(i).getmath())));
                ui->tableWidget->setItem(rows - 1, 3, new QTableWidgetItem(QString::number(abiturients.getelemnt(i).getphyisics())));
                ui->tableWidget->setItem(rows - 1, 4, new QTableWidgetItem(QString::number(abiturients.getelemnt(i).getrussian())));
                ui->tableWidget->setItem(rows - 1, 5, new QTableWidgetItem(QString::number(abiturients.getelemnt(i).getaverage(),'g',2)));
            }
        }
         ui->tableWidget->resizeColumnsToContents();
        if (!check)
        {
            QMessageBox::information(this,"", "Таких студентов нет");
        }
    }
    else if(parametr == "Город")
    {
        //ui->tableWidget->clear();
        rows = 0;
        check = false;
        //ui->label->setText("Введите город , в котором проживает студент");
        std::string adress = ui->lineEdit->text().toStdString();
        for (int i = 0; i < abiturients.getsize(); i++)
        {
            if (adress == abiturients.getelemnt(i).getadress())
            {
                ui->tableWidget->setRowCount(++rows);
                check = true;
                ui->tableWidget->setItem(rows - 1, 0, new QTableWidgetItem(QString::fromStdString(abiturients.getelemnt(i).getname())));
                ui->tableWidget->setItem(rows - 1, 1, new QTableWidgetItem(QString::fromStdString(abiturients.getelemnt(i).getadress())));
                ui->tableWidget->setItem(rows - 1, 2, new QTableWidgetItem(QString::number(abiturients.getelemnt(i).getmath())));
                ui->tableWidget->setItem(rows - 1, 3, new QTableWidgetItem(QString::number(abiturients.getelemnt(i).getphyisics())));
                ui->tableWidget->setItem(rows - 1, 4, new QTableWidgetItem(QString::number(abiturients.getelemnt(i).getrussian())));
                ui->tableWidget->setItem(rows - 1, 5, new QTableWidgetItem(QString::number(abiturients.getelemnt(i).getaverage(), 'g', 2)));
            }
        }
         ui->tableWidget->resizeColumnsToContents();
        if (!check)
        {
            QMessageBox::information(this, "", "Таких студентов нет");
        }
    }
    else if (parametr == "Средний балл")
    {
        //ui->tableWidget->clear();
        rows = 0;
        check = false;
        //ui->label->setText("Введите средний балл");
        double average = ui->lineEdit->text().toDouble();
        for (int i = 0; i < abiturients.getsize(); i++)
        {
            if (average < abiturients.getelemnt(i).getaverage())
            {
                ui->tableWidget->setRowCount(++rows);
                check = true;
                ui->tableWidget->setItem(rows - 1, 0, new QTableWidgetItem(QString::fromStdString(abiturients.getelemnt(i).getname())));
                ui->tableWidget->setItem(rows - 1, 1, new QTableWidgetItem(QString::fromStdString(abiturients.getelemnt(i).getadress())));
                ui->tableWidget->setItem(rows - 1, 2, new QTableWidgetItem(QString::number(abiturients.getelemnt(i).getmath())));
                ui->tableWidget->setItem(rows - 1, 3, new QTableWidgetItem(QString::number(abiturients.getelemnt(i).getphyisics())));
                ui->tableWidget->setItem(rows - 1, 4, new QTableWidgetItem(QString::number(abiturients.getelemnt(i).getrussian())));
                ui->tableWidget->setItem(rows - 1, 0, new QTableWidgetItem(QString::number(abiturients.getelemnt(i).getaverage(), 'g', 4)));
            }
        }
         ui->tableWidget->resizeColumnsToContents();
        if (!check)
        {
            QMessageBox::information(this, "", "Таких студентов нет");
        }
    }
}

void MainWindow::on_pushButton_6_clicked()
{
    search a;
    a.setModal(true);
    a.exec();
}

bool sorthelp(abiturient a , abiturient b)
{
    if(a.getaverage() <= b.getaverage())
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

void MainWindow::on_pushButton_5_clicked()
{
    try {
        auto arr = new abiturient[abiturients.getsize()];
        for(int i = 0 ; i < abiturients.getsize() ; i++)
        {
            arr[i] = abiturients.getelemnt(i);
        }
        merge_sort(arr,abiturients.getsize());
        for(int i = 0 ; i < abiturients.getsize() ; i++)
        {
            abiturients.change(arr[i],i);
        }
        delete[] arr;
        ui->tableWidget->clear();
        showabiturients();
    } catch (...) {
        QMessageBox::critical(this,"Ошибка","Ошибка чтения файла");
    }
}

