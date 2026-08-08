#include <iostream>
#include <string>
using namespace std;
int main()
{
    int n = 1;
    while (n == 1)
    {
        string s;
        cin >> s;
        int len = s.size();
        if (len == 1)
        {
            if (s[0] == '0')
            {
                s[0] = '\0';
            }
            if (s[0] == '1')
            {
                s.replace(0, 1, "I");
            }
            if (s[0] == '2')
            {
                s.replace(0, 1, "II");
            }
            if (s[0] == '3')
            {
                s.replace(0, 1, "III");
            }
            if (s[0] == '4')
            {
                s.replace(0, 1, "IV");
            }
            if (s[0] == '5')
            {
                s.replace(0, 1, "V");
            }
            if (s[0] == '6')
            {
                s.replace(0, 1, "VI");
            }
            if (s[0] == '7')
            {
                s.replace(0, 1, "VII");
            }
            if (s[0] == '8')
            {
                s.replace(0, 1, "VIII");
            }
            if (s[0] == '9')
            {
                s.replace(0, 1, "IX");
            }
        }
        if (len == 2)
        {
            if (s[1] == '0')
            {
                s[1] = '\0';
            }
            if (s[1] == '1')
            {
                s.replace(1, 1, "I");
            }
            if (s[1] == '2')
            {
                s.replace(1, 1, "II");
            }
            if (s[1] == '3')
            {
                s.replace(1, 1, "III");
            }
            if (s[1] == '4')
            {
                s.replace(1, 1, "IV");
            }
            if (s[1] == '5')
            {
                s.replace(1, 1, "V");
            }
            if (s[1] == '6')
            {
                s.replace(1, 1, "VI");
            }
            if (s[1] == '7')
            {
                s.replace(1, 1, "VII");
            }
            if (s[1] == '8')
            {
                s.replace(1, 1, "VIII");
            }
            if (s[1] == '9')
            {
                s.replace(1, 1, "IX");
            }
            if (s[0] == '1')
            {
                s.replace(0, 1, "X");
            }
            if (s[0] == '2')
            {
                s.replace(0, 1, "XX");
            }
            if (s[0] == '3')
            {
                s.replace(0, 1, "XXX");
            }
            if (s[0] == '4')
            {
                s.replace(0, 1, "XL");
            }
            if (s[0] == '5')
            {
                s.replace(0, 1, "L");
            }
            if (s[0] == '6')
            {
                s.replace(0, 1, "LX");
            }
            if (s[0] == '7')
            {
                s.replace(0, 1, "LXX");
            }
            if (s[0] == '8')
            {
                s.replace(0, 1, "LXXX");
            }
            if (s[0] == '9')
            {
                s.replace(0, 1, "XC");
            }
        }
        int k = 0;
        if (len == 3)
        {
            if (s[2] == '0')
            {
                s[2] = '\0';
                k++;
            }
            if (s[2] == '1')
            {
                s.replace(2, 1, "I");
            }
            if (s[2] == '2')
            {
                s.replace(2, 1, "II");
            }
            if (s[2] == '3')
            {
                s.replace(2, 1, "III");
            }
            if (s[2] == '4')
            {
                s.replace(2, 1, "IV");
            }
            if (s[2] == '5')
            {
                s.replace(2, 1, "V");
            }
            if (s[2] == '6')
            {
                s.replace(2, 1, "VI");
            }
            if (s[2] == '7')
            {
                s.replace(2, 1, "VII");
            }
            if (s[2] == '8')
            {
                s.replace(2, 1, "VIII");
            }
            if (s[2] == '9')
            {
                s.replace(2, 1, "IX");
            }
            if (s[1] == '0')
            {
                if (k == 1)
                {
                    s[1] = '\0';
                    k++;
                }
                else
                {
                    s.erase(s.find('0'), 1);
                }
            }
            if (s[1] == '1')
            {
                s.replace(1, 1, "X");
            }
            if (s[1] == '2')
            {
                s.replace(1, 1, "XX");
            }
            if (s[1] == '3')
            {
                s.replace(1, 1, "XXX");
            }
            if (s[1] == '4')
            {
                s.replace(1, 1, "XL");
            }
            if (s[1] == '5')
            {
                s.replace(1, 1, "L");
            }
            if (s[1] == '6')
            {
                s.replace(1, 1, "LX");
            }
            if (s[1] == '7')
            {
                s.replace(1, 1, "LXX");
            }
            if (s[1] == '8')
            {
                s.replace(1, 1, "LXXX");
            }
            if (s[1] == '9')
            {
                s.replace(1, 1, "XC");
            }
            if (s[0] == '1')
            {
                s.replace(0, 1, "C");
            }
            if (s[0] == '2')
            {
                s.replace(0, 1, "CC");
            }
            if (s[0] == '3')
            {
                s.replace(0, 1, "CCC");
            }
            if (s[0] == '4')
            {
                s.replace(0, 1, "CD");
            }
            if (s[0] == '5')
            {
                s.replace(0, 1, "D");
            }
            if (s[0] == '6')
            {
                s.replace(0, 1, "DC");
            }
            if (s[0] == '7')
            {
                s.replace(0, 1, "DCC");
            }
            if (s[0] == '8')
            {
                s.replace(0, 1, "DCCC");
            }
            if (s[0] == '9')
            {
                s.replace(0, 1, "CM");
            }
        }
        int f = 0;
        if (len == 4)
        {
            if (s[3] == '0')
            {
                s[3] = '\0';
                f++;
            }
            if (s[3] == '1')
            {
                s.replace(3, 1, "I");
            }
            if (s[3] == '2')
            {
                s.replace(3, 1, "II");
            }
            if (s[3] == '3')
            {
                s.replace(3, 1, "III");
            }
            if (s[3] == '4')
            {
                s.replace(3, 1, "IV");
            }
            if (s[3] == '5')
            {
                s.replace(3, 1, "V");
            }
            if (s[3] == '6')
            {
                s.replace(3, 1, "VI");
            }
            if (s[3] == '7')
            {
                s.replace(3, 1, "VII");
            }
            if (s[3] == '8')
            {
                s.replace(3, 1, "VIII");
            }
            if (s[3] == '9')
            {
                s.replace(3, 1, "IX");
            }
            if (s[2] == '0')
            {
                if (f == 1)
                {
                    s[2] = '\0';
                    f++;
                }
                else
                {
                    s.erase(s.find('0'), 1);
                }
            }
            if (s[2] == '1')
            {
                s.replace(2, 1, "X");
            }
            if (s[2] == '2')
            {
                s.replace(2, 1, "XX");
            }
            if (s[2] == '3')
            {
                s.replace(2, 1, "XXX");
            }
            if (s[2] == '4')
            {
                s.replace(2, 1, "XL");
            }
            if (s[2] == '5')
            {
                s.replace(2, 1, "L");
            }
            if (s[2] == '6')
            {
                s.replace(2, 1, "LX");
            }
            if (s[2] == '7')
            {
                s.replace(2, 1, "LXX");
            }
            if (s[2] == '8')
            {
                s.replace(2, 1, "LXXX");
            }
            if (s[2] == '9')
            {
                s.replace(2, 1, "XC");
            }
            if (s[1] == '0')
            {
                if (f == 2)
                {
                    s[1] = '\0';
                    f++;
                }
                else
                {
                    s.erase(s.find('0'), 1);
                }
            }
            if (s[1] == '1')
            {
                s.replace(1, 1, "C");
            }
            if (s[1] == '2')
            {
                s.replace(1, 1, "CC");
            }
            if (s[1] == '3')
            {
                s.replace(1, 1, "CCC");
            }
            if (s[1] == '4')
            {
                s.replace(1, 1, "CD");
            }
            if (s[1] == '5')
            {
                s.replace(1, 1, "D");
            }
            if (s[1] == '6')
            {
                s.replace(1, 1, "DC");
            }
            if (s[1] == '7')
            {
                s.replace(1, 1, "DCC");
            }
            if (s[1] == '8')
            {
                s.replace(1, 1, "DCCC");
            }
            if (s[1] == '9')
            {
                s.replace(1, 1, "CM");
            }
            if (s[0] == '1')
            {
                s.replace(0, 1, "M");
            }
            if (s[0] == '2')
            {
                s.replace(0, 1, "MM");
            }
            if (s[0] == '3')
            {
                s.replace(0, 1, "MMM");
            }
            if (s[0] == '4')
            {
                s.replace(0, 1, "CD");
            }
            if (s[0] == '5')
            {
                s.replace(0, 1, "D");
            }
            if (s[0] == '6')
            {
                s.replace(0, 1, "DC");
            }
            if (s[0] == '7')
            {
                s.replace(0, 1, "DCC");
            }
            if (s[0] == '8')
            {
                s.replace(0, 1, "DCCC");
            }
            if (s[0] == '9')
            {
                s.replace(0, 1, "CM");
            }
        }
        cout << s << endl;
        cin >> n;
    }
}
