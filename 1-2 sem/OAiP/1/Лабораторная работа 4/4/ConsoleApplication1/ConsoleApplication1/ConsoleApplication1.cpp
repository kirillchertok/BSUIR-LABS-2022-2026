#include <iostream>
using namespace std;
int main()
{
    setlocale(LC_ALL, "Rus");
    int a;
    int b;
    int c = 0;
    int max = 0;
    cout << "Введите колличество строк(порядок)" << endl;
    cin >> a;
    cout << "Введите колличество столбцов " << endl;
    cin >> b;
    int** arr = new int* [a];
    for (int i = 0; i < a; i++)
    {
        arr[i] = new int[b];
    }
    cout << "Заполните массив " << endl;
    for (int i = 0; i < a; i++)
    {
        for (int j = 0; j < b; j++) {
            cin >> arr[i][j];
            if (cin.fail())
            {
                cin.clear();
                cin.ignore();
                //cout << "Ошибка ввода" << endl;
                cout << "Вадим не вводи хуету пожалуйста" << endl;
                cout << "Введи член(ы) массива правильно сука" << endl;
                cin >> arr[i][j];
            }
        }
    }
    cout << "Наша матрица" << endl;
    for (int i = 0; i < a; i++)
    {
        for (int j = 0; j < b; j++)
        {
            cout << arr[i][j] << " ";
        }
        cout << endl;
    }
    if (a == 1)
    {
        for (int j = 0; j < b; j++)
        {
            if (j == 0)
            {
                if (arr[0][j] < arr[0][j + 1])
                {
                    c++;
                }
            }
            if (j == b - 1)
            {
                if (arr[0][j] < arr[0][j - 1])
                {
                    c++;
                }
            }
            if (j != 0 && j != b - 1)
            {
                if (arr[0][j] < arr[0][j + 1] && arr[0][j] < arr[0][j - 1])
                {
                    c++;
                }
            }
        }
        cout << c;
        return 0;
    }
    if (b == 1)
    {
        for (int i = 0; i < a; i++)
        {
            if (i == 0)
            {
                if (arr[i][0] < arr[i + 1][0])
                {
                    c++;
                }
            }
            if (i == a - 1)
            {
                if (arr[i][0] < arr[i - 1][0])
                {
                    c++;
                }
            }
            if (i != 0 && i != a - 1)
            {
                if (arr[i][0] < arr[i + 1][0] && arr[i][0] < arr[i - 1][0])
                {
                    c++;
                }
            }
        }
        cout << c;
        return 0;
    }
    for (int i = 0; i < a; i++)
    {
        for (int j = 0; j < b; j++)
        {
            if (i == 0 || i == a-1)
            {
                if (j == 0 || j == b - 1)
                {
                    if (i == 0 && j == 0)
                    {
                        if (arr[i][j] < arr[i + 1][j] && arr[i][j] < arr[i][j + 1])
                        {
                            c++;
                        }
                    }
                    if (i == 0 && j == b - 1)
                    {
                        if (arr[i][j] < arr[i + 1][j] && arr[i][j] < arr[i][j - 1])
                        {
                            c++;
                        }
                    }
                    if (i == a - 1 && j == 0)
                    {
                        if (arr[i][j] < arr[i - 1][j] && arr[i][j] < arr[i][j + 1])
                        {
                            c++;
                        }
                    }
                    if (i == a - 1 && j == b - 1)
                    {
                        if (arr[i][j] < arr[i - 1][j] && arr[i][j] < arr[i][j - 1])
                        {
                            c++;
                        }
                    }
                }
                else
                {
                    if (i == 0)
                    {
                        if (arr[i][j] < arr[i + 1][j] && arr[i][j] < arr[i][j + 1] && arr[i][j] < arr[i][j - 1])
                        {
                            c++;
                        }
                    }
                    if (i == a - 1)
                    {
                        if (arr[i][j] < arr[i - 1][j] && arr[i][j] < arr[i][j + 1] && arr[i][j] < arr[i][j - 1])
                        {
                            c++;
                        }
                    }
                }
            }
            else if (j == 0 || j == b - 1)
            {
                if (j == 0)
                {
                    if (arr[i][j] < arr[i + 1][j] && arr[i][j] < arr[i - 1][j] && arr[i][j] < arr[i][j + 1])
                    {
                        c++;
                    }
                }
                if (j == b - 1)
                {
                    if (arr[i][j] < arr[i + 1][j] && arr[i][j] < arr[i - 1][j] && arr[i][j] < arr[i][j - 1])
                    {
                        c++;
                    }
                }
            }
            else if (i != 0 && i != a - 1 && j != 0 && j != b - 1)
            {
                if (arr[i][j] < arr[i + 1][j] && arr[i][j] < arr[i - 1][j] && arr[i][j] < arr[i][j - 1] && arr[i][j] < arr[i][j + 1])
                {
                    c++;
                }
            }
        }
    }
    cout << c;
    for (int i = 0; i < a; i++)
    {
        delete[] arr[i];
    }
    delete[] arr;
}

