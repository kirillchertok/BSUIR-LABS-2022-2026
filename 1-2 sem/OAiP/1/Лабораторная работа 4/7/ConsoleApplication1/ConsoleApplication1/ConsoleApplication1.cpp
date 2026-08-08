#include <iostream>
using namespace std;
int main()
{
    int max = -2147483647;
    int min = 2147483647;
    int ind_min = 0;
    int ind_max = 0;
    int a = 0;
    int b = 0;
    int arr[100];
    while (cin >> arr[b]) {
        b++;
    }
    for (int i = 0; i < b; i++)
    {
        if (arr[i] > max)
        {
            max = arr[i];
            ind_max = i;
        }
    }
    for (int i = 0; i < b; i++)
    {
        if (arr[i] < min)
        {
            min = arr[i];
            ind_min = i;
        }
    }
    if (ind_min < ind_max)
    {
        for (int i = ind_min; i < ind_max; i++)
        {
            arr[i] = 0;
        }
    }
    if (ind_min > ind_max)
    {
        for (int i = ind_max; i < ind_min; i++)
        {
            arr[i] = 0;
        }
    }
    for (int i = 0; i < b; i++)
    {
        if (arr[i] = 0)
        {
            a++;
        }
    }
    for (int i = 0; i < b; i++)
    {
        if (a > b)
        {
            if (arr[i] != 0)
            {
                cout << arr[i] << " ";
            }
        }
        else if (a < b)
        {
            cout << arr[i] << " ";
        }
    }
}