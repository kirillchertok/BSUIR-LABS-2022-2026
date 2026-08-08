    #include "mainwindow.h"
#include "./ui_mainwindow.h"
#include "parser.cpp"
#include "QFileDialog"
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

parser pars;
QString filename;
bool fileopen = false;
void MainWindow::on_pushButton_2_clicked()
{
    ui->textBrowser->clear();
    std::vector<std::string> lines;
    QString text = ui->textEdit->toPlainText();
    QString line;
    for (int i = 0; i < text.size(); ++i) {
        line.push_back(text[i]);
            if (text[i] == '\n' || i == text.size() - 1) {
                lines.push_back(line.toStdString());
                line.clear();
            }
    }
    pars.setinput(lines);
    auto types = pars.get_types();
    ui->textBrowser->append("Типы: " + QString::number(types.size()));
    for(int i = 0 ; i < types.size();i++)
    {
        ui->textBrowser->append(QString::fromStdString(types[i].first) + "    (" + QString::number(types[i].second.first) + ", " + QString::number(types[i].second.second) + ")");
    }
    pars.get_classorstruct();
    auto classes = pars.get_classes();
    ui->textBrowser->append("\nКлассы: " + QString::number(classes.size()));
    for(int i = 0 ; i < classes.size();i++)
    {
        ui->textBrowser->append(QString::fromStdString(classes[i]));
    }
    auto structs = pars.get_struct();
    ui->textBrowser->append("\nСтруктуры: " + QString::number(structs.size()));
    for(int i = 0 ; i < structs.size();i++)
    {
        ui->textBrowser->append(QString::fromStdString(structs[i]));
    }
    auto arrays = pars.get_arrays();
    ui->textBrowser->append("\nМассивы: " + QString::number(arrays.size()));
    for(int i = 0 ; i < arrays.size();i++)
    {
        ui->textBrowser->append(QString::fromStdString(arrays[i]));
    }
    auto prototypes = pars.get_prototypes();
    ui->textBrowser->append("\nПортатипы: " + QString::number(prototypes.size()));
    for(int i = 0 ; i < prototypes.size();i++)
    {
        ui->textBrowser->append(QString::fromStdString(prototypes[i].first.first));
    }
    auto changes = pars.get_changes();
    ui->textBrowser->append("\nИзменения: " + QString::number(changes.size()));
    for(int i = 0 ; i < changes.size();i++)
    {
        ui->textBrowser->append(QString::fromStdString(changes[i].first) + "    (" + QString::number(changes[i].second.first) + ", " + QString::number(changes[i].second.second) + ")");
    }
    auto overloaded = pars.get_overload();
    ui->textBrowser->append("\nПерегруженые функции: " + QString::number(overloaded.second));
    for (const auto& p : overloaded.first)
    {
        ui->textBrowser->append(QString::fromStdString(p.first) + "    (" + QString::number(p.second.first) + ", " + QString::number(p.second.first) + ")");
    }
    auto brunches = pars.get_Branching();
    ui->textBrowser->append("\nСтроки");
    for(int i = 0 ; i< brunches.size();i++){
        ui->textBrowser->append(QString::number(brunches[i]));
    }
    ui->textBrowser->append("\nГлубина ветвления: ");
    for(int i = 0 ; i < lines.size();i++)
    {
        if(brunches[i])
        {
            ui->textBrowser->append(QString::fromStdString(lines[i].substr(0, lines[i].size() - 1)) + "    Глубина: " + QString::number(static_cast<int>(std::log(brunches[i] * 2) / std::log(2))));
        }
    }
    auto logicerrors = pars.get_errors();
    ui->textBrowser->append("\nЛогические ошибки: " + QString::number(logicerrors.size()));
    for(int i = 0 ; i < logicerrors.size();i++)
    {
        ui->textBrowser->append(QString::fromStdString(logicerrors[i]));
    }
}
void MainWindow::on_comboBox_activated(int index)
{
    if(ui->comboBox->currentIndex() == 0)
    {
        ui->pushButton->setEnabled(false);
        fileopen = false;
    }
    else if(ui->comboBox->currentIndex() == 1)
    {
        ui->pushButton->setEnabled(true);
    }
}
void MainWindow::on_pushButton_clicked()
{
    fileopen = true;
    QString fileName = QFileDialog::getOpenFileName(this, tr("Open File"), "/", tr("*.c *.cpp *.h *.hpp"));
    filename = fileName;
    QFile file(fileName);
    file.open(QIODevice::ReadOnly | QIODevice::Text);
    QTextStream input(&file);
    ui->textEdit->setText(input.readAll());
}
void MainWindow::on_textEdit_textChanged()
{
    ui->pushButton_2->setEnabled(true);
}

