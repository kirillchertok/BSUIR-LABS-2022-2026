#include <iostream>
#include <malloc.h>
#include <stdlib.h>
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
        while (!(cin >> n))
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Ошибка ввода" << endl;
            cout << "Введите колличество строк правильно" << endl;
        }
        while (n <= 1)
        {
            cout << "Ошибка ввода" << endl;
            while (!(cin >> n))
            {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Ошибка ввода" << endl;
                cout << "Введите колличество строк правильно" << endl;
            }
        }
        cout << "Введите колличество стоблцов : ";
        while (!(cin >> m))
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Ошибка ввода" << endl;
            cout << "Введите колличество стоблцов правильно" << endl;
        }
        while (m <= 1)
        {
            cout << "Ошибка ввода" << endl;
            while (!(cin >> m))
            {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Ошибка ввода" << endl;
                cout << "Введите колличество стоблцов правильно" << endl;
            }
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
        //        while (!(cin >> a[i][j]))
        //        {
        //            cout << "Ошибка ввода" << endl;
        //            cin.clear();
        //            //while (cin.get() != '\n');
        //        }
        //        while (a[i][j] != '.' && a[i][j] != '*') 
        //        {
        //            cout << "Можно ввести только '.' или '*'. " << endl;
        //            cin.clear();
        //            while (!(cin >> a[i][j]))
        //            {
        //                cout << "Ошибка ввода" << endl;
        //                cin.clear();
        //                //while (cin.get() != '\n');
        //            }
        //        }

        //    }
        //}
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
        for (int i = 0; i < n; i++)
        {
            for (int j = 0; j < m; j++)
            {
                if (a[i][j] == '0')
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