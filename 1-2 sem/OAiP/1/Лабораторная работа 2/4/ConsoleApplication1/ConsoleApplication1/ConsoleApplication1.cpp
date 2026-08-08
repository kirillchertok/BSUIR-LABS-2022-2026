#include <iostream>
using namespace std;
int main()
{
    double x, y ;
    int n;
    cin >> x >> y >> n;
    switch (n) {
    case 1:
        bool z;
        z = x > y;
        cout << "max = " << (z ? x : y);
        break;
    case 2:
        cout << "max = " << (x > y ? x : y);
    }
}