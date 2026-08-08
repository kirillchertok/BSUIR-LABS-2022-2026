#include <iostream>
#include <fstream>
using namespace std;
int main()
{
    fstream fs("C:\\253506\\zxc.txt", ios::in);
    int a;
    int n = 0;
    while (!fs.eof())
    {
        fs >> a;
        n++;
    }
    //fs.clear();
    fs.seekg(0);
    int* arr = new int[n];
    for (int i = 0; i < n; i++)
    {
        fs >> arr[i];
    }
    for ( int i = 0; i < n; i++)
    {
        cout << arr[i] << " ";
    }
    fstream fs1("C:\\253506\\qwe.txt", ios::out | ios::in);
    char fgh = '\n';
    for (int i = 0; i < n; i++)
    {
        if (arr[i] % 2)
        {
            fs1 << arr[i];
            if (i != n - 2)
            {
                fs1 << fgh;
            }
        }
    }
    //fs.clear();
    fs.seekg(0);
    //fs1.clear();
    fs1.seekg(0);
    fstream fs2("C:\\253506\\asd.txt", ios::out);
    int c;
    int g = 0;
    while (!fs1.eof())
    {
        fs1 >> a;
        g++;
    }
    g--;
    fs1.clear();
    fs1.seekg(0);
    for(int i = 0 ; i < g ; i++)
    {
        fs1 >> c;
        fs2 << c;
        fs2 << fgh;
    }
    while (!fs.eof())
    {
        fs >> c;
        if (!(c % 2))
        {
            fs2 << c;
            fs2 << fgh;
        }
    }
    delete[] arr;
}