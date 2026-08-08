#include <iostream>
using namespace std;
double Solve(int* arr, int start, int end)
{
    if (end == start) {
        return static_cast<double>(arr[end]) / (1 + end);
    }
    return static_cast<double>(arr[end]) / (1 + end) * Solve(arr, start, end - 1);
}
int main()
{
    setlocale(LC_ALL, "Rus");
        int size;
        cout << "Введите колличество элементов массива Х" << endl;
        cin >> size;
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
    }


