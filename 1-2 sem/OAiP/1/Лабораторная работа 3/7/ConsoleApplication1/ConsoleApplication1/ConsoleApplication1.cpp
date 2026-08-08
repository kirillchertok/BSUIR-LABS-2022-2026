#include <iostream>
using namespace std;
const long double pi = 3.141592653589793;
/*long double fact(int n)
{
    int res=1, k=0;
    k = 2 * n - 1;
    while (k - 1 >= 1) {
        res *= k;
        k--;
    }
    return res;
}
long double factorial(long long n)
{
    long long res = 1, k = 0;
    k = 2 * n ;
    while (k - 1 >= 1) {
        res *= k;
        k--;
    }
    return res;
}
long double sinFx(long double x)
{
    long double sin=1,y;
    y = fmod(x, pi * 2.);
    int n = 1;
    while (n < 10)
    {
        sin += pow(-1, n-1) * (powl(y, 2 * n-1) / fact(n));
    }
    return sin;
}
long double cosFx(long double x)
{
    long double cos = 1,z,res;
    res = 1;
    cos = 0;
    for (long long n = 1; n <= 10; n++) {
        //x = fmod(x,pi * 2);
        z = fmod(x, pi * 2.);
        cos = res+cos;
        res = res * (pow(-1, n) * (powl(z, 2 * n) / factorial(n)));
    }
    return cos;
}
*/
long double lnFx(long double x)
{
    long double ln = 0;
    for (long long n = 1; n <= 3; n++) {
        ln += (pow(-1, n - 1) * (powl(abs(x) - 1, n) / n));
    }
    return ln;
}
int main()
{
    setlocale(LC_ALL, "Russian");
    long double x=3;
    //long long n=4;
    cout << lnFx(x);
    //cin >> x;
    /*y = fmod(x, pi * 2.);
    s1 = y;
    while(n < 10) {
        //x = fmod(x,pi * 2);
        //cout << y << " " << x << " " << fact(n) << " ";
        sinx = sinx + s1;
        n++;
        a = (2. * n - 1.0) / (2.0 * n - 2.0);
        s1 = s1*(-y*y / a) ;
    }
    cout << sinx << "\n";
    for (long long n = 1; n <= 10; n++) {
        //x = fmod(x,pi * 2);
        s2 +=(pow(-1, n ) * (powl(y, 2 * n ) / (2. * n - 1.0) / (2.0 * n)));
    }
    s2 = s2 + 1;
    cout << s2 << "\n";
    for (long long n = 1; n <= 10; n++) {
        s3 += (pow(-1, n - 1) * (powl(abs(x)-1, n) /n ));
    }
    cout << s3 << "\n";
    
    cout << sinFx(x) << "\n" << cosFx(x) << "\n" << lnFx(x) << "\n";
    if (sinFx(x) < cosFx(x) && sinFx(x) < lnFx(x)) {
        cout << " min is sin(x)" << "\n";
    }
    else if(cosFx(x) < sinFx(x) && cosFx(x) < lnFx(x)) {
        cout << " min is cos(x)" << "\n";
    }
    else if (lnFx(x) < sinFx(x) && lnFx(x) < cosFx(x)) {
        cout << " min is ln|x|" << "\n";
    }
    /*for (int n = 1; n < 10; n++)
    {
        cout << fact(n) << " ";
    }
    */
}


