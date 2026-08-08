#include <iostream>
using namespace std;
int main()
{
    int n = 81;
    char* text = new char[n];
    for (int i = 0; i < n; i++)
    {
        text[i] = getchar();
        if (text[i] == '\n')
        {
            text[i] = '\0';
            break;
        }
    }
    cout << text << endl;
    int j = 0;
    int len = 0;
    while (text[j] != '\0')
    {
        j++;
        len++;
    }
    int qwe = 1;
    int zxc = 2;
    int* num = new int[zxc];
    num[0] = 0;
    for (int i = 0; i < len; i++)
    {
        if (text[i] == ' ')
        {
            num[qwe] = i;
            zxc++;
            qwe++;
        }
    }
    for (int i = 0; i <= zxc; i++)
    {
        cout << num[i] << " ";
    }
    delete[] text;
}