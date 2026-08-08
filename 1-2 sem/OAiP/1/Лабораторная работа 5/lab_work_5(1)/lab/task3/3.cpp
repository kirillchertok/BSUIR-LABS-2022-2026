#include <iostream>
#include <string>
using namespace std;
int** ArrInicialization(int n , int m) {
    int** a = new int* [n];
    for (int i = 0; i < n; i++)
    {
        a[i] = new int[m] {};
    }

    return a;
}
int** InputArrNum(int** mas, int rows, int cols) {
    string n;
    int element = 0;
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            while (1) {
                bool alpha = false;
                element = -1;
                while (1) {
                    cin >> n;
                    if (n.size() == 0 || n.size() > 10) {
                        cout << "Ошибка, повторите ввод ";
                    }
                    else break;
                }

                for (int i = 0; i < n.size(); i++) {
                    if (!isdigit(n[i])) {
                        alpha = true;
                    }
                    if (n[i] == '-' && i == 0) alpha = false;
                }
                if (!alpha) {
                    element = stoi(n);
                    break;
                }
                else {
                    cout << "Ошибка, повторите ввод ";
                }
            }
            mas[i][j] = element;
        }
    }
    return mas;
}
int InputArr()
{
    string n;
    int i = 0;
    while (1) {
        bool alpha = false;
        i = -1;
        while (1) {
            cin >> n;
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
int function2(int n, int m)
{
    int** arr = ArrInicialization(n, m);
    cout << "Заполните матрицу" << endl;
    int multi = 1;
    /*for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
        {
            arr[i][j] = InputArr();
            while (!arr[i][j]) {
                system("cls");
                cout << "Ошибка, повторите ввод количества строк массива: ";
                arr[i][j] = InputArr();
            }
        }
    }*/
    arr = InputArrNum(arr, n, m);
    cout << "Наша матрица" << endl;
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
        {
            cout << arr[i][j] << " ";
        }
        cout << endl;
    }
    int x = 0;
    int y = 0;
    int a = 0;
    while (x < n && y < m)
    {
        if (arr[x][y] % 2 == 0)
        {
            cout << arr[x][y] << " ";
            a++;
        }
        x++;
        y++;
    }
    if (a == 0)
    {
        cout << "Нет элементов расположенных на главной диагонали матрицы и имеющих четное значение" << endl;
        multi = 0;
        return multi;
    }
    else
    {
        cout << " - Элементы расположенные на главной диагонали матрицы и имеющие четное значение" << endl;
    }
    //cout << endl;
    int* arr_1 = new int[a];
    x = 0;
    y = 0;
    int i = 0;
    while (x < n && y < m)
    {
        if (arr[x][y] % 2 == 0)
        {
            arr_1[i] = arr[x][y];
            i++;
        }
        x++;
        y++;
    }
    for (int i = 0; i < a; i++)
    {
        multi *= arr_1[i];
    }
    cout << "Результат умножения = " << multi << endl;
    for (int i = 0; i < n; i++)
    {
        delete[] arr[i];
    }
    delete[] arr;
    delete[] arr_1;
    return multi;
}
int contextmenu(int);
int main()
{
    setlocale(LC_ALL, "Rus");
    int zxc;
    /*cout << "Желаете начать ? Если да , введите 1 , иначе введите 2" << endl;;
    cin >> zxc;
    while (zxc == 1)
    {*/
        int rows;
        int cols;
        contextmenu(3);
        cout << "Введите колличество строк : ";
        rows = InputArr();
        while (!rows) {
            system("cls");
            cout << "Ошибка, повторите ввод количества строк массива: ";
            rows = InputArr();
        }
        cout << "Введите колличество столбцов : ";
        cols = InputArr();
        while (!cols) {
            system("cls");
            cout << "Ошибка, повторите ввод количества строк массива: ";
            cols = InputArr();
        }
        function2(rows, cols);
        /*cout << "Желаете переввести значения ? Если да , введите 1 , иначе введите 2" << endl;
        cin >> zxc;
    }*/
}