#include <iostream>
using namespace std;
int main()
{
    long long num;
    cin >> num;
    int n = 1000;
    long long* zxc = new long long[n]{};
    long long lox;
    long long i = 0;
    if (num == 3) 
    {
        cout << "3";
        return 0;
    }
    while (num / 3 > 0) //O(n)
    {
        if (num % 3 != 0)
        {
            lox = num % 3;
            zxc[i] = lox;
            num = num / 3;
        }
        else if (num % 3 == 0)
        {
            zxc[i] = 3;
            num = (num / 3) - 1;
        }
        i++;
        if (num / 3 < 3)
        {
            continue;
        }
    }
    zxc[i] = num;
    for (int j = i; j >= 0; j--) // O(n)
    {
        if (zxc[j] != 0)
        {
            cout << zxc[j];
        }
    }
    delete[] zxc;
}

