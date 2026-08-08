#include <iostream>
using namespace std;
int main()
{
    long double pi = 3.141592, x=0, y=0, a=0, b=pi/2, h, m;
    for ( int i=0 ; x <= b; i=i+1) {
        a = 0;
        b = pi / 2;
        m = 20;
        h = (b - a) / m;
        x = a + i * h;
        y = sin(x) - cos(x);
       /* cout << x << "\n";
        cout << i << "\n";
        cout << sin(x) << "\n";
        cout << cos(x) << "\n";*/
        cout << y << "\n";
    }
}


