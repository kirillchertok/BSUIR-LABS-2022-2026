//#include <iostream>
//using namespace std;
//int main()
//{
//    long long n;
//    long long a;
//    long long b;
//    //long long c;
//    long long length;
//    cin >> n;
//    if (n % 2 == 0)
//    {
//        a = n / 2;
//        b = n - 1;
//    }
//    else
//    {
//        a = n;
//        b = (n - 1) / 2;
//    }
//    if (a < b)
//    {
//        swap(a, b);
//    }
//  /*  cout << "==============================================" << endl;
//    cout << a << endl;
//    cout << b << endl;
//    cout << "==============================================" << endl;*/
//    long long aaa[100]{};
//    long long len = 0;
//    long long zxc;
//    long long num=0;
//    zxc = a;
//    while (zxc > 0) {
//        zxc /= 10;
//        num++;
//    }
//    while (a > 0) {
//        aaa[len++] = a % 10;
//        a /= 10;
//    }
//    /*for (int i = 0; i < len; ++i)
//    {
//        cout << aaa[i];
//    }*/
//    long long bbb[100]{};
//    long long l = 0;
//    long long zxc1;
//    long long num1 = 0;
//    zxc1 = b;
//    while (zxc1 > 0) {
//        zxc1 /= 10;
//        num1++;
//    }
//    while (b > 0) {
//        bbb[l++] = b % 10;
//        b /= 10;
//    }
//    /*for (int i = 0; i < l; ++i)
//    {
//        cout << bbb[i];
//    }*/
//    cout << "==============================================" << endl;
//    cout << a << endl;
//    cout << b << endl;
//    cout << "==============================================" << endl;
//    for (int i = 0; i < len; ++i)
//    {
//        cout << aaa[i];
//    }
//    cout << endl;
//    cout << "==============================================" << endl;
//    for (int i = 0; i < l; ++i)
//    {
//        cout << bbb[i];
//    }
//    cout << endl;
//    cout << "==============================================" << endl;
//    cout << num << endl;
//    cout << num1 << endl;
//    cout << "==============================================" << endl;
//    length = num + num1 + 1;
//    long long ccc[100]{};
//    long long gang = 0;
//    ccc[0]=1;
//    for (int i = 0; i < num; i++)
//    {
//        gang = 0;
//        for (int j = 0; j < num1; j++)
//        {
//            ccc[gang] += aaa[i] * bbb[j];
//            ccc[gang + 1] += ccc[i] / 10;
//            ccc[gang] %= 10;
//            gang++;
//        }
//    }
//    //for (int i = 0; i < length; i++)
//    //{
//    //    ccc[i + 1] += ccc[i] / 10;
//    //    ccc[i] %= 10;
//    //}
//    while (ccc[length] == 0)
//    {
//        length--;
//    }
//    for (int i = length; i >= 0; i--)
//    {
//        cout << ccc[i];
//    }
//}






#include <iostream>
using namespace std;
int main()
{
    long long n;
    long long a;
    long long b;
    //long long c;
    long long length;
    cin >> n;
    if (n % 2 == 0)
    {
        a = n / 2;
        b = n - 1;
    }
    else
    {
        a = n;
        b = (n - 1) / 2;
    }
    if (a < b)
    {
        swap(a, b);
    }
    /*  cout << "==============================================" << endl;
      cout << a << endl;
      cout << b << endl;
      cout << "==============================================" << endl;*/
    long long aaa[100]{};
    long long len = 0;
    long long zxc;
    long long num = 0;
    zxc = a;
    while (zxc > 0) {
        zxc /= 10;
        num++;
    }
    while (a > 0) {
        aaa[len++] = a % 10;
        a /= 10;
    }
    /*for (int i = 0; i < len; ++i)
    {
        cout << aaa[i];
    }*/
    long long bbb[100]{};
    long long l = 0;
    long long zxc1;
    long long num1 = 0;
    zxc1 = b;
    while (zxc1 > 0) {
        zxc1 /= 10;
        num1++;
    }
    while (b > 0) {
        bbb[l++] = b % 10;
        b /= 10;
    }
    /*for (int i = 0; i < l; ++i)
    {
        cout << bbb[i];
    }*/
    //cout << "==============================================" << endl;
    //cout << a << endl;
    //cout << b << endl;
    /*cout << "==============================================" << endl;
    for (int i = 0; i < len; ++i)
    {
        cout << aaa[i];
    }
    cout << endl;
    cout << "==============================================" << endl;
    for (int i = 0; i < l; ++i)
    {
        cout << bbb[i];
    }
    cout << endl;
    cout << "==============================================" << endl;
    cout << num << endl;
    cout << num1 << endl;
    cout << "==============================================" << endl;*/
    //length = num + num1 + 1;
    long long ccc[100]{};
    long long gang = 0;
    ccc[0] = 1;
    for (int i = 0; i < num; i++)
    {
        gang = 0;
        for (int j = 0; j < num; j++)
        {
            ccc[gang] += aaa[i] * bbb[j];
            ccc[gang + 1] += ccc[gang] / 10;
            ccc[gang] %= 10;
            gang++;
        }
        gang++;
    }
    //for (int i = 0; i < length; i++)
    //{
       // ccc[i + 1] += ccc[i] / 10;
       // ccc[i] %= 10;
   // }
    length = 99;
    while (ccc[length] == 0)
    {
        length--;
    }
    for (int i = length; i >= 0; i--)
    {
        cout << ccc[i];
    }
}