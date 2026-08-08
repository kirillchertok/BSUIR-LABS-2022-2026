#include <iostream>
using namespace std;
int main()
{
    setlocale(LC_ALL, "Rus");
    int a;
    int b;
    int c = 0;
    int max = -2147483647;
    int max1 = -2147483647;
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
                cout << "Ошибка ввода" << endl;
                cout << "Введите член(ы) массива правильно" << endl;
                cin >> arr[i][j];
            }
        }
    }
    cout << "Наша матрица A" << endl;
    for (int i = 0; i < a; i++)
    {
        for (int j = 0; j < b; j++)
        {
            cout << arr[i][j] << "\t";
        }
        cout << endl;
    }
    int** aaa = new int* [a];
    for (int i = 0; i < a; i++)
    {
        aaa[i] = new int[b];
    }
    for (int x = 0; x < a; x++)
    {
        for (int y = 0; y < b; y++)
        {
            if (x == 0)
            {
                if (y == 0)
                {
                    aaa[x][y] = arr[x][y];
                }
                else if (y != 0)
                {
                    for (int j = 0; j <= y; j++)
                    {
                        if (arr[x][j] > max)
                        {
                             max = arr[x][j];
                        }
                    }
                    aaa[x][y] = max;
                    max = -2147483647;
                }
            }
            if (x == a - 1)
            {
                if (y == 0)
                {
                    for (int i = 0; i <= x; i++)
                    {
                        if (arr[i][y] > max1)
                        {
                            max1 = arr[i][y];
                        }
                    }
                    aaa[x][y] = max1;
                    max1 = -2147483647;
                }
                /*if (y != 0)
                {
                    for (int i = 0; i <= x; i++)
                    {
                        if (arr[i][y] > max1)
                        {
                            max1 = arr[i][y];
                        }
                    }
                    for (int j = 0; j <= y; j++)
                    {
                        if (arr[x][j] > max1)
                        {
                            max1 = arr[x][j];
                        }
                    }
                    aaa[x][y] = max1;
                    max1 = -2147483647;
                }*/
                //max1 = -2147483647;
            }
            if (y == 0)
            {
                if (x != 0 && x != a - 1)
                {
                    for (int i = 0; i <= x; i++)
                    {
                        if (arr[i][y] > max1)
                        {
                            max1 = arr[i][y];
                        }
                    }
                    aaa[x][y] = max1;
                    max1 = -2147483647;
                }
            }
            /*if (y == b - 1)
            {
                for (int i = 0; i <= x; i++)
                {
                    if (arr[i][y] > max1)
                    {
                        max1 = arr[i][y];
                    }
                }
                for (int j = 0; j <= y; j++)
                {
                    if (arr[x][j] > max1)
                    {
                        max1 = arr[x][j];
                    }
                }
                aaa[x][y] = max1;
                max1 = -2147483647;
            }
            if (y != 0 && x != 0 && y != b - 1 && x != a - 1)
            {
                for (int i = 0; i <= x; i++)
                {
                    if (arr[i][y] > max1)
                    {
                        max1 = arr[i][y];
                    }
                }
                for (int j = 0; j <= y; j++)
                {
                    if (arr[x][j] > max1)
                    {
                        max1 = arr[x][j];
                    }
                }
                aaa[x][y] = max1;
                max1 = -2147483647;
            }*/
            if (y != 0 && x != 0)
            {
                for (int i = 0; i <= x; i++)
                {
                    for (int j = 0; j <= y; j++)
                    {
                        if (arr[i][j] > max1)
                        {
                            max1 = arr[i][j];
                        }
                    }
                }
                aaa[x][y] = max1;
                max1 = -2147483647;
            }
        }
    }
    cout << "Наша матрица B" << endl;;
    for (int i = 0; i < a; i++)
    {
        for (int j = 0; j < b; j++)
        {
            cout << aaa[i][j] << "\t";
        }
        cout << endl;
    }
    for (int i = 0; i < a; i++)
    {
        delete[] aaa[i];
    }
    delete[] aaa;
    for (int i = 0; i < a; i++)
    {
        delete[] arr[i];
    }
    delete[] arr;
}
