#include <iostream>
using namespace std;
unsigned long long solve(unsigned long long x, unsigned long long y, unsigned long long n)
{
    if (!y)
    {
        return 1;
    }
    if (y % 2 == 1)
    {
        return (x * solve((x * x) % n, y / 2, n)) % n;
    }
    return solve((x * x) % n, y / 2, n);
}
int main()
{
    int t;
    string s1;
    string s2;
    long long L;
    int m;
    int len1;
    int len2;
    int len;
    cin >> t;
    for (int i = 1; i <= t; i++)
    {
        cin >> L >> m;
        cin >> s1;
        cin >> s2;
        len1 = s1.size();
        len2 = s2.size();
        len = len1 + len2;
        if (len1 > L && len2 > L)
        {
            cout << 0 % m << endl;
        }
        if (len <= L)
        {
            int flex;
            flex = L - len;
            if (s1 != s2)
            {
                cout << (solve(26, flex, m) * 2) % m << endl;
            }
            if (s1 == s2)
            {
                cout << solve(26, flex, m) % m << endl;
            }
        }
        if (len > L)
        {
            int zxc;
            int count = 0;
            zxc = len - L;
            if (zxc > len1 || zxc > len2)
            {
                cout << 0 % m << endl;
            }
            else if (s1.substr(len1 - zxc, zxc - 1) != s2.substr(0, zxc - 1))
            {
                cout << 0 % m << endl;
            }
            else if (s1.substr(len1 - zxc, zxc - 1) == s2.substr(0, zxc - 1))
            {
                if (s1.substr(0, zxc - 1) == s2.substr(len1 - zxc, zxc - 1))
                {
                    cout << 2 % m << endl;
                }
                else
                {
                    cout << 1 % m << endl;
                }
            }
            else
            {
                cout << 0 % m << endl;
            }
        }
    }
}
