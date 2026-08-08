#include <iostream>
using namespace std;
int main()
{
    int len;
    int start;
    int count = 1;
    string s;
    string s1;
    cin >> s;
    len = s.size();
    start = 0;
    s1 = s;
    int j = 0;
    for (int i = len - 1; i >= 0; i--)
    {
        s1[j] = s[i];
        j++;
    }
    if (s != s1)
    {
        cout << len;
        return 0;
    }
    for (int i = 1; i <= len; i++)
    {
        if (s[0] == s[i])
        {
            count++;
        }
    }
    if (count == len)
    {
        cout << -1 << endl;
        return 0;
    }
    if (s.size() % 2 == 1)
    {
        len = s.size() - 1;
        int zxc = s.size() / 2;
        int count_1 = 0;
        while (len > zxc && zxc > start)
        {
            if (s[start] == s[len])
            {
                count_1++;
            }
            len--;
            start++;
        }
        if (count_1 == zxc)
        {
            cout << s.size() - 1 ;
        }
    }
    if (s.size() % 2 == 0)
    {
        len = s.size() - 1;
        start = 0;
        int count_2 = 0;
        while (len > start)
        {
            if (s[start] == s[len])
            {
                count_2++;
            }
            len--;
            start++;
        }
        if (count_2 == s.size() / 2)
        {
            cout << s.size() - 1;
        }
    }
}
