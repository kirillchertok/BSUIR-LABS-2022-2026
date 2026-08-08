#include <iostream>
using namespace std;
int n;
void QS(int list[], int left, int right)
{
    int i = left;
    int j = right;
    int mid = list[(left + right) / 2];
    do
    {
        while (list[i] < mid)
        {
            i++;
        }
        while (list[j] > mid)
        {
            j--;
        }
        if (i <= j)
        {
            int temp = list[i];
            list[i] = list[j];
            list[j] = temp;
            i++;
            j--;
        }
    } while (i < j);
    if (left < j)
    {
        QS(list, left, j);
    }
    if (i < right)
    {
        QS(list, i, right);
    }
}
int main()
{

    cout << "Введите количество чисел, которое вы хотите ввести: ";
    cin >> n;
    cout << "Введите " << n << " чисел: ";
    int* list = new int[n]; // создаем
    // динамический массив
    for (int i = 0; i < n; i++)
    {
        cin >> list[i]; // считываем числа в ячейки массива
    }
    QS(list, 0, n - 1);
    cout << "\n\nSorted array \n";
    for (int i = 0; i < n; i++)
    {
        cout << list[i] << " ";
    }
    return 0;
}
