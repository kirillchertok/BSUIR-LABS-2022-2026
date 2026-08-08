#include <iostream>
#include "..\StaticLib\Header.h"
#include <Windows.h>
using namespace std;
int function2(int n,int m)
{
    //3
    int** arr = new int* [n];
    for (int i = 0; i < n; i++)
    {
        arr[i] = new int[m];
    }
    cout << "Заполните матрицу" << endl;
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
        {
            cin >> arr[i][j];
        }
    }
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
    //cout << "Элементы расположенные на главной диагонали матрицы и имеющие четное значение" << endl;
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
        return 0;
    }
    else
    {
        cout << "Элементы расположенные на главной диагонали матрицы и имеющие четное значение" << endl;
    }
    cout << endl;
    int* arr_1 = new int[a];
    x = 0;
    y = 0;
    while (x < n && y < m)
    {
        for (int i = 0; i < a; i++)
        {
            if (arr[x][y] % 2 == 0)
            {
                arr_1[i] = arr[x][y];
            }
        }
        x++;
        y++;
    }
    int multi = 1;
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
    return 0;
 }
int function3(int n,int q)
{
    //4
    double** arr = new double* [n];
    for (int i = 0; i < n; i++)
    {
        arr[i] = new double[q];
    }
    cout << "Заполните матрицу" << endl;
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < q; j++)
        {
            cin >> arr[i][j];
        }
    }
    cout << "Наша матрица" << endl;
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < q; j++)
        {
            cout << arr[i][j] << " ";
        }
        cout << endl;
    }
    //cout << endl;
    cout << "Индексы элементов равных 0 : ";
    int amount = 0;
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < q; j++)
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
    for (int i = 0; i < n ; i++)
    {
        for (int j = 0; j < q / 2; j++)
        {
            double t = arr[i][j];
            arr[i][j] = arr[i][q - j - 1];
            arr[i][q - j - 1] = t;
        }
    }
    for (int i = 0; i < n / 2; i++)
    {
        for (int j = 0; j < q; j++)
        {
            double t = arr[i][j];
            arr[i][j] = arr[n - i -1][j];
            arr[n - i - 1][j] = t;
        }
    }
    cout << "Матрица после преобразования" << endl;
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < q; j++)
        {
            cout << arr[i][j] << " ";
        }
        cout << endl;
    }
    for (int i = 0; i < n; i++)
    {
        delete[] arr[i];
    }
    delete[] arr;
    return n;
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
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
        {
            cin >> arr[i][j];
        }
    }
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
    int* arr_1 = new int[a]{};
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
int main()
{
    setlocale(LC_ALL, "Rus");
    int n;
    int q = 1;
    cout << "Лаборарная работа 5 . Подготовил : Черток Кирилл Сегреевич , группа : 253506" << endl;
    while (q == 1)
    {
        cout << "Введите номер задания : ";
        cin >> n;
        switch (n)
        {
        case 1:
            contextmenu(n);
            int zxc;
            cout << "Желаете начать ? Если да , введите 1 , иначе введите 2" << endl;;
            cin >> zxc;
            while (zxc == 1)
            {
                int rows_cols;
                cout << "Введите разменость матриц : " << endl;
                cin >> rows_cols;
                function1(rows_cols);
                cout << "Желаете переввести значения ? Если да , введите 1 , иначе введите 2" << endl;;
                cin >> zxc;
            }
            break;
        case 2:
            HINSTANCE load;
            load = LoadLibrary(L"Dynamiclib.dll");
            typedef int (*solve)(int*, int,int);
            solve Solve;
            Solve = (solve)GetProcAddress(load, "Solve");
            contextmenu(n);
            int size;
            cout << "Введите колличество элементов массива Х" << endl;
            cin >> size;
            int* a = new int[size];
            for (int i = 0; i < size; i++)
            {
                cin >> a[i];
            }
            if (size == 1)
            {
                cout << a[0] << endl;
            }
            else if (size == 2)
            {
                cout << Solve(a, 0, 0) * Solve(a, 1, 1);
            }
            else
            {
                int start_1 = 0;
                int end_1 = ceil(size / 2);
                int start_2 = ceil(size / 2);
                int end_2 = size - 1;
                cout << Solve(a, start_1, end_1) * Solve(a, start_2, end_2) << endl;
            }
            FreeLibrary(load);
            delete[] a;
            break;
        case 3:
            int rows;
            int cols;
            contextmenu(n);
            cout << "Введите колличество строк : ";
            cin >> rows;
            cout << "Введите колличество столбцов : ";
            cin >> cols;
            function2(rows, cols);
            break;
        case 4:
            int rows_1;
            int cols_1;
            contextmenu(n);
            cout << "Введите колличество строк : ";
            cin >> rows_1;
            cout << "Введите колличество столбцов : ";
            cin >> cols_1;
            function3(rows_1, cols_1);
            break;
        case 5:
            int rows_2;
            int cols_2;
            contextmenu(n);
            cout << "Введите колличество строк : ";
            cin >> rows_2;
            cout << "Введите колличество столбцов : ";
            cin >> cols_2;
            function4(rows_2, cols_2);
            break;
        default:
            cout << "Введите номер задания корректно" << endl;
        }
        cout << "Желаете выбрать другой номер задания ? Если да , введите 1 , иначе введите 2" << endl;
        cin >> q;
    }
}