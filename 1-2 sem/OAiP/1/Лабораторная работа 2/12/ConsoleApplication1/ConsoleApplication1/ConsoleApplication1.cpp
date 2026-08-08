#include <iostream>
using namespace std;
int main() {
    long double a, b, c, x, y;
    cin >> a >> b >> c >> x >> y;
    if (x <= 0 || y <= 0 || a <= 0 || b <= 0 || c <= 0)
        cout << "Incorrect input";
    else
        if (x * y >= a * b || x * y >= a * c || x * y >= b * c)
            cout << "YES";
        else
            cout << "NO";
    return 0;
}
