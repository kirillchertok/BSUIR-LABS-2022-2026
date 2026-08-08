#include <iostream>
#include <iomanip>
using namespace std;
int main() {
    long long x, y;
    cin >> x >> y;
    if (x == 0 || y == 0) {
        if (x == 0 && y == 0)
            cout << "ERROR";
        else
            cout << "YES";
    }
    else
        if (x % y == 0 || y % x == 0)
            cout << "YES";
        else
            if (x % y != 0)
                cout << "NO";

    return 0;
}