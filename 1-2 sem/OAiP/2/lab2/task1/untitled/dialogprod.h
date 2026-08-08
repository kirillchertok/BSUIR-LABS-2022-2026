#ifndef DIALOGPROD_H
#define DIALOGPROD_H

#include <QDialog>

namespace Ui {
class Dialogprod;
}

class Dialogprod : public QDialog
{
    Q_OBJECT

public:
    explicit Dialogprod(QWidget *parent = nullptr);
    ~Dialogprod();

private slots:
    void on_pushButton_clicked();

private:
    Ui::Dialogprod *ui;
};

#endif // DIALOGPROD_H
