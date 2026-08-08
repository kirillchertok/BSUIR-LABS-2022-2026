#include <iostream>
#include <cmath>
using namespace std;
int main()
{
    long long x, y, z, p, a, b,x1,y1,z1,x2,y2,z2,a1,d,x3,y3,z3,a2,d1,f,x4,y4,z4,a3,d2,f1,j,x5,y5,z5,a4,d3,f2,l,j1,m,x6,y6;
    cin >> p;
    if (p < 0) {
        cout << "ERROR";
    }
    else
    for (long long h = 1; h <= 9; h++) {
        m = pow(h, 1);
        if (m == h) {
             cout << m << "\n";
        }
    }
    for (long long n = 10; n <= p && n <= 99; n++) {
        x6 = pow((n % 100) / 10, 2);
        y6 = pow(n % 10, 2);
        if (n == x6 + y6 ) {
            cout << n << "\n";
        }
    }
    for (long long n = 100; n <= p && n <= 999; n++) {
        x = pow((n % 1000) / 100, 3);
        y = pow((n % 100) / 10, 3);
        z = pow(n % 10, 3);
        if (n == x + y + z) {
            cout << n << "\n";
        }
    }
    for (long long b = 1000; b <= p && b <= 9999; b++) {
        x1 = pow((b % 10000) / 1000,4);
        y1 = pow((b % 1000) / 100,4);
        z1 = pow((b % 100)/10,4);
        a = pow(b % 10, 4);
        if (b == x1 + y1 + z1 + a) {
           cout << b << "\n";
        }
    }
    for (long long c = 10000; c <= p && c <= 99999; c++) {
        x2 = pow((c % 100000) / 10000, 5);
        y2 = pow((c % 10000) / 1000, 5);
        z2 = pow((c % 1000) / 100, 5);
        a1 = pow((c % 100) / 10, 5);
        d = pow(c % 10, 5);
        if (c == x2 + y2 + z2 + a1 + d) {
            cout << c << "\n";
        }
    }
    for (long long s = 100000; s <= p && s <= 999999; s++) {
        x3 = pow((s % 1000000) / 100000, 6);
        y3 = pow((s % 100000) / 10000, 6);
        z3 = pow((s % 10000) / 1000, 6);
        a2 = pow((s % 1000) / 100, 6);
        d1 = pow((s % 100) / 10, 6);
        f = pow(s % 10, 6);
        if (s == x3 + y3 + z3 + a2 + d1 + f) {
            cout << s << "\n";
        }
    }
    for (long long g = 1000000; g <= p && g <= 9999999; g++) {
        x4 = pow((g % 10000000) / 1000000, 7);
        y4 = pow((g % 1000000) / 100000, 7);
        z4 = pow((g % 100000) / 10000, 7);
        a3 = pow((g % 10000) / 1000, 7);
        d2 = pow((g % 1000) / 100, 7);
        f1 = pow((g % 100) / 10, 7);
        j = pow(g % 10, 7);
        if (g == x4 + y4 + z4 + a3 + d2 + f1 + j) {
            cout << g << "\n";
        }
    }
    for (long long k = 10000000; k <= p && k <= 99999999; k++) {
        x5 = pow((k % 100000000) / 10000000, 8);
        y5 = pow((k % 10000000) / 1000000, 8);
        z5 = pow((k % 1000000) / 100000, 8);
        a4 = pow((k % 100000) / 10000, 8);
        d3 = pow((k % 10000) / 1000, 8);
        f2 = pow((k % 1000) / 100, 8);
        j1 = pow((k % 100) / 10, 8);
        l = pow(k % 10, 8);
        if (k == x5 + y5 + z5 + a4 + d3 + f2 + j1 + l) {
            cout << k << "\n";
        }
    }
    

}


