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
    int count = 0;
    string s;
    cin >> s;
    len = s.size();
    int arr[14]{};
    char arr_2[14]{};
    for (int i = 0; i < 14; i++)
    {
        arr[i] = 1;
    }
    int yo = 10000;
    for (int i = 0; i < len; i++)
    {
        for (int j = i + 1; j < len; j++)
        {
            if (s[i] == s[j])
            {
                arr[i]++;
                s[j] = yo;
                yo++;
            }
        }
    }
    int f = 0;
    int arr_1[14]{};
    for (int i = 0; i < 14; i++)
    {
        if (arr[i] != 1)
        {
            arr_1[f] = arr[i];
            f++;
        }
    }
    long long fact = factorial(len);
    int q = 0;
    while (q < 14)
    {
        if (arr_1[q] != 0)
        {
            fact /= factorial(arr_1[q]);
        }
        q++;
    }
    cout << fact;
}
