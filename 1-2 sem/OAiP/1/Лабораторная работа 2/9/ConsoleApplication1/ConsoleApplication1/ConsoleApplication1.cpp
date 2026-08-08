// ConsoleApplication1.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.


#include <iostream>
#include <cmath>
using namespace std;
int main()
{
	long double a,d, x, y,z,pi=3.141592,f=0;
	long long n;
	cin >> a >> d >> z >> n;
	if (z > 0) {
		x = -3*z;
		cout << "x = " << x << "\n";
	}
	else if(z<=0){
		x = z*z;
		cout << "x = " << x << "\n";
	}
	switch (n) {
	case 1:
		f = 2 * x;
		cout << "f(x) = " << f << "\n";
		break;
	case 2:
		f = pow(x, 3);
		cout << "f(x) = " << f << "\n";
		break;
	case 3:
		f = x / 3;
		cout << "f(x) = " << f << "\n";
		break;
	}
	y = 2 * f * int(a * sin(x * pi / 180) + d * exp(-(x + 3)));
	cout << " y = " << y;
}


