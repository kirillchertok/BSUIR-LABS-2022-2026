#include <iostream>
#include <iomanip>
using namespace std;
int main() {
    cout.precision(20);
    long double z, a, b, c, d;
    cin >> a >> b >> c >> d;
    if (c == 0) {
        cout << "ERROR";
    }
    else {
        if (c >= d && a < d) {
            z = a + (b / c);
            cout << z;
            return 0;
        }
        else {
            if (c < d && a >= d) {
                z = a - (b / c);
                cout << z;
            }
            else {
                z = 0;
                cout << z;
            }
        }
    }
    return 0;

}