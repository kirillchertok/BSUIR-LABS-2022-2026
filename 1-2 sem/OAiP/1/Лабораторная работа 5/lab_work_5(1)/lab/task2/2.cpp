#include <iostream>
#include <Windows.h>
using namespace std;
int contextmenu(int);
int main()
{
	setlocale(LC_ALL, "Rus");
    int zxc;
    cout << "Желаете начать ? Если да , введите 1 , иначе введите 2" << endl;;
    cin >> zxc;
    while (zxc == 1)
    {
        contextmenu(2);
        HINSTANCE load;
        load = LoadLibrary(L"DynamicLib.dll");
        typedef double(*function) (int*, int, int);
        function Solve;
        Solve = (function)GetProcAddress(load, "Solve");
        int size;
        cout << "Введите колличество элементов массива Х" << endl;
        cin >> size;
        cout << "Заполните массив" << endl;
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
            int start_2 = ceil(size / 2) + 1;
            int end_2 = size - 1;
            cout << Solve(a, start_1, end_1) * Solve(a, start_2, end_2);
        }
        delete[] a;
        FreeLibrary(load);
        cout << "Желаете переввести значения ? Если да , введите 1 , иначе введите 2" << endl;;
        cin >> zxc;
    }
}