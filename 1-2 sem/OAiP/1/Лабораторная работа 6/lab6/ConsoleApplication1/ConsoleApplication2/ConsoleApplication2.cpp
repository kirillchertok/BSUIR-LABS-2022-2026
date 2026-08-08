#include <iostream>
using namespace std;
int main()
{
    int n = 81;
    int qwer = 0;
    char* text = new char[n];
    for (int i = 0; i < n; i++)
    {
        text[i] = getchar();
        qwer = text[i];
        //if (text[i] != ' ' && text[i] != '\n')
        //{
        //    while (qwer < 63 || qwer > 122 || qwer == 91 || qwer == 92 || qwer == 93 || qwer == 94 || qwer == 95 || qwer == 96)
        //    {
        //        cout << "Error input" << endl;
        //        text[i] = getchar();
        //    }
        //}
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
    int zxc = 1;
    int qwe = 1;
    for (int i = 0; i < len; i++)
    {
        if (text[i] == ' ')
        {
            zxc++;
        }
    }
    int* num = new int[zxc];
    num[0] = 0;
    for (int i = 0; i < len; i++)
    {
        if (text[i] == ' ')
        {
            num[qwe] = i;
            qwe++;
        }
    }
    //for (int i = 0; i < zxc; i++)
    //{
    //    cout << num[i] << " ";
    //}
    int lox = 0;
    int start_1;
    int end_1;
    int start_2;
    int end_2;
    int k = 0;
    for (int i = 0; i < zxc; i++)
    {
        for (int j = i; j + 1 < zxc; j++)
        {
            if (i == 0)
            {
                start_1 = num[i];
                end_1 = num[i + 1] - 1;
                start_2 = num[j + 1] + 1;
                end_2 = num[j + 2] - 1;
                while (start_1 <= end_1)
                {
                    if (text[start_1] == text[start_2])
                    {
                        k++;
                    }
                    start_1++;
                    start_2++;
                }
                if (k == start_1)
                {
                    lox++;
                }
                k = 0;
            }
            if (i == zxc - 1)
            {
                if (text[num[zxc - 1] + 1] == text[len - 1])
                {
                    for (int i = num[zxc] - 1; i <= len - 1; i++)
                    {
                        cout << text[i];
                    }
                    cout << " ";
                }
            }
            if (i != 0 && i != zxc - 1)
            {
                start_1 = num[i] + 1;
                end_1 = num[i + 1] - 1;
                start_2 = num[j + 1] + 1;
                end_2 = num[j + 2] - 1;
                while (start_1 <= end_1)
                {
                    if (text[start_1] == text[start_2])
                    {
                        k++;
                    }
                    start_1++;
                    start_2++;
                }
                if (k == num[i + 1] - num[i] - 1)
                {
                    lox++;
                }
                k = 0;
            }
        }
        if (i == 0)
        {
            start_1 = num[i];
            end_1 = num[i + 1] - 1;
        }
        if (i == zxc - 1)
        {
            start_1 = num[i] + 1;
            end_1 = len - 1;
        }
        if (i != 0 && i != zxc - 1)
        {
            start_1 = num[i] + 1;
            end_1 = num[i + 1] - 1;
        }
        if (lox == 0)
        {
            if (text[start_1] == text[end_1])
            {
                for (int i = start_1; i <= end_1; i++)
                {
                    cout << text[i];
                }
                cout << " ";
            }
        }
        lox = 0;
    }
    delete[] num;
    delete[] text;
}
