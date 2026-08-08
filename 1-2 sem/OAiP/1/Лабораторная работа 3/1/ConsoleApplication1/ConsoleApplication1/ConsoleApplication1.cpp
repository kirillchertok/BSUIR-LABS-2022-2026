

#include <iostream>
#include <cmath>
#include <iomanip>
using namespace std;
int main()
{
    long double n=0;
    long long i=1,a=0,b=0;
    //cin >> i;
    cout.precision(20);
    while (i <= 30) {
        if (i % 2 == 1) {
            a = i;
            cout << "a = " << a << "\n";
        }
        else
            if (i % 2 == 0) {
                a = i / 2.0;
                cout << "a = " << a << "\n";
            }
        if (i % 2 == 1) {
            b = i * i;
            cout << "b = " << b << "\n";
        }
        else
            if (i % 2 == 0) {
                b = pow(i, 3);
                cout << "b = " << b << "\n";
            }
        n += (a-b)*(a-b);
        cout << n << "\n";
        i++;
    }
    cout << "Sum = " << n << "\n";
}
