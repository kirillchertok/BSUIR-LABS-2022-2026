#include <iostream>
#include <string>
using namespace std;
int InputArr()
{
    string n;
    int i = 0;
    while (1) {
        bool alpha = false;
        i = -1;
        while (1) {
            getline(cin, n);
            if (n.size() == 0 || n.size() > 19)
            {
                cout << "Ошибка, повторите ввод  ";
            }
            else break;
        }
        for (int i = 0; i < n.size(); i++) {
            if (!isdigit(n[i])) {
                alpha = true;
            }
        }
        if (!alpha)
        {
            i = std::stoi(n);
            break;
        }
        else
        {
            cout << "Ошибка, повторите ввод ";
        }
    }
    return i;
}
void function()
{
    int rows;
    int cols;
    cout << "Введите колличество строк : ";
    rows = InputArr();
    while (!rows) {
        system("cls");
        cout << "Ошибка, повторите ввод  ";
        rows = InputArr();
    }
    cout << "Введите колличество столбцов : ";
    cols = InputArr();
    while (!cols) {
        system("cls");
        cout << "Ошибка, повторите ввод  ";
        cols = InputArr();
    }
    double** arr = new double* [rows];
    for (int i = 0; i < rows; i++)
    {
        arr[i] = new double[cols];
    }
    cout << "Заполните матрицу" << endl;
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            cin >> arr[i][j];
        }
    }
    cout << "Наша матрица" << endl;
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            cout << arr[i][j] << " ";
        }
        cout << endl;
    }
    cout << "Индексы элементов равных 0 : ";
    int amount = 0;
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            if (arr[i][j] == 0)
            {
                amount++;
                cout << "[" << i << "]" << "[" << j << "]" << "    ";
            }
        }
    }
    cout << endl;
    cout << "Колличество элементов = " << amount << endl;
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols / 2; j++)
        {
            double t = arr[i][j];
            arr[i][j] = arr[i][cols - j - 1];
            arr[i][cols - j - 1] = t;
        }
    }
    for (int i = 0; i < rows / 2; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            double t = arr[i][j];
            arr[i][j] = arr[rows - i - 1][j];
            arr[rows - i - 1][j] = t;
        }
    }
    cout << "Матрица после преобразования" << endl;
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            cout << arr[i][j] << " ";
        }
        cout << endl;
    }
    for (int i = 0; i < rows; i++)
    {
        delete[] arr[i];
    }
    delete[] arr;
}
int contextmenu(int);
int main()
{
    setlocale(LC_ALL, "Rus");
    int zxc;
    cout << "Желаете начать ? Если да , введите 1 , иначе введите 2" << endl;;
    cin >> zxc;
    while (zxc == 1)
    {
        contextmenu(4);
        function();
        cout << "Желаете переввести значения ? Если да , введите 1 , иначе введите 2" << endl;
        cin >> zxc;
    }
}