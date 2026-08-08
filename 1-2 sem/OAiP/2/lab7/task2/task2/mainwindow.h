#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTreeWidget>
#include <memory>
#include "nodemap.h"
QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
    void Show();
    void addNode(std::shared_ptr<Node<int, QString>>& node, QTreeWidgetItem *parentItem) {
            if (!node) {
                return;
            }
            QTreeWidgetItem *item = new QTreeWidgetItem(parentItem, QStringList(node->inf.second + (node->color == false ? " R" : " B")));
            addNode(node->left, item);
            addNode(node->right, item);
        }

private slots:
    void on_pushButton_clicked();

    void on_pushButton_2_clicked();

    void on_pushButton_3_clicked();

private:
    Ui::MainWindow *ui;
};
#endif // MAINWINDOW_H
