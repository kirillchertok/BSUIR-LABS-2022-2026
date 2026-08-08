#ifndef DIALOGSEARCH_H
#define DIALOGSEARCH_H

#include <QDialog>

namespace Ui {
class Dialogsearch;
}

class Dialogsearch : public QDialog
{
    Q_OBJECT

public:
    explicit Dialogsearch(QWidget *parent = nullptr);
    ~Dialogsearch();

private slots:
    void on_pushButton_clicked();

private:
    Ui::Dialogsearch *ui;
};

#endif // DIALOGSEARCH_H
