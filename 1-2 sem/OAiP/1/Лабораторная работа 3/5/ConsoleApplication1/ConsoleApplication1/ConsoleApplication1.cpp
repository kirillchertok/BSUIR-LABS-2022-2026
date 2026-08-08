#include <iostream>
#include <cmath>
using namespace std;
double Set(double x, int N)
{
    double s=0;
    int n = 1;
    for (n = 1; n <= N; n++)
    {
        s += pow(-1, n + 1) * (pow(x, 2 * n) / (2 * n * (2 * n - 1)));
    }
    return s;
}
int main()
{
    cout.precision(20);
    setlocale(LC_ALL, "Russian");
    long double  x=0, y,k;
    int N;
    cout << "Введите колличество членов прогрессии : ";
    cin >> N;
    cout << "Введите количество чисел, от которых считать функцию : ";
    cin >> k;
    for (int l = 1; l <= k; l++) {
        cout << "Введите значение x от 0.1 до 1 : ";
        cin >> x;
        if (x < 1 && x > 0.1) {
            y = (x * atan(x)) - log(sqrt(1 + x * x));
            cout << y << "\n";
            cout << Set(x, N) << "\n";
        }
        else {
            cout << "error , you write number which is bigger than 1 or smaller than 0.1";
            return 0;
        }
    }
    
}


