#include <iostream>
#include <cmath>
using namespace std;

int main(){
	setlocale(LC_ALL, "Russian");
	long double s, x, n,pi=3.141592;
	cout << "Введите на сколько частей разделить область поиска корня = " ;
	cin >> n;
	x = -2;
	do {
		s = acos(exp(-1*(x+1)*(x+1)))+sin(x);
		x = x + n;
		cout << s << " " << x-n << "\n";
		if (abs(s) < abs(acos((exp(-1 * ((x + n) + 1) * ((x + n) + 1))))) + sin(x + n)) {
			cout << "min x = " << x << "\n";
			return 0;
		}
	} while (x < 2);
}