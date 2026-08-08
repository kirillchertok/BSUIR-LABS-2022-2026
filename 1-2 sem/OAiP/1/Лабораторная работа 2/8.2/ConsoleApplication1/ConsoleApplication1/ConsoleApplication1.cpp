#include <iostream>
#include <cmath>
#include <conio.h>

using namespace std;

int main() {
	setlocale(LC_ALL, "russian");
	int n = 1;
	long double a, b, c, p, q, x1, x2, x3, x4, X1, X2, t1, t2;
	while (n != 0)
	{
		cout << "Выберите уравнение:" << endl;
		cout << " 1) ax^4 + bx^2 + c = 0" << endl;
		cout << " 2) ax^4 + bx^3 + cx^2 + bx + a = 0" << endl;
		cout << " 3) x^3 + px + q = 0" << endl;
		cout << "Введите 0 чтобы выйти." << endl;
		cin >> n;
		while (n != 1 && n != 2 && n != 3 && n != 0)
		{
			if (n != 1 && n != 2 && n != 3) {
				system("cls");
				cout << "Выберите одно из трёх уравнений!" << endl;
				cout << " 1) ax^4 + bx^2 + c = 0" << endl;
				cout << " 2) ax^4 + bx^3 + cx^2 + bx + a = 0" << endl;
				cout << " 3) x^3 + px + q = 0" << endl;
				cout << "Введите 0 чтобы выйти." << endl;
				cin >> n;
			}
		}
		if (n == 0) break;
		cout << endl;
		system("cls");
		if (n == 1)
		{
			cout << "Выбрано уравнение ax^4 + bx^2 + c = 0" << endl;
		}
		if (n == 2)
		{
			cout << "Выбрано уравнение ax^4 + bx^3 + cx^2 + bx + a = 0" << endl;
		}
		if (n == 3)
		{
			cout << "Выбрано уравнение x^3 + px + q = 0" << endl;
		}
		cout << "Введите коэффиценты:" << endl;
		switch (n)
		{
		case 1:
			cout << "a = ";
			cin >> a;
			cout << "b = ";
			cin >> b;
			cout << "c = ";
			cin >> c;
			cout << endl;
			if (a == 0 && c == 0 && b == 0)
			{
				cout << "х - любое число";
				cout << endl;
				break;
			}
			if (a == 0 && b == 0)
			{
				cout << "Корней нет";
				cout << endl;
				break;
			}
			if (a == 0 && c == 0)
			{
				cout << "x = 0";
				cout << endl;
				break;
			}
			if (b == 0 && c == 0)
			{
				cout << "x = 0";
				cout << endl;
				break;
			}
			if (b == 0)
			{
				if ((-c / a) < 0)
				{
					cout << "Корней нет";
					cout << endl;
					break;
				}
				cout << "x = " << -powl((-c / a), 1.0 / 4.0) << endl;
				cout << "x = " << powl((-c / a), 1.0 / 4.0) << endl;
				break;
			}
			if (a == 0)
			{
				if ((-c / b) < 0)
				{
					cout << "Корней нет";
					cout << endl;
					break;
				}
				cout << "x = " << sqrt(-c / b) << endl << "x = " << -sqrt(-c / b);
				cout << endl;
				break;
			}
			if (c == 0)
			{
				if ((-b / a) < 0)
				{
					cout << "x = 0";
					cout << endl;
					break;
				}
				cout << "x = 0" << endl;
				cout << "x = " << sqrt(-b / a) << endl;
				cout << "x = " << -sqrt(-b / a) << endl;
				break;
			}
			if ((pow(b, 2) - 4 * a * c) < 0)
			{
				cout << "Корней нет";
				cout << endl;
				break;
			}
			X1 = (-b - sqrt(pow(b, 2) - 4 * a * c)) / (2 * a);
			X2 = (-b + sqrt(pow(b, 2) - 4 * a * c)) / (2 * a);
			if (X1 == X2 && X1 >= 0 && X2 >= 0)
			{
				x1 = -(sqrt(X1));
				x2 = sqrt(X1);
				cout << "x = " << x1 << endl << "x = " << x2 << endl;
				break;
			}
			if (X1 >= 0)
			{
				x1 = -(sqrt(X1));
				x2 = sqrt(X1);
				cout << "x = " << x1 << endl << "x = " << x2 << endl;
			}
			if (X2 >= 0)
			{
				x3 = -sqrt(X2);
				x4 = sqrt(X2);
				cout << "x = " << x3 << endl << "x = " << x4;
				cout << endl;
			}
			if (X1 < 0 && X2 < 0)
			{
				cout << "Корней нет";
				cout << endl;
				break;
			}
			break;
		case 2:
			cout << "a = ";
			cin >> a;
			cout << "b = ";
			cin >> b;
			cout << "c = ";
			cin >> c;
			cout << endl;
			if (a == 0 && c == 0 && b == 0)
			{
				cout << "x - любое число";
				cout << endl;
				break;

			}
			if (b == 0 && a == 0)
			{
				cout << "x = 0";
				cout << endl;
				break;
			}
			if (b == 0 && c == 0)
			{
				cout << "Корней нет";
				cout << endl;
				break;
			}
			if (a == 0 && c == 0)
			{
				cout << "x = 0";
				cout << endl;
				break;
			}
			if (a == 0)
			{
				if ((pow(c, 2) - 4 * pow(b, 2)) < 0)
				{
					cout << "x = 0";
					cout << endl;
					break;
				}
				cout << "x = 0" << endl;
				if (((-c + sqrt(pow(c, 2) - 4 * pow(b, 2))) / (2 * b)) == (-(c + sqrt(pow(c, 2) - 4 * pow(b, 2))) / (2 * b)))
				{
					cout << "x = " << (-c + sqrt(pow(c, 2) - 4 * pow(b, 2))) / (2 * b) << endl;
					break;
				}
				cout << "x = " << (-c + sqrt(pow(c, 2) - 4 * pow(b, 2))) / (2 * b) << endl;
				cout << "x = " << -(c + sqrt(pow(c, 2) - 4 * pow(b, 2))) / (2 * b) << endl;
				cout << endl;
				break;
			}
			if (b == 0)
			{
				if ((-2 * c * a + 2 * sqrt(powl(c, 2) - 4 * powl(a, 2)) * a) > 0)
				{
					cout << "x = " << -(sqrt(-2 * c * a + 2 * sqrt(powl(c, 2) - 4 * powl(a, 2)) * a)) / (2 * a) << endl;
					cout << "x = " << (sqrt(-2 * c * a + 2 * sqrt(powl(c, 2) - 4 * powl(a, 2)) * a)) / (2 * a) << endl;
				}
				if ((-2 * c * a - 2 * sqrt(powl(c, 2) - 4 * powl(a, 2)) * a) > 0)
				{
					cout << "x = " << -(sqrt(-2 * c * a - 2 * sqrt(powl(c, 2) - 4 * powl(a, 2)) * a)) / (2 * a) << endl;
					cout << "x = " << (sqrt(-2 * c * a - 2 * sqrt(powl(c, 2) - 4 * powl(a, 2)) * a)) / (2 * a) << endl;
					cout << endl;
					break;
				}
				cout << "Корней нет";
				cout << endl;
				break;
			}

			if ((pow(b, 2) + 8 * pow(a, 2) - 4 * a * c) >= 0)
			{
				t1 = (-b + sqrt(pow(b, 2) + 8 * pow(a, 2) - 4 * a * c)) / (2 * a);
				t2 = -(b + sqrt(pow(b, 2) + 8 * pow(a, 2) - 4 * a * c)) / (2 * a);

			}
			else
			{
				cout << "корней нет" << endl;
				break;
			}
			if ((pow(t1, 2) - 4) >= 0)
			{
				x1 = (t1 - sqrt(pow(t1, 2) - 4)) / 2;
				x3 = (t1 + sqrt(pow(t1, 2) - 4)) / 2;
				if (x1 == x3)
				{
					cout << "x = " << x1;
					cout << endl;
				}
				else {
					cout << "x = " << x1 << endl << "x = " << x3 << endl;
				}
			}
			if ((pow(t2, 2) - 4) >= 0)
			{
				x2 = (t2 - sqrt(pow(t2, 2) - 4)) / 2;
				x4 = (t2 + sqrt(pow(t2, 2) - 4)) / 2;
				if (x2 == x4)
				{
					cout << "x = " << x2;
					cout << endl;
					break;
				}
				cout << "x = " << x2 << endl << "x = " << x4;
				cout << endl;
				break;
			}
			if (((pow(t1, 2) - 4) < 0))
			{
				cout << "корней нет";
				cout << endl;
				break;
			}
		case 3:
			long double d1, h;
			cout << "p = ";
			cin >> p;
			cout << "q = ";
			cin >> q;
			cout << endl;
			if (q == 0 && p == 0)
			{
				cout << "x = 0" << endl;
				break;
			}
			d1 = pow(q / 2, 2) + pow(p / 3, 3);
			if (d1 < 0)
			{
				if (q > 0)
				{
					h = atan(sqrt(-d1) / (-q / 2)) + acos(-1);
					x1 = 2 * sqrt(-p / 3) * cos(h / 3);
					x2 = 2 * sqrt(-p / 3) * cos(h / 3 + (2 * acos(-1) / 3));
					x3 = 2 * sqrt(-p / 3) * cos(h / 3 + (4 * acos(-1) / 3));
					cout << "x = " << x1 << endl;
					cout << "x = " << x2 << endl;
					cout << "x = " << x3 << endl;
					break;
				}
				if (q < 0)
				{
					h = atan(sqrt(-d1) / (-q / 2));
					x1 = 2 * sqrt(-p / 3) * cos(h / 3);
					x2 = 2 * sqrt(-p / 3) * cos(h / 3 + (2 * acos(-1) / 3));
					x3 = 2 * sqrt(-p / 3) * cos(h / 3 + (4 * acos(-1) / 3));
					cout << "x = " << x1 << endl;
					cout << "x = " << x2 << endl;
					cout << "x = " << x3 << endl;
					break;
				}
				if (q == 0)
				{
					h = acos(-1) / 2;
					x1 = 2 * sqrt(-p / 3) * cos(h / 3);
					x2 = 2 * sqrt(-p / 3) * cos(h / 3 + (2 * acos(-1) / 3));
					cout << "x = " << x1 << endl;
					cout << "x = " << x2 << endl;
					cout << "x = 0";
					cout << endl;
					break;
				}
			}
			if (d1 > 0)
			{
				x1 = cbrt(-q / 2 + sqrt(d1)) + cbrt(-q / 2 - sqrt(d1));
				cout << "x = " << x1 << endl;
				break;
			}
			if (d1 == 0)
			{
				x1 = 2 * cbrt(-q / 2);
				x2 = 2 * -cbrt(-q / 2);
				cout << "x = " << x1 << endl;
				cout << "x = " << x2 << endl;
				break;
			}
		case 0:
			system("cls");
			return 0;
		}
		cout << endl << "Нажмите любую клавишу для продолжения" << endl;
		_getch();
		system("cls");
	}
}