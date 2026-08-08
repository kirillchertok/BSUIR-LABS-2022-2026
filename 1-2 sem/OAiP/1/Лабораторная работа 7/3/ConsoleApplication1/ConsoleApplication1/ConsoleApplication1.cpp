#include <iostream>
#include <string>
using namespace std;
void deleteminus(string &s)
{
    reverse(s.begin(), s.end());
    s.replace(s.size() - 1, 1, "\0");
    reverse(s.begin(), s.end());
}
int translate(string s, int system)
{
    int num = 0;
    for (int i = 0; i < s.size(); i++) // O(n)
    {
        num += (s[i] - '0') * pow(system, i);
    }
    return num;
}
void sumnum(string s, string s1, string &s2 , int system)
{
        reverse(s1.begin(), s1.end());
        reverse(s.begin(), s.end());
        if (s.size() < s1.size())
        {
            while (s.size() != s1.size())
            {
                s.push_back('0');
            }
        }
        if (s1.size() < s.size())
        {
            while (s.size() != s1.size())
            {
                s1.push_back('0');
            }
        }
        int a;
        int b;
        int c;
        int d;
        for (int i = 0; i < s.size(); i++) // O(n)
        {
            a = s[i] - '0';
            b = s1[i] - '0';
            c = s2[i] - '0';
            d = a + b + c;
            if (d == 0)
            {
                s2[i] = '0';
                if (i < s.size() - 1)
                {
                    s2.push_back('0');
                }
                continue;
            }
            if (d / system > 0)
            {
                s2[i] = d % system + '0';
                s2.push_back('0');
                s2[i + 1] = '1';
                continue;
            }
            if (d / system == 0)
            {
                s2[i] = d % system + '0';
                if (i < s.size() - 1)
                {
                    s2.push_back('0');
                }
                continue;
            }
        }
        reverse(s2.begin(), s2.end());
}
void subtractionnum(string s, string s1, string& s2, int system)
{
    reverse(s1.begin(), s1.end());
    reverse(s.begin(), s.end());
    int num1 = translate(s, system);
    int num2 = translate(s1, system);
    if (num1 < num2)
    {
        string zxc;
        zxc = s;
        s = s1;
        s1 = zxc;
    }
    if (s.size() < s1.size())
    {
        while (s.size() != s1.size())
        {
            s.push_back('0');
        }
    }
    if (s1.size() < s.size())
    {
        while (s.size() != s1.size())
        {
            s1.push_back('0');
        }
    }
    int a;
    int b;
    int d;
    bool flag = false;
    int len = s.size();
    for (int i = 0; i < len; i++) // O(n)
    {
        a = s[i] - '0';
        b = s1[i] - '0';
        if (a > b)
        {
            d = a - b;
        }
        if (a < b)
        {
            d = -(b - a);
        }
        if (a == b)
        {
            d = 0;
        }
        if (d < 0)
        {
            if (flag == false)
            {
                s2[i] = (system + d) + '0';
                if (i < s.size() - 1)
                {
                    s2.push_back('0');
                }
            }
            if (flag == true)
            {
                s2[i] = (system + d - 1) + '0';
                if (i < s.size() - 1)
                {
                    s2.push_back('0');
                }
            }
        }
        if (d >= 0)
        {
            if (flag == false)
            {
                s2[i] = d + '0';
                if (i < s.size() - 1)
                {
                    s2.push_back('0');
                }
            }
            if (flag == true)
            {
                if (d == 0)
                {
                    s2[i] = (system - 1) + '0';
                }
                if (d != 0)
                {
                    s2[i] = (d - 1) + '0';
                }
                if (i < s.size() - 1)
                {
                    s2.push_back('0');
                }
            }
        }
        if (a == b)
        {
            if (flag)
            {
                flag = true;
            }
            if (!flag)
            {
                flag = false;
            }
        }
        if (a > b)
        {
            flag = false;
        }
        if (a < b)
        {
            flag = true;
        }
    }
    if (num2 > num1)
    {
        s2.push_back('-');
    }
    reverse(s2.begin(), s2.end());
    if (s2.size() > 1)
    {
        int i;
        if (s2[0] == '-')
        {
            i = 1;
        }
        if (s2[0] != '-')
        {
            i = 0;
        }
        while (s2[i] == '0')
        {
            s2.erase(i, 1);
        }
    }
}
int aplhab(string s,int i , int a)
{
    if (s[i] == 'A')
    {
        a = 10;
    }
    if (s[i] == 'B')
    {
        a = 11;
    }
    if (s[i] == 'C')
    {
        a = 12;
    }
    if (s[i] == 'D')
    {
        a = 13;
    }
    if (s[i] == 'E')
    {
        a = 14;
    }
    if (s[i] == 'F')
    {
        a = 15;
    }
    if (s[i] == 'G')
    {
        a = 16;
    }
    if (s[i] == 'H')
    {
        a = 17;
    }
    if (s[i] == 'I')
    {
        a = 18;
    }
    if (s[i] == 'J')
    {
        a = 19;
    }
    if (s[i] == 'K')
    {
        a = 20;
    }
    if (s[i] == 'L')
    {
        a = 21;
    }
    if (s[i] == 'M')
    {
        a = 22;
    }
    if (s[i] == 'N')
    {
        a = 23;
    }
    if (s[i] == '0')
    {
        a = 24;
    }
    if (s[i] == 'P')
    {
        a = 25;
    }
    if (s[i] == 'Q')
    {
        a = 26;
    }
    if (s[i] == 'R')
    {
        a = 27;
    }
    if (s[i] == 'S')
    {
        a = 28;
    }
    if (s[i] == 'T')
    {
        a = 29;
    }
    if (s[i] == 'U')
    {
        a = 30;
    }
    if (s[i] == 'V')
    {
        a = 31;
    }
    if (s[i] == 'W')
    {
        a = 32;
    }
    if (s[i] == 'X')
    {
        a = 33;
    }
    if (s[i] == 'Y')
    {
        a = 34;
    }
    if (s[i] == 'Z')
    {
        a = 35;
    }
    return a;
}
char alphabet(string s, int i, int a)
{
    if (a == 10)
    {
        s[i] = 'A';
    }
    if (a == 11)
    {
        s[i] = 'B';
    }
    if (a == 12)
    {
        s[i] = 'C';
    }
    if (a == 13)
    {
        s[i] = 'D';
    }
    if (a == 14)
    {
        s[i] = 'E';
    }
    if (a == 15)
    {
        s[i] = 'F';
    }
    if (a == 16)
    {
        s[i] = 'G';
    }
    if (a == 17)
    {
        s[i] = 'H';
    }
    if (a == 18)
    {
        s[i] = 'I';
    }
    if (a == 19)
    {
        s[i] = 'J';
    }
    if (a == 20)
    {
        s[i] = 'K';
    }
    if (a == 21)
    {
        s[i] = 'L';
    }
    if (a == 22)
    {
        s[i] = 'M';
    }
    if (a == 23)
    {
        s[i] = 'N';
    }
    if (a == 24)
    {
        s[i] = 'O';
    }
    if (a == 25)
    {
        s[i] = 'P';
    }
    if (a == 26)
    {
        s[i] = 'Q';
    }
    if (a == 27)
    {
        s[i] = 'R';
    }
    if (a == 28)
    {
        s[i] = 'S';
    }
    if (a == 29)
    {
        s[i] = 'T';
    }
    if (a == 30)
    {
        s[i] = 'U';
    }
    if (a == 31)
    {
        s[i] = 'V';
    }
    if (a == 32)
    {
        s[i] = 'W';
    }
    if (a == 33)
    {
        s[i] = 'X';
    }
    if (a == 34)
    {
        s[i] = 'Y';
    }
    if (a == 35)
    {
        s[i] = 'Z';
    }
    return s[i];
}
void sumalph(string s,string s1,string &s2,int system)
{
    reverse(s1.begin(), s1.end());
    reverse(s.begin(), s.end());
    if (s.size() < s1.size())
    {
        while (s.size() != s1.size())
        {
            s.push_back('0');
        }
    }
    if (s1.size() < s.size())
    {
        while (s.size() != s1.size())
        {
            s1.push_back('0');
        }
    }
    int a = 0;
    int b = 0;
    int c = 0;
    int d = 0;
    int zxc = 0;
    for (int i = 0; i < s.size(); i++) // O(n)
    {
        if (s[i] >= 48 && s[i] <= 57)
        {
            a = s[i] - '0';
        }
        else
        {
            a = aplhab(s, i, a);
        }
        if (s1[i] >= 48 && s1[i] <= 57)
        {
            b = s1[i] - '0';
        }
        else
        {
            b = aplhab(s1, i, b);
        }
        c = s2[i] - '0';
        d = c + a + b;
        if (d == 0)
        {
            s2[i] = '0';
            if (i < s.size() - 1)
            {
                s2.push_back('0');
            }
        }
        if (d >= system)
        {
            zxc = d - system;
            if (zxc < 10)
            {
                s2[i] = zxc + '0';
            }
            else
            {
                s2[i] = alphabet(s2, i, zxc);
            }
            s2.push_back('0');
            s2[i + 1] = '1';
        }
        if (d < system)
        {
            if (d < 10)
            {
                s2[i] = d + '0';
            }
            else
            {
                s2[i] = alphabet(s2, i, d);
            }
            if (i < s.size() - 1)
            {
                s2.push_back('0');
            }
        }
    }
    reverse(s2.begin(), s2.end());
}
void subtractionalpha(string s, string s1, string &s2, int system)
{
    bool flag = false;
    if (s.size() < s1.size())
    {
        string zxc;
        zxc = s;
        s = s1;
        s1 = zxc;
        flag = true;
    }
    if (s.size() == s1.size())
    {
        for (int i = 0; i < s.size(); i++)
        {
            int a;
            int b;
            if (s[i] >= 48 && s[i] <= 57)
            {
                a = s[i] - '0';
            }
            else
            {
                a = aplhab(s, i, a);
            }
            if (s1[i] >= 48 && s1[i] <= 57)
            {
                b = s1[i] - '0';
            }
            else
            {
                b = aplhab(s1, i, b);
            }
            if (a > b)
            {
                flag = true;
            }
        }
        if (flag)
        {
            string zxc;
            zxc = s;
            s = s1;
            s1 = zxc;
        }
    }
    reverse(s1.begin(), s1.end());
    reverse(s.begin(), s.end());
    if (s.size() < s1.size())
    {
        while (s.size() != s1.size())
        {
            s.push_back('0');
        }
    }
    if (s1.size() < s.size())
    {
        while (s.size() != s1.size())
        {
            s1.push_back('0');
        }
    }
    int a = 0;
    int b = 0;
    int c = 0;
    int d = 0;
    int zxc = 0;
    bool flag1 = false;
    for (int i = 0; i < s.size(); i++) // O(n)
    {
        if (s[i] >= 48 && s[i] <= 57)
        {
            a = s[i] - '0';
        }
        else
        {
            a = aplhab(s, i, a);
        }
        if (s1[i] >= 48 && s1[i] <= 57)
        {
            b = s1[i] - '0';
        }
        else
        {
            b = aplhab(s1, i, b);
        }
        if (a > b)
        {
            d = a - b;
        }
        if (a < b)
        {
            d = -(b - a);
        }
        if (a == b)
        {
            d = 0;
        }
        if (d < 0)
        {
            if (flag1 == false)
            {
                zxc = system + d;
                if (zxc < 10)
                {
                    s2[i] = zxc + '0';
                }
                else
                {
                    s2[i] = alphabet(s2, i, zxc);
                }
                if (i < s.size() - 1)
                {
                    s2.push_back('0');
                }
            }
            if (flag1 == true)
            {
                zxc = system + d - 1;
                if (zxc < 10)
                {
                    s2[i] = zxc + '0';
                }
                else
                {
                    s2[i] = alphabet(s2, i, zxc);
                }
                if (i < s.size() - 1)
                {
                    s2.push_back('0');
                }
            }
        }
        if (d >= 0)
        {
            if (flag1 == false)
            {
                zxc = d;
                if (zxc < 10)
                {
                    s2[i] = zxc + '0';
                }
                else
                {
                    s2[i] = alphabet(s2, i, zxc);
                }
                if (i < s.size() - 1)
                {
                    s2.push_back('0');
                }
            }
            if (flag1 == true)
            {
                if (d == 0)
                {
                    zxc = system - 1;
                    if (zxc < 10)
                    {
                        s2[i] = zxc + '0';
                    }
                    else
                    {
                        s2[i] = alphabet(s2, i, zxc);
                    }
                }
                if (d != 0)
                {
                    zxc = d - 1;
                    if (zxc < 10)
                    {
                        s2[i] = zxc + '0';
                    }
                    else
                    {
                        s2[i] = alphabet(s2, i, zxc);
                    }
                }
                if (i < s.size() - 1)
                {
                    s2.push_back('0');
                }
            }
        }
        if (a == b)
        {
            if (flag1)
            {
                flag1 = true;
            }
            if (!flag1)
            {
                flag1 = false;
            }
        }
        if (a > b)
        {
            flag1 = false;
        }
        if (a < b)
        {
            flag1 = true;
        }
    }
    if (flag)
    {
        s2.push_back('-');
    }
    reverse(s2.begin(), s2.end());
    if (s2.size() > 1)
    {
        int i;
        if (s2[0] == '-')
        {
            i = 1;
        }
        if (s2[0] != '-')
        {
            i = 0;
        }
        while (s2[i] == '0')
        {
            s2.erase(i, 1);
        }
    }
}
int main()
{
    int system;
    string s;
    string s1;
    string s2 = "0";
    string s2_1 = s2;
    cin >> system;
    cin >> s;
    cin >> s1;
    if (system > 10)
    {
        if (s[0] != '-' && s1[0] != '0')
        {
            sumalph(s, s1, s2, system);
            cout << "Sum = " << s2 << endl;
            subtractionalpha(s, s1, s2_1, system);
            cout << "Subtraction = " << s2_1;
            return 0;
        }
        if (s[0] == '-' && s1[0] == '-')
        {
            deleteminus(s);
            deleteminus(s1);
            sumalph(s, s1, s2, system);
            cout << "Sum = -" << s2 << endl;
            subtractionalpha(s1, s, s2_1, system);
            cout << "Subtraction = " << s2_1;
            return 0;
        }
        if (s[0] == '-' && s1[0] != '-')
        {
            deleteminus(s);
            subtractionalpha(s1, s, s2_1, system);
            cout << "Sum = " << s2_1 << endl;
            sumalph(s, s1, s2, system);
            cout << "Subtraction = -" << s2;
            return 0;
        }
        if (s[0] != '-' && s1[0] == '-')
        {
            deleteminus(s1);
            subtractionalpha(s, s1, s2_1, system);
            cout << "Sum = " << s2_1 << endl;
            sumalph(s, s1, s2, system);
            cout << "Subtraction = " << s2;
            return 0;
        }
    }
    if (system <= 10)
    {
        if (s[0] != '-' && s1[0] != '-')
        {
            sumnum(s, s1, s2, system);
            cout << "Sum = " << s2 << endl;
            subtractionnum(s, s1, s2_1, system);
            cout << "Subtraction = " << s2_1;
            return 0;
        }
        if (s[0] == '-' && s1[0] == '-')
        {
            deleteminus(s);
            deleteminus(s1);
            sumnum(s, s1, s2, system);
            cout << "Sum = -" << s2 << endl;
            subtractionnum(s1, s, s2_1, system);
            cout << "Subtraction = " << s2_1;
            return 0;
        }
        if (s[0] == '-' && s1[0] != '-')
        {
            deleteminus(s);
            subtractionnum(s1, s, s2_1, system);
            cout << "Sum = " << s2_1 << endl;
            sumnum(s, s1, s2, system);
            cout << "Subtraction = -" << s2;
            return 0;
        }
        if (s[0] != '-' && s1[0] == '-')
        {
            deleteminus(s1);
            subtractionnum(s, s1, s2_1, system);
            cout << "Sum = " << s2_1 << endl;
            sumnum(s, s1, s2, system);
            cout << "Subtraction = " << s2;
            return 0;
        }
    }
}
