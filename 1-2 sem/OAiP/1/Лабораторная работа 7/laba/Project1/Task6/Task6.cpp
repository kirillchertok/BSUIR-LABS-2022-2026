#include <iostream>
using namespace std;
//int main()
//{
//    long long num;
//    cin >> num;
//    long long del1 = 11;
//    long long del2 = 31;
//    long long del3 = 113;
//    bool flag1 = false;
//    bool flag2 = false;
//    bool flag3 = false;
//
//    while (del1 <= num)
//    {
//        if (del1 == num)
//        {
//            flag1 = true;
//        }
//        del1 += 11;
//    }
//    if (flag1 == true)
//    {
//        cout << "1) Yes" << endl;
//    }
//    else
//    {
//        cout << "1) No" << endl;
//    }
//
//    while (del2 <= num)
//    {
//        if (del2 == num)
//        {
//            flag2 = true;
//        }
//        del2 += 31;
//    }
//    if (flag2 == true)
//    {
//        cout << "2) Yes" << endl;
//    }
//    else
//    {
//        cout << "2) No" << endl;
//    }
//
//    while (del3 <= num)
//    {
//        if (del3 == num)
//        {
//            flag3 = true;
//        }
//        del3 += 113;
//    }
//    if (flag3 == true)
//    {
//        cout << "3) Yes" << endl;
//    }
//    else
//    {
//        cout << "3) No" << endl;
//    }
//}
bool func(unsigned a, unsigned b)
{
    unsigned num1 = 0;
    while (num1 < a) // O(n)
    {
        num1 += b;
        if (!(a ^ num1))
        {
            return 1;
        }
    }
    return 0;
}
int main()
{
    unsigned long long num;
    cin >> num;
    if (func(num, 11))
    {
        cout << "1) Yes" << endl;
    }
    else
    {
        cout << "1) No" << endl;
    }
    if (func(num, 31))
    {
        cout << "2) Yes" << endl;
    }
    else
    {
        cout << "2) No" << endl;
    }
    if (func(num, 113))
    {
        cout << "3) Yes" << endl;
    }
    else
    {
        cout << "3) No" << endl;
    }
}