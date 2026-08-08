#include <iostream>
using namespace std;
long long factorial(long long n)
{
    if (n < 0)
    {
        return 0;
    }
    if (n == 1)
    {
        return 1;
    }
    return n * factorial(n - 1);
}
int main()
{
    int len;
    string s;
    cin >> s;
    len = s.size();
    int size = 1;
    int* arr = new int[size] {};
    for (int i = 0; i < len; i++)
    {
        arr[i] = 1;
        for (int j = i + 1; j < len; j++)
        {
            if (s[i] == s[j])
            {
                arr[i]++;
            }
        }
        size++;
    }
    int size_1 = 1;
    int f = 0;
    int* arr_1 = new int[size_1] {};
    for (int i = 0; i < size; i++)
    {
        arr_1[i] = 0;
        if (arr[i] != 1)
        {
            arr_1[f] = arr[i];
            f++;
            size_1++;
        }
    }
    long long fact = factorial(len);
    int q = 0;
    while (q < size_1 && arr_1[q] != 0)
    {
        fact /= factorial(arr_1[q]);
        q++;
    }
    cout << fact;
    delete[] arr;
    delete[] arr_1;
}