#include <iostream>
#include <cmath>
using namespace std;
int main()
{
    /*int a0, i, d;
    a0 = 1;
    d = 3;
    for (int i = 1; i < 10; i++) {
        cout << a(i, a0, d) * pow(2,i )<< "\n";
    }*/
    long long a, s = 0, n;
    cout << "enter a = ";
    cin >> a;
    cout << "enter n = ";
    cin >> n;
        for (long long i = 1; i <= n; i++)
        {
            s += pow(2, i - 1) * pow(-1, i - 1) * a;
            //cout << s << "\n";
        }
        cout << s;
    
}

