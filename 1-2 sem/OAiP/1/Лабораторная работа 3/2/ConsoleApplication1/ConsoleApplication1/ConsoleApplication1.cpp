#include <iostream>
#include <cmath>
using namespace std;
int main()
{
    long double n, d=0, e=pow(10,-3),x,y;
    cin >> n;
    cout << n << "\n";
    x = 2;
    y = 3;
    do {
        d += pow(x, -n) + pow(y, -n);
        n--;
        cout << d << "\n";
    } while (d < e);
    cout << "sum = " << d << "\n";
    
}

