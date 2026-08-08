#include <iostream>
using namespace std;
int main()
{
    setlocale(LC_ALL, "Rus");
    const int k=10 ;
    int n = 1;
    int b = 0;
    cout << "Лабораторная работа 4 . Задание 1 . Вариант 15 . Выполнил : Черток Кирилл Сергеевич" << endl;
    cout << "Ввести статический одномерный массив из k(10) чисел . Затем удалить из массива повторяющиеся элементы" << endl;
    cout << "=====================================================================================================" << endl;
    int arr[k]{};
    while (n == 1) {
        cout << "Заполните массив 10-ю числами " << endl;
        for (int i = 0; i < k; i++)
        {
            while (!(cin >> arr[i]))
            {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Ошибка ввода" << endl;
                cout << "Введите член(ы) массива правильно" << endl;
            }
        }
        cout << "До удаления" << endl;
        for (int i = 0; i < k; i++)
        {
            cout << arr[i] << " ";
        }
        cout << endl;
        int arr_1[k]{};
        cout << "После удаления" << endl;
        for (int i = 0; i < k; i++) {
            int n = 0;
            for (int j = 0; j < k; j++) 
            {
                if (arr[i] != arr[j]) 
                {
                    n++;
                }
            }
            if (n == k - 1)
            {
                cout << arr[i] << " ";
            }
        }
        cout << endl;
        cout << "Желаете продолжить ? Если да , введите 1. Иначе , введите 2" << endl;
        cin >> n;
        while (n != 1 && n != 2)
        {
            cout << "Введите 1 или 2: ";
            cin >> n;
        }
    }
}

