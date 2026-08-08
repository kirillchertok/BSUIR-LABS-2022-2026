//#include <iostream>
//#include <cmath>
//using namespace std;
//int main()
//{
//    // в большую ceil
//    // в меньшую trunc
//    //cout << ceil(2.2) << endl; //3
//    //cout << trunc(2.2) << endl; //2
//    //long long n,mid;
//    //    cin >> n;
//    //    cout << pow(ceil(sqrt(n)), 2) << endl;
//    //    cout <<  pow(trunc(sqrt(n)), 2) + 1 << endl;
//    //    mid = pow(ceil(sqrt(n)), 2) + (pow(trunc(sqrt(n)), 2) + 1);
//    //    cout << mid / 2;
//    long long n;
//    long long a;
//    long long b;
//    long long c;
//    long long zxc;
//    cin >> n;
//    a = pow(ceil(sqrt(n)), 2);
//    b = pow(trunc(sqrt(n)), 2) + 1;
//    c = (a + b) / 2;
//    cout << a << " " << b << " " << c << endl;
//    if (n == 1)
//    {
//        cout << "0" << " " << "0";
//        return 0;
//    }
//    if (n == b)
//    {
//        cout << "0" << " " << a - c;
//        return 0;
//    }
//    if (n == c && n != a)
//    {
//        cout << a - c << " " << c - b;
//        return 0;
//    }
//    if (n == c && n == a)
//    {
//        cout << sqrt(n) - 1 << " " << "0";
//        return 0;
//    }
//    if (n != c)
//    {
//        if (c > n)
//        {
//            zxc = 0;
//            for (long long i = b; i < c; i++)
//            {
//                zxc++;
//            }
//            cout << zxc - 1 << " " << a - c;
//            return 0;
//        }
//        if (c < n)
//        {
//            zxc = 0;
//            for (long long i = a; i > c; i--)
//            {
//                zxc++;
//            }
//            cout << a - c << " " << zxc - 1;
//            return 0;
//        }
//    }
//}

//#include <iostream>
//#include <cmath>
//using namespace std;
//int main()
//{
//    // в большую ceil
//    // в меньшую trunc
//    //cout << ceil(2.2) << endl; //3
//    //cout << trunc(2.2) << endl; //2
//    //long long n,mid;
//    //    cin >> n;
//    //    cout << pow(ceil(sqrt(n)), 2) << endl;
//    //    cout <<  pow(trunc(sqrt(n)), 2) + 1 << endl;
//    //    mid = pow(ceil(sqrt(n)), 2) + (pow(trunc(sqrt(n)), 2) + 1);
//    //    cout << mid / 2;
//    long long n;
//    long long a;
//    long long b;
//    long long c;
//    long long zxc;
//    long long res;
//    long long i = 0;
//    long long j = 0;
//    cin >> n;
//    a = pow(ceil(sqrt(n)), 2);
//    b = pow(trunc(sqrt(n)), 2) + 1;
//    c = (a + b) / 2;
//    cout << a << " " << b << " " << c << endl;
//    if (n == 1)
//    {
//        cout << "0" << " " << "0";
//        return 0;
//    }
//    if (n == b)
//    {
//        cout << "0" << " " << a - c;
//        return 0;
//    }
//    if (n == c && n != a)
//    {
//        cout << a - c << " " << c - b;
//        return 0;
//    }
//    if (n == c && n == a)
//    {
//        cout << sqrt(n) - 1 << " " << "0";
//        return 0;
//    }
//    if (n != c)
//    {
//        res = 1;
//        for (long long k = 1; res < a; k++)
//        {
//            res += 2 * k + 1;
//            i++;
//        }
//        res = 1;
//        for (long long k = 0; res < b; k++)
//        {
//            res += 2 * k + 1;
//            j++;
//        }
//
//        if (n < c)
//        {
//            res = 0;
//            long long q;
//            for (q = 0; res < n; q++)
//            {
//                res = b + 1 + q;
//            }
//            cout << q << " " << j;
//            return 0;
//        }
//        else if (n > c)
//        {
//            res = 0;
//            long long m;
//            for (m = 0; res > n; m++)
//            {
//                res = a - 1 - m;
//            }
//            cout << i << " " << m;
//            return 0;
//        }
//    }
//}


//#include <iostream>
//#include <cmath>
//
//using namespace std;
//
//int main()
//{
//    long long lef, up, mid, i = 0, j = 0, res = 1;
//    long long n;
//    cin >> n;
//    lef = pow(ceil(sqrt(n)), 2);
//    up = pow(trunc(sqrt(n)), 2) + 1;
//    mid = (lef + up) / 2;
//    cout << lef << " " << up << " " << mid << endl;
//    for (long long k = 1; res < lef; k++) {
//        res += 2 * k + 1;
//        i++;
//    }
//    if (n == lef) {
//        cout << i << " " << j;
//        return 0;
//    }
//    res = 1;
//    for (long long k = 0; res < up; k++) {
//        res += 2 * k + 1;
//        j++;
//    }
//    if (n == up) {
//        cout << "0" << " " << j;
//        return 0;
//    }
//    res = 0;
//    long long I;
//    if (n < mid) {
//        for (I = 0; res < n; I++) {
//            res = up + 1 + I;
//        }
//        cout << I << " " << j;
//        return 0;
//    }
//    else if (n > mid) {
//        res = 0;
//        long long J;
//        for (J = 0; res > n; J++) {
//            res = lef - 1 - J;
//        }
//        cout << i << " " << J;
//        return 0;
//    }
//    if (n == mid) {
//        cout << i << " " << j;
//    }
//}