#include <iostream>
#include <cmath>

using namespace std;

int main()
{
    long long lef, up, mid, i = 0, j = 0, res = 1;
    long long n;
    cin >> n;
    lef = pow(ceil(sqrt(n)), 2);
    up = pow(trunc(sqrt(n)), 2) + 1;
    mid = (lef + up) / 2;
    for (long long k = 1; res < lef; k++) {
        res += 2 * k + 1;
        i++;
    }
    if (n == lef) {
        cout << i << " " << j;
        return 0;
    }
    res = 1;
    for (long long k = 0; res < up; k++) {
        res += 2 * k + 1;
        j++;
    }
    if (n == up) {
        cout << "0" << " " << j;
        return 0;
    }
    res = 0;
    long long I;
    if (n < mid) {
        for (I = 0; res < n; I++) {
            res = up + 1 + I;
        }
        cout << I << " " << j;
        return 0;
    }
    else if (n > mid) {
        res = 0;
        long long J;
        for (J = 0; res > n; J++) {
            res = lef - 1 - J;
        }
        cout << i << " " << J;
        return 0;
    }
    if (n == mid) {
        cout << i << " " << j;
    }
}
