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
    int end;
    int start = 0;
    int start_1 = 0;
    int k = 0;
    int start_2 = 0;
    int end_1;
    for (int i = 0; i <= len; i++)
    {
        if (text[i] == ' ' || i == len)
        {
            start_1 = start;
            end = i - 1;
            end_1 = i + 1;
            while (start_1 <= end)
            {
               if (text[start_1] == text[end_1])
               {
                   k++;
               }
               start_1++;
               end_1++;
            }                       
            if (k != i - start_2)
            {
                if (text[start_2] == text[end])
                {
                    for (int i = start_2; i <= end; i++)
                    {
                        cout << text[i];
                    }
                    cout << " ";
                }               
            }
            k = 0;
            start_2 = end + 2;
        }
    }
    delete[] text;
    //delete[] num;
}
