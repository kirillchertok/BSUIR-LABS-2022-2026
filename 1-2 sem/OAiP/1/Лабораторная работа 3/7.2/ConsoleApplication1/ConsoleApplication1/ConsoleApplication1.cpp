#include <iostream>
#include <iomanip>

using std::cout;
using std::cin;
using std::endl;
using std::setprecision;
using std::fixed;

const long double pi = 3.141592653589793238462643383279502884197169399375105820974944592307816406286208998628034825342117067982148086513282306647093844;

long double sinFx(long double sin_par)
{
    long double sinx = 0, res;
    int n;
    n = 1;
    res = sin_par;
    sinx = 0;
    while (res)
    {
        sinx = sinx + res;
        n++;
        res *= (-sin_par * sin_par / (2.0 * n - 1.0) / (2.0 * n - 2.0));
    }
    return sinx;
}
long double cosFx(long double cos_par)
{
    long double cosx = 1, res;
    int n = 0;
    res = 1.;
    cosx = 0.;
    while (res)
    {
        cosx = cosx + res;
        n++;
        res *= (-cos_par * cos_par / (2.0 * n - 1.0) / (2.0 * n));
    }
    return cosx;
}

long double lnFx(long double ln_par)
{
    long i = 0;
    long double lx, ex = 2.71828182845904523536028747135266249775724709369;
    if (ln_par < 0)
    {
        ln_par = -ln_par;
    }
    if (ln_par == 0)
    {
        return 2;
    }
    if (ln_par == 1)
    {
        return 0;
    }
    else if (ln_par > 3) {
        while (ln_par > 3)
        {
            ln_par /= ex;
            i++;
        }
    }
    else if (ln_par < 3)
    {
        while (ln_par < 3)
        {
            ln_par *= ex;
            i--;
        }
    }
    long double z = (ln_par + 1) / (ln_par - 1), s = 0, y, t = 1;
    long double step = ((ln_par - 1) * (ln_par - 1) / ((ln_par + 1) * (ln_par + 1)));
    long c = 1;
    while (c < 1e6)
    {
        z *= step;
        y = z / t;
        s += y;
        t += 2;
        c++;
    }
    lx = 2 * s + i;
    return lx;
}

long double minFx(long double sinx, long double cosx, long double ln)
{
    if (sinx <= cosx && sinx <= ln) {
        return 1;
    }
    else if (cosx <= sinx && cosx <= ln) {
        return 2;
    }
    else if (ln <= sinx && ln <= cosx) {
        return 3;
    }
}

int main() {
    cout << setprecision(20) << std::fixed;
    setlocale(LC_ALL, "Russian");
    int min;
    long double x, tri_arg, sinx, cosx, ln;
    cout << "Введите x:" << endl;
    cin >> x;
    tri_arg = fmod(x, pi * 2.);
    sinx = sinFx(tri_arg);
    cosx = cosFx(tri_arg);
    cout << "sin = " << sinx << endl;
    cout << "cos = " << cosx << endl;
    ln = lnFx(x);
    if (ln == 2) {
        cout << "ln|x| не определен в точке 0\n";
    }
    else {
        cout << "ln = " << ln << endl;
    }
    min = minFx(sinx, cosx, ln);
    if (min == 1) {
        cout << "min f(x) = sin(x) = " << sinx << endl;
    }
    if (min == 2) {
        cout << "min f(x) = cos(x) = " << cosx << endl;
    }
    if (min == 3) {
        cout << "min f(x) = ln(|x|) = " << ln << endl;
    }
}