#include <iostream>
using namespace std;
int main() {
    double x, y, z;
    cin >> x >> y >> z;
    if (x < 0 || y < 0 || z < 0)
        cout << "ERROR";
    else
        if (x < z + y && y < x + z && z < x + y)
            cout << "YES";
        else
            cout << "NO";
    return 0;
}