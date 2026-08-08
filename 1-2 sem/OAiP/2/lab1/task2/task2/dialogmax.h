#ifndef DIALOGMAX_H
#define DIALOGMAX_H

#include <QDialog>

namespace Ui {
class Dialogmax;
}

class Dialogmax : public QDialog
{
    Q_OBJECT

public:
    explicit Dialogmax(QWidget *parent = nullptr);
    ~Dialogmax();

private slots:
    void on_pushButton_dialogmax_clicked();

private:
    Ui::Dialogmax *ui;
};

#endif // DIALOGMAX_H
