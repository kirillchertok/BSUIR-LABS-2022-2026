#include <iostream>
using namespace std;
int main()
{
    long long a, n,sum=0,x,b=0;
    cin >> a >> n;
    switch (n) {
    case 1:
        // с импользованием цикл            
        for (x=1; b+2 <= a; x++) {
            b = 2 * x;
            sum += b;
        }
        cout << "sum = " << sum;
    break;
    case 2:
        // без использования цикла
        if (a % 2 == 0) {
            n = ((a - 2) / 2) + 1;
            sum = ((2 + a) / 2) * n;
            cout << "sum = " << sum;
        }
        else if (a % 2 == 1) {
            n = (((a-1) - 2) / 2) + 1;
            sum = ((2 + (a-1)) / 2) * n;
            cout << "sum = " << sum;
        }
    }

}

