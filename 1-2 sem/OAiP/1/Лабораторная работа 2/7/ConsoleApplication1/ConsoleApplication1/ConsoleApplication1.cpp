#include <iostream>
using namespace std;
int main()
{
    long double y, b, a, c;
    long long n;
    cin >> a >> b >> c >> n;
    switch (n) {
    case 2:
        y = b * c - pow(a, 2);
        cout << y;
        break;
    case 56:
        y = b * c;
        cout << y;
        break;
    case 7:
        y = pow(a, 2) + c;
        cout << y;
        break;
    case 3:
        y = a - b * c;
        cout << y;
        break;
    default:
        y = pow(a + b, 3);
        cout << y;

    }
}
