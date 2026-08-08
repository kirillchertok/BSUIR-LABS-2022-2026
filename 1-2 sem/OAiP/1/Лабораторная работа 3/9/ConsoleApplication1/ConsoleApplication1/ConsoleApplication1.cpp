#include <iostream>
#include <cmath>
using namespace std;
long long a(long long i,long long a0,long long d)
{
    long long anum;
    anum = a0 + (i - 1) * d;
    return anum;
}
int main()
{
    /*int a0, i, d;
    a0 = 1;
    d = 3;
    for (int i = 1; i < 10; i++) {
        cout << a(i, a0, d) * pow(2,i )<< "\n";
    }*/
    long long a0, s = 0, n, an, d;
    cout << "enter a0 = ";
    cin >> a0;
    cout << "enter an = ";
    cin >> an;
    cout << "enetr d = ";
    cin >> d;
    n = ((an - a0) / d) + 1;
    cout << n << '\n';
    if (an != a0 + (n-1)*d )
    {
        cout << "error";
        return 0;
    }
    else
    {
        for (long long i = 1; i <= n; i++)
        {
            s += pow(2, i - 1) * pow(-1, i - 1) * a(i,a0,d);
            cout << s << "\n";
        }
        cout << s;
    }
}

