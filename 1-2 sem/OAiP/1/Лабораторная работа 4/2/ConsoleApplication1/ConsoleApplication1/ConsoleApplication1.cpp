#include <iostream>
using namespace std;
int main()
{
    setlocale(LC_ALL, "Rus");
    cout << "Лабораторная работа 4 . Задание 2 . Вариант 15 . Выполнил : Черток Кирилл Сергеевич" << endl;
    cout << "Инициализировать при объявлении двумерный статический массив целых чисел MxN " << endl;
    cout << "Затем посчитать сумму четных членов элементов и произведение нечетных элементов матрицы" << endl;
    const int k = 4;
    const int n = 4;
    int a = 0;
    int b = 1;
    int arr[k][n]{ {1,1,1,1},{2,2,2,2},{3,3,3,3},{4,4,4,4} };
    for (int i = 0; i < k; i++)
    {
        for (int j = 0; j < n; j++)
        {
            cout << arr[i][j] << " ";
        }
        cout << endl;
    }
    cout << "Наша матрица" << endl;
    /*for (int i = 0; i < k; i++)
    {
        a += arr[i][1];
    }
    cout << "Сумма четных = " << a << endl;
    for (int i = 0; i < k; i++)
    {
        for (int j = 0; j < n; j=j+2)
        {
            b *= arr[i][j];
        }
    }
    cout << "Произведение нечетных = " << b << endl;*/
    /*for (int i = 0; i < k; i++)
    {
        for (int j = 0; j < n; j = j + 2)
        {
            if (i % 2 != 0)
            {
                j = 2;
            }
            a += arr[i][j];
        }        
    }
    cout << "Сумма четных = " << a << endl;
    for (int i = 0; i < k; i++)
    {
        for (int j = 0; j < n; j = j + 2)
        {
            if (i % 2 != 0)
            {
                j = 1;
            }
            b *= arr[i][j];
        }
    }
    cout << "Произведение нечетных = " << b << endl;*/
    for (int i = 0; i < k; i++)
    {
        for (int j = 0; j < n; j++)
        {
            if (j % 2 != 0)
            {
                a += arr[i][j];
            }
        }
    }
    cout << "Сумма четных = " << a << endl;
    for (int i = 0; i < k; i++)
    {
        for (int j = 0; j < n; j++)
        {
            if (j % 2 == 0)
            {
                b *= arr[i][j];
            }
        }
    }
    cout << "Произведение нечетных = " << b << endl;
}


