#include <iostream>
using namespace std;
int main()
{
    setlocale(LC_ALL, "Rus");
    cout << "Лабораторная работа 4 . Задание 3 . Вариант 15 . Выполнил : Черток Кирилл Сергеевич" << endl;
    cout << "Динамически выделить память для массива" << endl;
    cout << "Дана действительная матрица квадратная матрица N порядка" << endl;
    cout << "Найти наименьшее и наибольшее из значений элементов , расположеннных в заштризованной части матрицы" << endl;
    cout << "===================================================================================================" << endl;
    int a;
    int b;
    int max = -2147483647;
    int min = 2147483647;
    int q = 1;
    while (q == 1)
    {
        cout << "Введите колличество строк(порядок)" << endl;
        //cin >> a;
        while (!(cin >> a))
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Ошибка ввода" << endl;
            cout << "Введите член(ы) массива правильно" << endl;
        }
        while (a <= 0)
        {
            cout << "Ошибка ввода" << endl;
            while (!(cin >> a))
            {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Ошибка ввода" << endl;
                cout << "Введите член(ы) массива правильно" << endl;
            }
        }
        //cout << "Введите колличество столбцов РАВНОЕ КОЛЛИЧЕСТВУ СТРОК" << endl;
        //cin >> b;
        b = a;
        int** arr = new int* [a];
        for (int i = 0; i < a; i++)
        {
            arr[i] = new int[b];
        }
        cout << "Заполните массив " << endl;
        for (int i = 0; i < a; i++)
        {
            for (int j = 0; j < b; j++) {

                while (!(cin >> arr[i][j]))
                {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cout << "Ошибка ввода" << endl;
                    cout << "Введите член(ы) массива правильно" << endl;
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
        for (int j = b - 1; j >= b / 2; j--)
        {
            for (int i = a - 1; i > a - 1 - j; i--)
            {
                if (arr[i][j] > max)
                {
                    max = arr[i][j];
                }
            }
        }
        for (int j = (b / 2) - 1; j >= 0; j--) 
        {
            for (int i = a - 1; i >= j + 1; i--) 
            {
                if (arr[i][j] > max)
                {
                    max = arr[i][j];
                }
            }
        }
        cout << "Максимальное число = " << max << endl;
        for (int j = b - 1; j >= b / 2; j--) 
        {
            for (int i = a - 1; i > a- 1 - j; i--)
            {
                if (arr[i][j] < min)
                {
                    min = arr[i][j];
                }
            }
        }
        for (int j = (b / 2) - 1; j >= 0; j--)
        {
            for (int i = a - 1; i >= j + 1; i--) 
            {
                if (arr[i][j] < min)
                {
                    min = arr[i][j];
                }
            }
        }
        cout << "Минимальное число = " << min << endl;;
        for (int i = 0; i < a; i++)
        {
            delete[] arr[i];
        }
        delete[] arr;
        cout << "Желаете продолжить,если да - введите 1 , иначе - введите 2" << endl;
        cin >> q;
        while (q != 1 && q != 2)
        {
            cout << "Введите 1 или 2: ";
            cin >> q;
        }
    }
}

