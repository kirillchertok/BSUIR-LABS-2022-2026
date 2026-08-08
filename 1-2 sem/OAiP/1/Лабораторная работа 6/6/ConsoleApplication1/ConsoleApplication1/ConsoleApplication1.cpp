#include <iostream>
using namespace std;
long long factorial(long long n)
{
    if (n < 0)
    {
        return 0;
    }
    if (n == 1)
    {
        return 1;
    }
    return n * factorial(n - 1);
}
//int main()
//{
//    int len;
//    string s;
//    cin >> s;
//    len = s.size();
//    if (len >= 14)
//    {
//        cout << "error";
//        return 0;
//    }
//    int zxc = 0;
//    int count = 0;
//    int countnum = 0;
//    char* arr = new char[count];
//    for (int i = 0; i < len; i++)
//    {
//        for (int j = i + 1; j <= len; j++)
//        {
//            if (s[i] == s[j] /*&& arr[zxc - 1] != arr[zxc]*/)
//            {
//                countnum++;
//                count++;
//                arr[zxc] = s[i];
//                zxc++;
//            }
//        }
//    }
//    if (countnum == 0)
//    {
//        countnum = 1;
//    }
//    int* arr_1 = new int[count]{};
//    for (int q = 0; q < count; q++)
//    {
//        for (int i = 0; i < len; i++)
//        {
//            if (arr[q] == s[i])
//            {
//                arr_1[q]++;
//            }
//        }
//    }
//    for (int i = 0; i < zxc; i++)
//    {
//        cout << arr[i] << " ";
//    }
//    cout << endl;
//    for (int i = 0; i < zxc; i++)
//    {
//        cout << arr_1[i] << " ";
//    }
//    cout << endl;
//    cout << len << endl;
//    cout << countnum << endl;
//    cout << factorial(len) / factorial(countnum);
//    //delete[] arr;
//    //delete[] arr_1;
//}
int main()
{
    int len;
    int count = 0;
    string s;
    cin >> s;
    len = s.size();
    //int size = 1;
    int arr[14]{};
    char arr_2[14]{};
    for (int i = 0; i < 14; i++)
    {
        arr[i] = 1;
    }
    /*for (int i = 0; i < len; i++)
    {
        for (int j = i + 1; j < len; j++)
        {
            if (s[i] == s[j])
            {
                arr[i]++;
            }
        }
        if (arr[i] > 1)
        {
            arr_2[i] = s[i];
        }
    }*/
    int yo = 10000;
    for (int i = 0; i < len; i++)
    {
        //arr[i] = 1;
        for (int j = i + 1; j < len ; j++)
        {
            if (s[i] == s[j])
            {
                arr[i]++;
                s[j] = yo;
                yo++;
            }
        }
        //size++;
    }
    //int size_1 = 1;
    int f = 0;
    int arr_1[14]{};
    for (int i = 0; i < 14; i++)
    {
        //arr_1[i] = 0;
        if (arr[i] != 1)
        {
            arr_1[f] = arr[i];
            f++;
            //size_1++;
        }
    }
    long long fact = factorial(len);
    int q = 0;
    while (q < 14)
    {
        if (arr_1[q] != 0)
        {
            fact /= factorial(arr_1[q]);
            //q++;
        }
        q++;
    }
    cout << fact;
    ////////////////////////////////
}
