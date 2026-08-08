#include <iostream>
#include <malloc.h>
using namespace std;
int main()
{
    setlocale(LC_ALL, "Rus");
    cout << "Лабораторная работа 4 . Задание 9 . Вариант 15 . Выполнил : Черток Кирилл Сергеевич" << endl;
    cout << "Дан трёхмерный динамический массив размером n^3 целых неотрицательных чисел . Необходимо определить диагональ с наибольшей суммой чисел.Для обхода диагоналей нельзя использовать вложенные циклы." << endl;
    cout << "===================================================================================================" << endl;
    int q = 1;
    while (q == 1)
    {
        srand(time(NULL));
        int*** a;
        int n;
        int m;
        int k;
        int dig1 = 0;
        int dig2 = 0;
        int dig3 = 0;
        int dig4 = 0;
        cout << "Введите сторону куба : ";
        //cin >> n;
        while (!(cin >> n))
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Ошибка ввода" << endl;
            cout << "Введите член(ы) массива правильно" << endl;
        }
        while (n <= 1)
        {
            cout << "Ошибка ввода" << endl;
            while (!(cin >> n))
            {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Ошибка ввода" << endl;
                cout << "Введите член(ы) массива правильно" << endl;
            }
        }
        m = n;
        k = n;
        a = (int***)malloc(n * sizeof(int**));
        for (int i = 0; i < m; i++)
        {
            a[i] = (int**)malloc(m * sizeof(int*));
            for (int j = 0; j < k; j++)
            {
                a[i][j] = (int*)malloc(k * sizeof(int));
            }
        }
        /*for (int i = 0; i < n; i++)
        {
            for(int j = 0; j < m; j++)
            {
                for (int q = 0; q < k; q++)
                {
                    a[i][j][q] = rand() % 100;
                }
            }
        }*/
        for (int i = 0; i < n; i++)
        {
            for (int j = 0; j < m; j++)
            {
                for (int q = 0; q < k; q++)
                {
                    while (!(cin >> a[i][j][q]))
                    {
                        cin.clear();
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');
                        cout << "Ошибка ввода" << endl;
                        cout << "Введите член(ы) массива правильно" << endl;
                    }
                    while (a[i][j][q] <= 0)
                    {
                        cout << "Ошибка ввода" << endl;
                        while (!(cin >> a[i][j][q]))
                        {
                            cin.clear();
                            cin.ignore(numeric_limits<streamsize>::max(), '\n');
                            cout << "Ошибка ввода" << endl;
                            cout << "Введите член(ы) массива правильно" << endl;
                        }
                    }
                }
            }
        }
        for (int i = 0; i < n; i++)
        {
            for (int j = 0; j < m; j++)
            {
                for (int q = 0; q < k; q++)
                {
                    cout << "[ " << a[i][j][q] << " ]";
                }
                cout << endl;
            }
            cout << endl;
        }
        //dig1
        int x = 0 ;
        int y = 0;
        int z = 0;
        while (x < n && y < m && z < k)
        {
            dig1 += a[x][y][z];
            x++;
            y++;
            z++;
        }
        //dig2
        x = n - 1;
        y = 0;
        z = k - 1;
        while (x >= 0 && y < m && z >= 0)
        {
            dig2 += a[x][y][z];
            x--;
            y++;
            z--;
        }
        //dig3
        x = k - 1;
        y = 0;
        z = 0;
        while (x >= 0 && y < m && z < k)
        {
            dig3 += a[x][y][z];
            x--;
            y++;
            z++;
        }
        //dig4
        x = 0;
        y = 0;
        z = k - 1;
        while (x < n && y < m && z >= 0)
        {
            dig4 += a[x][y][z];
            x++;
            y++;
            z--;
        }
        //
        if (dig1 > dig2 && dig1 > dig3 && dig1 > dig4)
        {
            x = 0;
            y = 0;
            z = 0;
            cout << "Элементы диагонали" << endl;
            while (x < n && y < m && z < k)
            {
                cout << a[x][y][z] << " ";
                x++;
                y++;
                z++;
            }
            cout << endl;
            cout << "Сумма элементов диагонали = " << dig1 << endl;
        }
        if (dig2 > dig1 && dig2 > dig3 && dig2 > dig4)
        {
            x = n - 1;
            y = 0;
            z = k - 1;
            cout << "Элементы диагонали" << endl;
            while (x >= 0 && y < m && z >= 0)
            {
                cout << a[x][y][z] << " ";
                x--;
                y++;
                z--;
            }
            cout << endl;
            cout << "Сумма элементов диагонали = " << dig2 << endl;
        }
        if (dig3 > dig1 && dig3 > dig2 && dig3 > dig4)
        {
            x = k - 1;
            y = 0;
            z = 0;
            cout << "Элементы диагонали" << endl;
            while (x >= 0 && y < m && z < k)
            {
                cout << a[x][y][z] << " ";
                x--;
                y++;
                z++;
            }
            cout << endl;
            cout << "Сумма элементов диагонали = " << dig3 << endl;
        }
        if (dig4 > dig1 && dig4 > dig2 && dig4 > dig3)
        {
            x = 0;
            y = 0;
            z = k - 1;
            cout << "Элементы диагонали" << endl;
            while (x < n && y < m && z >= 0)
            {
                cout << a[x][y][z] << " ";
                x++;
                y++;
                z--;
            }
            cout << endl;
            cout << "Сумма элементов диагонали = " << dig4 << endl;
        }
        if (dig1 == dig2 && dig1 == dig3 && dig1 == dig4)
        {
            cout << "У каждой диагонали сумма элементов = " << dig1;
            cout << endl;
        }
        for (int i = 0; i < n; i++)
        {
            for (int j = 0; j < n; j++)
            {
                free(a[i][j]);
            }
            free(a[i]);
        }
        free(a);
        cout << "Если желаете продолжить введите 1 , иначе введите 2" << endl;
        cin >> q;
        while (q != 1 && q != 2)
        {
            cout << "Введите 1 или 2: ";
            cin >> q;
        }
    }
}
