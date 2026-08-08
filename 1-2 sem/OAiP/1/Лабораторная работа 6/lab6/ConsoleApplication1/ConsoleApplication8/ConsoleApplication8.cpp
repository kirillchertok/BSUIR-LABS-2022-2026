#include <iostream>
#include <string>
using namespace std;
int main()
{
    string s;
    string s1;
    int tests;
    int jopa = 0;
    cin >> tests;
    while(jopa <= tests)
    {
        cin >> s;
        cin >> s1;
        bool res = false;
        size_t len = s.size();
        size_t len1 = s1.size();
        for (size_t i = 0; i < len; i++)
        {
            for (size_t j = 0; j < len - i; j++)
            {
                size_t Right = i + j;
                int L = len1 - 1 - j;
                if (Right < L)
                {
                    continue;
                }
                size_t pos = Right - L;
                string rev = s.substr(pos, Right - pos);
                /*rev = s;
                int zxc = 0;
                int govno = 0;
                int q = pos;
                while (govno <= Right - pos)
                {
                    rev[zxc] = s[q];
                    zxc++;
                    if (govno == Right - pos)
                    {
                        for (int i = zxc; i < rev.size(); i++)
                        {
                            rev[i + 1] = '\0';
                        }
                    }
                    q++;
                    govno++;
                }*/                
                char c;
                for (int w = 0; w < rev.size() / 2; w++) {
                    c = rev[w];
                    rev[w] = rev[rev.size() - 1 - w];
                    rev[rev.size() - 1 - w] = c;
                }
                string lox;
                /*lox = s;
                int zxc_2 = 0;*/
                lox = s.substr(i, Right + 1 - i);
                /*govno = 0;
                int v = i;
                while (govno <= Right + 1 - i)
                {
                    lox[zxc_2] = s[v];
                    zxc_2++;
                    if (govno == Right - i + 1)
                    {
                        for (int i = zxc_2; i < lox.size(); i++)
                        {
                            lox[i + 1] = '\0';
                        }
                    }
                    v++;
                    govno++;
                }*/
                if (lox + rev == s1)
                {
                    res = true;
                }
            }
        }
        if (res == true)
        {
            cout << "YES" << endl;
        }
        else
        {
            cout << "NO" << endl;
        }
        jopa++;
    }
}
