
#include <iostream>
using namespace std;
int main()
{
    setlocale(LC_ALL, "Russian");
    long double r, p, q,s=0,pi=3.141592,r1=0;
    cin >> r >> p >> q;
    if (r == 0 || p == 0 || q == 0) {
        cout << "Ошибка";
    }
    else {
        s = p * p * sin(q * pi / 180);
        r1 = s / (2 * p);
    }
    if (r <= r1) {
        cout << "Да";
    }
    else if (r >= r1) {
        cout << "Нет";
    }
}


