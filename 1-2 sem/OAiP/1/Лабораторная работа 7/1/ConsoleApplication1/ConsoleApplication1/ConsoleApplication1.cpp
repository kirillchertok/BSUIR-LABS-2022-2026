#include <iostream>
using namespace std;
long long binpow(long long a, long long n)
{
    if (n == 0)
    {
        return 1;
    }
    if (n % 2 == 1)
    {
        return binpow(a, n - 1) * a;
    }
    else
    {
        long double b = binpow(a, n / 2);
        return b * b;
    }
}
int main()
{
    string s;
    cin >> s;
    long long len = s.size();
    if (s[0] == '1')
    {
        for (int i = 1; i < len; i++) // O(n)
        {
            if (s[i] == '0')
            {
                s[i] = '1';
                continue;
            }
            if (s[i] == '1')
            {
                s[i] = '0';
                continue;
            }
        }
    }
    long long num = 0;
    for (int i = 1; i < len; i++) // O(n)
    {
        if (s[i] == '1' && len - i - 1 >= 0)
        {
            num += binpow(2, len - i - 1);
        }
    }
    if (s[0] == '1')
    {
        num = -num ;
    }
    cout << num;
}