#include <iostream>
using namespace std;
int function(char* arr, char* arr1, int len, int len1)
{
    int* num = new int[len];
    for (int i = 0; i < len; i++)
    {
        num[i] = arr[i];
    }
    int sum = 0;
    for (int i = 0; i < len; i++)
    {
        sum = sum + num[i];
    }
    int* num1 = new int[len1];
    for (int i = 0; i < len; i++)
    {
        num1[i] = arr1[i];
    }
    int sum1 = 0;
    for (int i = 0; i < len1; i++)
    {
        sum1 = sum1 + num1[i];
    }
    if (sum == sum1)
    {
        cout << "Yes";
    }
    else
    {
        cout << "No";
    }
    delete[] num1;
    delete[] num;
    return 1;
}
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
    char* text1 = new char[n];
    for (int i = 0; i < n; i++)
    {
        text1[i] = getchar();
        if (text1[i] == '\n')
        {
            text1[i] = '\0';
            break;
        }
    }
    int j = 0;
    int len = 0;
    while (text[j] != '\0')
    {
        j++;
        len++;
    }
    int j1 = 0;
    int len1 = 0;
    while (text1[j1] != '\0')
    {
        j1++;
        len1++;
    }
    if (len != len1)
    {
        cout << "No";
        return 0;
    }
    function(text, text1, len, len1);
    delete[] text;
    delete[] text1;
}
