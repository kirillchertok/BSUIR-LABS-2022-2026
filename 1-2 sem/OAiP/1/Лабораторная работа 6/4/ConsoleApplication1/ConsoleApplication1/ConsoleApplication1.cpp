#include <iostream>
#include<string>
using namespace std;
int main()
{
    long long len;
    long long count = 1;
    string s;
    while (getline(cin, s))
    {
        len = s.size();
        for (long long i = 0; i < len ; i++)
        {
            if (s[i] == 'c')
            {
                if (s[i + 1] == 'e' || s[i + 1] == 'i' || s[i + 1] == 'y' || s[i + 1] == 'I' || s[i + 1] == 'E' || s[i + 1] == 'Y')
                {
                    s.replace(i, 1, "s");
                }
                else
                {
                    s.replace(i, 1, "k");
                }
            }
            else if (s[i] == 'C')
            {
                if (s[i + 1] == 'e' || s[i + 1] == 'i' || s[i + 1] == 'y' || s[i + 1] == 'I' || s[i + 1] == 'E' || s[i + 1] == 'Y')
                {
                    s.replace(i, 1, "S");
                }
                else
                {
                    s.replace(i, 1, "K");
                }
            }
            else if (s[i] == 'q' && s[i + 1] != 'u' && s[i + 1] != 'U')
            {
                s.replace(i, 1, "k");
            }
            else if (s[i] == 'Q' && s[i + 1] != 'u' && s[i + 1] != 'U')
            {
                s.replace(i, 1, "K");
            }
            else if ((s[i] == 'q' && s[i + 1] == 'u') || (s[i] == 'q' && s[i + 1] == 'U'))
            {
                s.replace(i, 2, "kv");
            }
            else if ((s[i] == 'Q' && s[i + 1] == 'u') || (s[i] == 'Q' && s[i + 1] == 'U'))
            {
                s.replace(i, 2, "Kv");
            }
            else if (s[i] == 'x')                           
            {
                s.replace(i, 1, "ks");
                len++;
            }
            else if (s[i] == 'X')
            {
                s.replace(i, 1, "Ks");
                len++;
            }
            else if (s[i] == 'w')
            {
                s.replace(i, 1, "v");
            }
            else if (s[i] == 'W')
            {
                s.replace(i, 1, "V");
            }
            else if ((s[i] == 'p' && s[i + 1] == 'h') || (s[i] == 'p' && s[i + 1] == 'H'))
            {
                s.replace(i, 2, "f");
                len--;
            }
            else if ((s[i] == 'P' && s[i + 1] == 'h') || (s[i] == 'P' && s[i + 1] == 'H'))
            {
                s.replace(i, 2, "F");
                len--;
            }
            else if ((s[i] == 'y' && s[i + 1] == 'o' && s[i + 2] == 'u') || (s[i] == 'y' && s[i + 1] == 'O' && s[i + 2] == 'u') || (s[i] == 'y' && s[i + 1] == 'o' && s[i + 2] == 'U') || (s[i] == 'y' && s[i + 1] == 'O' && s[i + 2] == 'U'))
            {
                s.replace(i, 3, "u");
                len = len - 2;
            }
            else if ((s[i] == 'Y' && s[i + 1] == 'o' && s[i + 2] == 'u') || (s[i] == 'Y' && s[i + 1] == 'O' && s[i + 2] == 'u') || (s[i] == 'Y' && s[i + 1] == 'o' && s[i + 2] == 'U') || (s[i] == 'Y' && s[i + 1] == 'O' && s[i + 2] == 'U'))
            {
                s.replace(i, 3, "U");
                len = len - 2;
            }
            else if ((s[i] == 'o' && s[i + 1] == 'o') || (s[i] == 'o' && s[i + 1] == 'O'))
            {
                s.replace(i, 2, "u");
                len--;
            }
            else if ((s[i] == 'O' && s[i + 1] == 'o') || (s[i] == 'O' && s[i + 1] == 'O'))
            {
                s.replace(i, 2, "U");
                len--;
            }
            else if ((s[i] == 'e' && s[i + 1] == 'e') || (s[i] == 'e' && s[i + 1] == 'E'))
            {
                s.replace(i, 2, "i");
                len--;
            }
            else if ((s[i] == 'E' && s[i + 1] == 'e') || (s[i] == 'E' && s[i + 1] == 'E'))
            {
                s.replace(i, 2, "I");
                len--;
            }
            else if ((s[i] == 't' && s[i + 1] == 'h') || (s[i] == 't' && s[i + 1] == 'H'))
            {
                s.replace(i, 2, "z");
                len--;
            }
            else if ((s[i] == 'T' && s[i + 1] == 'h') || (s[i] == 'T' && s[i + 1] == 'H'))
            {
                s.replace(i, 2, "Z");
                len--;
            }
        }
        for (long long i = 0; i < s.size(); i++)
        {
            if (s[i] != 'a' && s[i] != 'e' && s[i] != 'i' && s[i] != 'o' && s[i] != 'u' && s[i] != 'y' && s[i] != 'A' && s[i] != 'E' && s[i] != 'I' && s[i] != 'O' && s[i] != 'U' && s[i] != 'Y' && s[i] != '1' && s[i] != '2' && s[i] != '3' && s[i] != '4' && s[i] != '5' && s[i] != '6' && s[i] != '7' && s[i] != '8' && s[i] != '9' && s[i] != '0')
            {
                if (s[i] == s[i + 1] || s[i] - 32 == s[i + 1] || s[i] == s[i + 1] - 32)
                {
                    char lox;
                    lox = s[i];
                    string s1;
                    s1 = lox;
                    long long j = i;
                    while (s[j] == s[j + 1] || s[j] - 32 == s[j + 1] || s[j] == s[j + 1] - 32)
                    {
                        count++;
                        j++;
                    }
                    s.replace(i, count, s1);
                    count = 1;
                }
            }
        }
        cout << s << endl;
    }

}
