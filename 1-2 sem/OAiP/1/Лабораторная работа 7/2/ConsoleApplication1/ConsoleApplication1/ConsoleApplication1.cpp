#include <iostream>
using namespace std;
long long binpow(long long a, long long n)
{
    if (n == 0)
    {
        return 1;
    }
    if (n % 2 == 1)
    {
        return binpow(a, n - 1) * a;
    }
    else
    {
        long double b = binpow(a, n / 2);
        return b * b;
    }
}
int main()
{
    long long num1;
    long long num2;
    cin >> num1;
    cin >> num2;
    int n = 10000;
    int num1_1 = num1;
    int num2_1 = num2;
    int* arr1 = new int[n];
    int* arr2 = new int[n];




    int lox;
    int i = 0;
    if (num1 < 0)
    {
        num1 = -num1;
    }
    while (num1 >= 1)
    {
        lox = num1 % 2;
        if (lox == 1)
        {
            arr1[i] = 1;
        }
        if (lox == 0)
        {
            arr1[i] = 0;
        }
        i++;
        num1 = num1 / 2;
    }
    if (i < 7)
    {
        for (int dayn = i; dayn < 7; dayn++)
        {
            arr1[dayn] = 0;
        }
    }
    int index1 = 0;
    i = 7;
    if (num1_1 > 0)
    {
        arr1[i] = 0;
    }
    //int index1 = 0;
    if (num1_1 < 0)
    {
        arr1[i] = 1;
        for (int zxc = 0; zxc < i; zxc++)
        {
            if (arr1[zxc] == 1)
            {
                arr1[zxc] = 0;
            }
            else if (arr1[zxc] == 0)
            {
                arr1[zxc] = 1;
            }
        }
    }
    int c1;
    for (int w1 = 0; w1 < (i + 1) / 2; w1++) {
        c1 = arr1[w1];
        arr1[w1] = arr1[i - w1];
        arr1[i - w1] = c1;
    }
    while (arr1[index1] >= 0)
    {
        cout << arr1[index1];
        index1++;
    }



    cout << endl;
    cout << "+";
    cout << endl;




    int govno;
    int j = 0;
    if (num2 < 0)
    {
        num2 = -num2;
    }
    while (num2 >= 1)
    {
        govno = num2 % 2;
        if (govno == 1)
        {
            arr2[j] = 1;
        }
        if (govno == 0)
        {
            arr2[j] = 0;
        }
        j++;
        num2 = num2 / 2;
    }
    if (j < 7)
    {
        for (int dayn = j; dayn < 7; dayn++)
        {
            arr2[dayn] = 0;
        }
    }
    j = 7;
    int index2 = 0;
    if (num2_1 > 0)
    {
        arr2[i] = 0;
    }
    if (num2_1 < 0)
    {
        arr2[j] = 1;
        for (int zxc_1 = 0; zxc_1 < j; zxc_1++)
        {
            if (arr2[zxc_1] == 1)
            {
                arr2[zxc_1] = 0;
            }
            else if (arr2[zxc_1] == 0)
            {
                arr2[zxc_1] = 1;
            }
        }
    }
    int c;
    for (int w = 0; w < (j + 1) / 2; w++) {
        c = arr2[w];
        arr2[w] = arr2[j - w];
        arr2[j - w] = c;
    }
    while (arr2[index2] >= 0)
    {
        cout << arr2[index2];
        index2++;
    }


    cout << endl;
    cout << "--------";
    cout << endl;



    int* arr3 = new int[n];
    for (int i = 7; i >= 0; i--)
    {
        if (arr3[i] != 1)
        {
            if (arr1[i] == 0 && arr2[i] == 0 && arr3[i] != 1)
            {
                arr3[i] = 0;
            }
            if (arr1[i] == 1 && arr2[i] == 0 && arr3[i] != 1)
            {
                arr3[i] = 1;
            }
            if (arr1[i] == 0 && arr2[i] == 1 && arr3[i] != 1)
            {
                arr3[i] = 1;
            }
            if (arr1[i] == 1 && arr2[i] == 1 && arr3[i] != 1)
            {
                arr3[i] = 0;
                arr3[i - 1] = 1;
            }
            continue;
        }

        if (arr3[i] == 1)
        {
            if (arr1[i] == 0 && arr2[i] == 0 && arr3[i] == 1)
            {
                arr3[i] = 1;
            }
            if (arr1[i] == 1 && arr2[i] == 0 && arr3[i] == 1)
            {
                arr3[i] = 0;
                arr3[i - 1] = 1;
            }
            if (arr1[i] == 0 && arr2[i] == 1 && arr3[i] == 1)
            {
                arr3[i] = 0;
                arr3[i - 1] = 1;
            }
            if (arr1[i] == 1 && arr2[i] == 1 && arr3[i] == 1)
            {
                arr3[i] = 1;
                arr3[i - 1] = 1;
            }
            continue;
        }
    }
    /*if ((arr1[0] == 1 && arr2[0] == 0 && arr3[0] == 1) || (arr1[i] == 0 && arr2[i] == 1 && arr3[i] == 1) || (arr1[i] == 1 && arr2[i] == 1 && arr3[i] == 1))
    {
        for (int i = 7; i >= 0; i--)
        {
            int xui = 1;
            arr3[i] = arr3[i] ^ xui;
        }
    }*/
    /*if (arr3[0] == 1)
    {
        for (int zxc_2 = 0; zxc_2 < 8; zxc_2++)
        {
            if (arr3[zxc_2] == 1)
            {
                arr3[zxc_2] = 0;
            }
            else if (arr3[zxc_2] == 0)
            {
                arr3[zxc_2] = 1;
            }
        }
    }*/
    int index3 = 0;
    while (arr3[index3] >= 0)
    {
        cout << arr3[index3];
        index3++;
    }

    delete[] arr1;
    delete[] arr2;
    delete[] arr3;
}
