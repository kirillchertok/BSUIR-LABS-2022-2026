#ifndef DIALOGCOST_H
#define DIALOGCOST_H

#include <QDialog>

namespace Ui {
class Dialogcost;
}

class Dialogcost : public QDialog
{
    Q_OBJECT

public:
    explicit Dialogcost(QWidget *parent = nullptr);
    ~Dialogcost();

private slots:
    void on_pushButton_clicked();

private:
    Ui::Dialogcost *ui;
};

#endif // DIALOGCOST_H
