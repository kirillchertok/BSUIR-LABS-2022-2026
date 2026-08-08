#include <iostream>
#include <iomanip>
using namespace std;
int main() {
    setlocale(LC_ALL, "Rus");
    int n, i, j, m = 1, t, y, x, gang;
    int q = 1;
    cout << "Лабораторная работа 4 . Задание 13 . Выполнил : Черток Кирилл Сергеевич" << endl;
    cout << "Построить магический квадрат" << endl;
    cout << "===================================================================================================" << endl;
    while (q == 1)
    {
        cout << "Введите порядок магического квадрата : ";
        while (!(cin >> n))
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Ошибка ввода" << endl;
            cout << "Введите член(ы) массива правильно" << endl;
        }
        while (n <= 0)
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
        int** ms;
        ms = (int**)calloc(n, sizeof(*ms));
        for (int i = 0; i < n; i++)
        {
            ms[i] = (int*)calloc(n, sizeof(*ms[i]));
        }
        if (n == 2)
        {
            cout << "Магического квадрата не существует.";
        }
        else if (n == 1)
        {
            cout << "Магический квадрат:" << endl;
            cout << "1";
        }
        else if (n % 2 == 1)
        {
            i = 0;
            j = static_cast<int>(n / 2); // Высчитывание среднего элемента
            ms[i][j] = 1; // Средний элемент верхней строки равен 1
            // Заполнение магического квадрата
            for (int k = 2; k < n * n + 1; k++) {
                if (i - 1 >= 0 && j - 1 >= 0 && ms[i - 1][j - 1] == 0)
                {
                    ms[i - 1][j - 1] = k;
                    i--;
                    j--;
                }
                else if (i - 1 >= 0 && j - 1 >= 0 && ms[i - 1][j - 1] != 0)
                {
                    ms[i + 1][j] = k;
                    i++;
                }
                else if (i - 1 < 0 && j - 1 >= 0)
                {
                    ms[n - 1][j - 1] = k;
                    i = n - 1;
                    j--;
                }
                else if (i - 1 >= 0 && j - 1 < 0)
                {
                    ms[i - 1][n - 1] = k;
                    i--;
                    j = n - 1;
                }
                else if (i - 1 < 0 && j - 1 < 0 && ms[n - 1][n - 1] != 0)
                {
                    ms[i + 1][j] = k;
                    i++;
                }
            }
        }
        else if (n % 4 == 0) {
            int** ss;
            ss = (int**)malloc(n * sizeof(int*));
            for (long long int i = 0; i < n; ++i)
            {
                ss[i] = (int*)malloc(n * sizeof(int));
            }
            // Заполнение от 0 до n^2 магического квадрата
            for (int i = 0; i < n; i++)
            {
                for (int j = 0; j < n; j++)
                {
                    ms[i][j] = m;
                    m++;
                }
            }
            m = n * n;
            // Заполнение вспомогательного квадрата
            for (int i = 0; i < n; i++)
            {
                for (int j = 0; j < n; j++)
                {
                    ss[i][j] = m;
                    m--;
                }
            }
            // Длина одного маленького квадрата
            m = (n / 4) * (n / 4);
            t = 1;
            i = 0;
            j = 0;
            // Перестановка элементов из вспомогательного в магический квадрат по диагоналям
            while (t < m + 1)
            {
                t++;
                y = i;
                x = j;
                while (y < i + 4)
                {
                    ms[y][x] = ss[y][x];
                    y++;
                    x++;
                }
                y = i + 3;
                x = j;
                while (x < i + 4)
                {
                    ms[y][x] = ss[y][x];
                    y--;
                    x++;
                }
                if (j + 4 < n)
                {
                    j += 4;
                }
                else if (j + 4 >= n)
                {
                    j = 0;
                    i += 4;
                }
            }
            for (long long int i = 0; i < n; i++)
            {
                free(ss[i]);
            }
            free(ss);
        }
        else {
            int zxc = n / 2;
            int** arr_1;
            arr_1 = (int**)calloc(zxc, sizeof(*arr_1));
            int** arr_2;
            arr_2 = (int**)calloc(zxc, sizeof(*arr_2));
            int** arr_3;
            arr_3 = (int**)calloc(zxc, sizeof(*arr_3));
            int** arr_4;
            arr_4 = (int**)calloc(zxc, sizeof(*arr_4));
            for (int i = 0; i < zxc; i++)
            {
                arr_1[i] = (int*)calloc(zxc, sizeof(*arr_1[i]));
            }
            for (int i = 0; i < zxc; i++)
            {
                arr_2[i] = (int*)calloc(zxc, sizeof(*arr_2[i]));
            }
            for (int i = 0; i < zxc; i++)
            {
                arr_3[i] = (int*)calloc(zxc, sizeof(*arr_3[i]));
            }
            for (int i = 0; i < zxc; i++)
            {
                arr_4[i] = (int*)calloc(zxc, sizeof(*arr_4[i]));
            }
            // Высчитывание максимальных значений в маленьких квадратах
            int pred1 = n * n / 4;
            int pred2 = n * n / 2;
            int pred3 = n * n / 4 * 3;
            int pred4 = n * n;
            int k = 1;
            i = 0;
            j = static_cast<int>(zxc / 2);
            arr_1[i][j] = 1;
            k++;
            // Заполнение магического первого маленького квадрата
            while (k < pred1 + 1)
            {
                if (i - 1 > -1 && j - 1 > -1 && arr_1[i - 1][j - 1] == 0)
                {
                    arr_1[i - 1][j - 1] = k;
                    i--;
                    j--;
                }
                else if (i - 1 > -1 && j - 1 > -1 && arr_1[i - 1][j - 1] != 0 && i + 1 < zxc)
                {
                    arr_1[i + 1][j] = k;
                    i++;
                }
                else if (i - 1 < 0 && j - 1 >= 0)
                {
                    arr_1[zxc - 1][j - 1] = k;
                    i = zxc - 1;
                    j--;
                }
                else if (i - 1 >= 0 && j - 1 < 0)
                {
                    arr_1[i - 1][zxc - 1] = k;
                    i--;
                    j = zxc - 1;
                }
                else if (i - 1 < 0 && j - 1 < 0 && arr_1[zxc - 1][zxc - 1] != 0 && i + 1 < zxc)
                {
                    arr_1[i + 1][j] = k;
                    i++;
                }
                k++;
            }
            i = 0;
            j = static_cast<int>(zxc / 2);
            arr_4[i][j] = k;
            k++;
            // Заполнение магического четвёртого маленького квадрата
            while (k < pred2 + 1)
            {
                if (i - 1 > -1 && j - 1 >= 0 && arr_4[i - 1][j - 1] == 0)
                {
                    arr_4[i - 1][j - 1] = k;
                    i--;
                    j--;
                }
                else if (i - 1 >= 0 && j - 1 >= 0 && arr_4[i - 1][j - 1] != 0 && i + 1 < zxc)
                {
                    arr_4[i + 1][j] = k;
                    i++;
                }
                else if (i - 1 < 0 && j - 1 >= 0)
                {
                    arr_4[zxc - 1][j - 1] = k;
                    i = zxc - 1;
                    j--;
                }
                else if (i - 1 >= 0 && j - 1 < 0)
                {
                    arr_4[i - 1][zxc - 1] = k;
                    i--;
                    j = zxc - 1;
                }
                else if (i - 1 < 0 && j - 1 < 0 && arr_4[zxc - 1][zxc - 1] != 0 && i + 1 < zxc)
                {
                    arr_4[i + 1][j] = k;
                    i++;
                }
                k++;
            }
            i = 0;
            j = static_cast<int>(zxc / 2);
            arr_2[i][j] = k;
            k++;
            // Заполнение магического второго маленького квадрата
            while (k < pred3 + 1)
            {
                if (i - 1 >= 0 && j - 1 >= 0 && arr_2[i - 1][j - 1] == 0)
                {
                    arr_2[i - 1][j - 1] = k;
                    i--;
                    j--;
                }
                else if (i - 1 >= 0 && j - 1 >= 0 && arr_2[i - 1][j - 1] != 0 && i + 1 < zxc)
                {
                    arr_2[i + 1][j] = k;
                    i++;
                }
                else if (i - 1 < 0 && j - 1 >= 0)
                {
                    arr_2[zxc - 1][j - 1] = k;
                    i = zxc - 1;
                    j--;
                }
                else if (i - 1 >= 0 && j - 1 < 0)
                {
                    arr_2[i - 1][zxc - 1] = k;
                    i--;
                    j = zxc - 1;
                }
                else if (i - 1 < 0 && j - 1 < 0 && arr_2[zxc - 1][zxc - 1] != 0 && i + 1 < zxc)
                {
                    arr_2[i + 1][j] = k;
                    i++;
                }
                k++;
            }
            i = 0;
            j = static_cast<int>(zxc / 2);
            arr_3[i][j] = k;
            k++;
            // Заполнение магического третьего маленького квадрата
            while (k < pred4 + 1)
            {
                if (i - 1 >= 0 && j - 1 >= 0 && arr_3[i - 1][j - 1] == 0)
                {
                    arr_3[i - 1][j - 1] = k;
                    i--;
                    j--;
                }
                else if (i - 1 >= 0 && j - 1 >= 0 && arr_3[i - 1][j - 1] != 0 && i + 1 < zxc)
                {
                    arr_3[i + 1][j] = k;
                    i++;
                }
                else if (i - 1 < 0 && j - 1 >= 0)
                {
                    arr_3[zxc - 1][j - 1] = k;
                    i = zxc - 1;
                    j--;
                }
                else if (i - 1 >= 0 && j - 1 < 0)
                {
                    arr_3[i - 1][zxc - 1] = k;
                    i--;
                    j = zxc - 1;
                }
                else if (i - 1 < 0 && j - 1 < 0 && arr_3[zxc - 1][zxc - 1] != 0 && i + 1 < zxc)
                {
                    arr_3[i + 1][j] = k;
                    i++;
                }
                k++;
            }
            // Меняем местами два крайних слева числа
            gang = arr_1[0][0];
            arr_1[0][0] = arr_3[0][0];
            arr_3[0][0] = gang;
            gang = arr_1[zxc - 1][0];
            arr_1[zxc - 1][0] = arr_3[zxc - 1][0];
            arr_3[zxc - 1][0] = gang;
            y = 1; // Отсчёт со второй строки
            // Замена на втором столбике
            while (y < zxc - 1)
            {
                gang = arr_1[y][1];
                arr_1[y][1] = arr_3[y][1];
                arr_3[y][1] = gang;
                y++;
            }
            k = (n - 2) / 4 - 1; // Высчитывание, сколько столбиков сдвинется
            // Сдвигание столбиков
            if (k > 0)
            {
                while (k > 0)
                {
                    for (int i = 0; i < zxc; ++i)
                    {
                        gang = arr_1[i][zxc - k];
                        arr_1[i][zxc - k] = arr_3[i][zxc - k];
                        arr_3[i][zxc - k] = gang;

                        gang = arr_2[i][k - 1];
                        arr_2[i][k - 1] = arr_4[i][k - 1];
                        arr_4[i][k - 1] = gang;
                    }
                    k--;
                }
            }
            // Из маленьких четырёх квадратов собирается магический квадрат
            for (int i = 0; i < zxc; i++)
            {
                for (int j = 0; j < zxc; j++)
                {
                    ms[i][j] = arr_1[i][j];
                    ms[i][j + zxc] = arr_2[i][j];
                    ms[i + zxc][j] = arr_3[i][j];
                    ms[i + zxc][j + zxc] = arr_4[i][j];
                }
            }
            for (long long int i = 0; i < zxc; i++)
            {
                free(arr_1[i]);
            }
            free(arr_1);
            for (long long int i = 0; i < zxc; i++)
            {
                free(arr_2[i]);
            }
            free(arr_2);
            for (long long int i = 0; i < zxc; i++)
            {
                free(arr_3[i]);
            }
            free(arr_3);
            for (long long int i = 0; i < zxc; i++)
            {
                free(arr_4[i]);
            }
            free(arr_4);
        }
        // Вывод магического квадрата
        if (n > 2)
        {
            cout << "Магический квадрат:" << endl;
            for (int i = 0; i < n; i++)
            {
                for (int j = 0; j < n; j++)
                {
                    if (n < 100)
                    {
                        cout << ms[i][j] << " ";
                    }
                    else
                    {
                        cout << ms[i][j] << " ";
                    }
                }
                cout << endl;
            }
        }
        for (long long int i = 0; i < n; i++) {
            free(ms[i]);
        }
        free(ms);
        cout << "Желаете продолжить,если да - введите 1 , иначе - введите 2" << endl;
        cin >> q;
        while (q != 1 && q != 2)
        {
            cout << "Введите 1 или 2: ";
            cin >> q;
        }
    }
}