#ifndef DIALOGADD_H
#define DIALOGADD_H

#include <QDialog>

namespace Ui {
class Dialogadd;
}

class Dialogadd : public QDialog
{
    Q_OBJECT

public:
    explicit Dialogadd(QWidget *parent = nullptr);
    ~Dialogadd();

private slots:
    void on_pushButton_clicked();

private:
    Ui::Dialogadd *ui;
};

#endif // DIALOGADD_H
