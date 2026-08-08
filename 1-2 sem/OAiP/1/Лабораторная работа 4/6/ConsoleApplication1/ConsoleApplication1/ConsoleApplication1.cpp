#include <iostream>
#include <cmath>
//#include <string>
using namespace std;
int main()
{
    setlocale(LC_ALL, "Rus");
    long long n;
    int size;
    long long z = 0;
    long long a = 0;
    long long b = 0;
    long long c = 0;
    long long h = 0;
    long long p = 0;
    long long k = 0;
    //bool zxc;
    //cout << "write a number" << endl;
    cin >> n;
    cin >> p;
    /*if (n == 0)
    {
        a = 1;
        cout << 1;
        cout << 1;
    }*/
    
    h = n;
    while (h != 0)
    {
        h /= 10;
        z++;
    }
    long long* arr = new long long[z];
    for (int i = 0; i < z; i++)
    {
        if (z - i - 1 >= 0)
        {
            long long k = pow(10, z - i);
            long long q = pow(10, z - i - 1);
            arr[i] = (n % k) / q;
        }
    }
    /*for (int i = 0; i < z; i++)
    {
        cout << arr[i] << " ";
    }
    cout << endl;*/
    /*for (int i = 0; i < z; i++)
    {
        for (int j = i + 1; j < z - 1; j++)
        {
            if (arr[i] != arr[j])
            {
                a++;
            }
        }
    }*/
    /*for (int i = 0; i < z; i++) {
        zxc = true;
        if (i == 0)
        {
            a++;
        }
        for (int q = 0; q < i; q++)
        {
            if (arr[i] == arr[q])
            {
                zxc = false;
            }
        }
        if (zxc && i) {
            a++;
        }
    }*/
    while (n != 0) 
    {
        arr[n % 10]++;
        n /= 10;
    }
    for (int j = 0; j < z; j++)
    {
        if (arr[j] != 0)
        {
            a++;
        }
    }
    /*cout << a << endl;
    cout << arr[p - 1] << endl;*/
    b = arr[p - 1];
    /* cout << b << endl;*/
    for (int i = 0; i < (z / 2); i++) {
        c = arr[i];
        arr[i] = arr[z - 1 - i];
        arr[z - 1 - i] = c;
    }
    /* for (int i = 0; i < z; i++)
     {
         cout << arr[i] << " ";
     }
     cout << endl;*/
    cout << a << endl;
    for (int i = 0; i < z; i++)
    {
        if (arr[i] == b)
        {
            cout << i << " ";
        }
    }
    cout << endl;
    //cout << "Введите число от 1 до " << z << endl;
    //cout << arr[p];

    delete[] arr;
}

