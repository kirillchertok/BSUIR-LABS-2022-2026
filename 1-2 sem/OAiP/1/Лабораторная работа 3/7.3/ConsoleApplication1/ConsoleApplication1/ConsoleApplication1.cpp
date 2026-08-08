#include <iostream>
#include <iomanip>
using namespace std;
long double pi = 3.141592;

long double sinFx(long double c)
{
    long double sinx, resault;
    int n;
    sinx = 0;
    n = 1;
    resault = c;
    while (resault) {
        sinx = sinx + resault;
        n++;
        resault *= (-c * c / (2.0 * n - 1.0) / (2.0 * n - 2.0));
    }
    return sinx;
}
long double cosFx(long double p)
{
    long double cosx, resault ;
    int n ;
    n = 0;
    cosx = 0.;
    resault = 1.;
    while (resault) {
        cosx = cosx + resault;
        n++;
        resault *= (-p * p / (2.0 * n - 1.0) / (2.0 * n));
    }
    return cosx;
}

long double lnFx(long double ln1)
{
    long w = 0;
    long double l = 0, e = 2.71828182;
    if (ln1 < 0)
    {
        ln1 = -ln1;
    }
    if (ln1 == 0)
    {
        return 2;
    }
    if (ln1 == 1)
    {
        return 0;
    }
    else if (ln1 > 3) {
        while (ln1 > 3)
        {
            ln1 /= e;
            w++;
        }
    }
    else if (ln1 < 3)
    {
        while (ln1 < 3)
        {
            ln1 *= e;
            w--;
        }
    }
    long double j = (ln1 + 1) / (ln1 - 1), q = 0, u, t = 1;
    long double step = ((ln1 - 1) * (ln1 - 1) / ((ln1 + 1) * (ln1 + 1)));
    long c = 1;
    while (c < 1e6)
    {
        j *= step;
        u = j / t;
        q += u;
        t += 2;
        c++;
    }
    l = 2 * q + w;
    return l;
}
int main() {
    setlocale(LC_ALL, "Russian");
    long double x, d;
    cout << "Введите x : ";
    cin >> x;
    d = fmod(x, pi * 2.);
    cout << sinFx(d) << "\n" << cosFx(d) << "\n" << lnFx(x) << "\n";
    if (sinFx(d) < cosFx(d) && sinFx(d) < lnFx(x)) {
        cout << " min is sin(x)" << "\n";
    }
    else if (cosFx(d) < sinFx(d) && cosFx(d) < lnFx(x)) {
        cout << " min is cos(x)" << "\n";
    }
    else if (lnFx(x) < sinFx(d) && lnFx(x) < cosFx(d)) {
        cout << " min is ln|x|" << "\n";
    }
}