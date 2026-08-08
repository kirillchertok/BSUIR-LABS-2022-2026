#include <iostream>
#include <string>
using namespace std;
int** ArrInicialization(int n, int m) {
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
                        cout << "Ошибка, повторите ввод массива:\n";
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
                    cout << "Ошибка, повторите ввод массива:\n";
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
                cout << "Ошибка, повторите ввод ";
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
int function4(int n, int m)
{
    //5
    int** arr = new int* [n];
    for (int i = 0; i < n; i++)
    {
        arr[i] = new int[m];
    }
    cout << "Заполните матрицу" << endl;
    /*for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
        {
            arr[i][j] = InputArrNum();
            while (!arr[i][j]) {
                system("cls");
                cout << "Ошибка, повторите ввод количества строк массива: ";
                arr[i][j] = InputArrNum();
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
    int a = 0;
    //cout << "Элементы расположенные на главной диагонали матрицы и имеющие четное значение" << endl;
    for (int j = 0; j < m; j++)
    {
        for (int i = 0; i < n; i++)
        {
            if (j % 2 == 0)
            {
                if (arr[i][j] % 2 == 1)
                {
                    a++;
                }
            }
        }
    }
    if (a == 0)
    {
        cout << "Нет элементов расположенных в четных столбцах данного массива и имеющих нечетное значение" << endl;
        return 0;
    }
    //cout << endl;
    int q = 0;
    int* arr_1 = new int[a] {};
    for (int j = 0; j < m; j++)
    {
        for (int i = 0; i < n; i++)
        {
            if (j % 2 == 0)
            {
                if (arr[i][j] % 2 == 1)
                {
                    arr_1[q] = arr[i][j];
                    q++;
                }
            }
        }
    }
    double sum = 0;
    for (int s = 0; s < a; s++)
    {
        sum += arr_1[s];
    }
    double srsum;
    srsum = sum / a;
    cout << "Среднее арифметическое = " << srsum << endl;
    for (int i = 0; i < n; i++)
    {
        delete[] arr[i];
    }
    delete[] arr;
    delete[] arr_1;
    return 0;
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
        int rows_2;
        int cols_2;
        contextmenu(5);
        cout << "Введите колличество строк : ";
        rows_2 = InputArr();
        while (!rows_2) {
            system("cls");
            cout << "Ошибка, повторите ввод количества строк массива: ";
            rows_2 = InputArr();
        }
        cout << "Введите колличество столбцов : ";
        cols_2 = InputArr();
        while (!cols_2) {
            system("cls");
            cout << "Ошибка, повторите ввод количества строк массива: ";
            cols_2 = InputArr();
        }
        function4(rows_2, cols_2);
        cout << "Желаете переввести значения ? Если да , введите 1 , иначе введите 2" << endl;;
        cin >> zxc;
    }
}