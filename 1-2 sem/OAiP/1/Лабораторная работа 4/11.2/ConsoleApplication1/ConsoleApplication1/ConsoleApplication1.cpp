#include <iostream>
#include <malloc.h>
//#include <stdlib.h>
using namespace std;
int main()
{
    setlocale(LC_ALL, "Rus");
    cout << "Лабораторная работа 4 . Задание 11 . Вариант 15 . Выполнил : Черток Кирилл Сергеевич" << endl;
    cout << "На вход подаётся поле для игры в сапёр размером n*m символов,где символ '.' означает пустое место, а символ '*' - бомбу.Требуется дополнитьэто поле числами, как в оригинальной игре." << endl;
    cout << "===================================================================================================" << endl;
    int q = 1;
    while (q == 1)
    {
        char** a;
        int n;
        int m;
        int k;
        cout << "Введите колличество строк : ";
        cin >> n;
        if (cin.fail())
        {
            cin.clear();
            cin.ignore();
            cout << "Ошибка ввода" << endl;
            cout << "Введите ЧИСЛО" << endl;
            cin >> n;
        }
        cout << "Введите колличество стоблцов : ";
        cin >> m;
        if (cin.fail())
        {
            cin.clear();
            cin.ignore();
            cout << "Ошибка ввода" << endl;
            cout << "Введите ЧИСЛО" << endl;
            cin >> m;
        }
        if ((n == 0 && m == 1) || (n == 1 && m == 0) || (n == 1 && m == 1) || (n == 0 && m == 0))
        {
            cout << "Ошибка ввода" << endl;
            cout << "Поле не может быть создано с такими значениями";
            cin >> n;
        }
        a = (char**)malloc(n * sizeof(char*));
        for (int i = 0; i < n; i++)
        {
            a[i] = (char*)malloc(m * sizeof(char));
        }
        //cout << "Заполните поле . и *" << endl;;
        //for (int i = 0; i < n; i++)
        //{
        //    for (int j = 0; j < m; j++)
        //    {
        //        cin >> a[i][j];
        //        if (a[i][j] != '*' && a[i][j] != '.')
        //        {
        //            cin.clear();
        //            cin.ignore();
        //            cout << "Ошибка ввода" << endl;
        //            cout << "Вводите только * или ." << endl;
        //            cin >> a[i][j];
        //        }
        //        /*if (cin.fail())
        //        {
        //            cin.clear();
        //            cin.ignore();
        //            cout << "Ошибка ввода" << endl;
        //            cout << "Введите ЧИСЛО" << endl;
        //            cin >> a[i][j];
        //        }*/

        //    }
        //}
        //for (int i = 0; i < n; i++)
        //{
        //    for (int j = 0; j < m; j++)
        //    {
        //        cout << "[ " << a[i][j] << " ]";
        //    }
        //    cout << endl;
        //}
        //cout << "======================================" << endl;
        srand(time(NULL));
        for (int i = 0; i < n; i++)
        {
            for (int j = 0; j < m; j++)
            {
                k = rand() % 2;
                if (k == 0)
                {
                    a[i][j] = '.';
                }
                if (k == 1)
                {
                    a[i][j] = '*';
                }
            }
        }
        for (int i = 0; i < n; i++)
        {
            for (int j = 0; j < m; j++)
            {
                if (a[i][j] == '.')
                {
                    a[i][j] = '0';
                }
            }
        }
        //for (int i = 0; i < n; i++)
        //{
        //    for (int j = 0; j < m; j++)
        //    {
        //        cout << "[ " << a[i][j] << " ]";
        //    }
        //    cout << endl;
        //}
        //cout << "======================================" << endl;
        for (int i = 0; i < n; i++)
        {
            for (int j = 0; j < m; j++)
            {
                if (i == 0 && j == 0)
                {
                    if (a[i + 1][j] == '*')
                    {
                        a[i][j] = a[i][j] + 1;
                    }
                    if (a[i][j + 1] == '*')
                    {
                        a[i][j] = a[i][j] + 1;
                    }
                    if (a[i + 1][j + 1] == '*')
                    {
                        a[i][j] = a[i][j] + 1;
                    }
                }
                if (i == 0 && j == m - 1)
                {
                    if (a[i + 1][j] == '*')
                    {
                        a[i][j] = a[i][j] + 1;
                    }
                    if (a[i][j - 1] == '*')
                    {
                        a[i][j] = a[i][j] + 1;
                    }
                    if (a[i + 1][j - 1] == '*')
                    {
                        a[i][j] = a[i][j] + 1;
                    }
                }
                if (i == n - 1 && j == 0)
                {
                    if (a[i - 1][j] == '*')
                    {
                        a[i][j] = a[i][j] + 1;
                    }
                    if (a[i][j + 1] == '*')
                    {
                        a[i][j] = a[i][j] + 1;
                    }
                    if (a[i - 1][j + 1] == '*')
                    {
                        a[i][j] = a[i][j] + 1;
                    }
                }
                if (i == n - 1 && j == m - 1)
                {
                    if (a[i - 1][j] == '*')
                    {
                        a[i][j] = a[i][j] + 1;
                    }
                    if (a[i][j - 1] == '*')
                    {
                        a[i][j] = a[i][j] + 1;
                    }
                    if (a[i - 1][j - 1] == '*')
                    {
                        a[i][j] = a[i][j] + 1;
                    }
                }
                if (i == 0 && j != m - 1 && j != 0)
                {
                    if (a[i + 1][j] == '*')
                    {
                        a[i][j] = a[i][j] + 1;
                    }
                    if (a[i][j - 1] == '*')
                    {
                        a[i][j] = a[i][j] + 1;
                    }
                    if (a[i][j + 1] == '*')
                    {
                        a[i][j] = a[i][j] + 1;
                    }
                    if (a[i + 1][j - 1] == '*')
                    {
                        a[i][j] = a[i][j] + 1;
                    }
                    if (a[i + 1][j + 1] == '*')
                    {
                        a[i][j] = a[i][j] + 1;
                    }
                }
                if (i == n - 1 && j != m - 1 && j != 0)
                {
                    if (a[i - 1][j] == '*')
                    {
                        a[i][j] = a[i][j] + 1;
                    }
                    if (a[i][j - 1] == '*')
                    {
                        a[i][j] = a[i][j] + 1;
                    }
                    if (a[i][j + 1] == '*')
                    {
                        a[i][j] = a[i][j] + 1;
                    }
                    if (a[i - 1][j - 1] == '*')
                    {
                        a[i][j] = a[i][j] + 1;
                    }
                    if (a[i - 1][j + 1] == '*')
                    {
                        a[i][j] = a[i][j] + 1;
                    }
                }
                if (j == 0 && i != n - 1 && i != 0)
                {
                    if (a[i - 1][j] == '*')
                    {
                        a[i][j] = a[i][j] + 1;
                    }
                    if (a[i + 1][j] == '*')
                    {
                        a[i][j] = a[i][j] + 1;
                    }
                    if (a[i][j + 1] == '*')
                    {
                        a[i][j] = a[i][j] + 1;
                    }
                    if (a[i - 1][j + 1] == '*')
                    {
                        a[i][j] = a[i][j] + 1;
                    }
                    if (a[i + 1][j + 1] == '*')
                    {
                        a[i][j] = a[i][j] + 1;
                    }
                }
                if (j == m - 1 && i != n - 1 && i != 0)
                {
                    if (a[i - 1][j] == '*')
                    {
                        a[i][j] = a[i][j] + 1;
                    }
                    if (a[i + 1][j] == '*')
                    {
                        a[i][j] = a[i][j] + 1;
                    }
                    if (a[i][j - 1] == '*')
                    {
                        a[i][j] = a[i][j] + 1;
                    }
                    if (a[i - 1][j - 1] == '*')
                    {
                        a[i][j] = a[i][j] + 1;
                    }
                    if (a[i + 1][j - 1] == '*')
                    {
                        a[i][j] = a[i][j] + 1;
                    }
                }
                if (j != m - 1 && i != n - 1 && i != 0 && j != 0)
                {
                    if (a[i - 1][j] == '*')
                    {
                        a[i][j] = a[i][j] + 1;
                    }
                    if (a[i + 1][j] == '*')
                    {
                        a[i][j] = a[i][j] + 1;
                    }
                    if (a[i][j - 1] == '*')
                    {
                        a[i][j] = a[i][j] + 1;
                    }
                    if (a[i][j + 1] == '*')
                    {
                        a[i][j] = a[i][j] + 1;
                    }
                    if (a[i - 1][j - 1] == '*')
                    {
                        a[i][j] = a[i][j] + 1;
                    }
                    if (a[i + 1][j - 1] == '*')
                    {
                        a[i][j] = a[i][j] + 1;
                    }
                    if (a[i - 1][j + 1] == '*')
                    {
                        a[i][j] = a[i][j] + 1;
                    }
                    if (a[i + 1][j + 1] == '*')
                    {
                        a[i][j] = a[i][j] + 1;
                    }
                }
            }
        }
        for (int i = 0; i < n; i++)
        {
            for (int j = 0; j < m; j++)
            {
                if (a[i][j] == '0')
                {
                    a[i][j] = '.';
                }
            }
        }
        for (int i = 0; i < n; i++)
        {
            for (int j = 0; j < m; j++)
            {
                cout << "[ " << a[i][j] << " ]";
            }
            cout << endl;
        }
        for (int i = 0; i < n; i++)
        {
            delete[] a[i];
        }
        delete[] a;
        cout << "Если желаете продолжить введите 1 , иначе введите 2" << endl;
        cin >> q;
    }
}
