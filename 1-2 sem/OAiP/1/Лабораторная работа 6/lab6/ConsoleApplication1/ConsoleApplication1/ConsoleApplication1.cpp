#include <iostream>
#include <stdio.h>
#include <iomanip>
using namespace std;
int main()
{
    int k = 0;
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
    if (len >= 80)
    {
        cout << "Error input";
        return 0;
    }
    for (int i = 0; i < len; i++)
    {
        if (text[i] == ')' || text[i] == '(' || text[i] == '[' || text[i] == ']' || text[i] == '{' || text[i] == '}')
        {
            k++;
        }
    }
    cout << k;
    delete[] text;
    return 0;
}


