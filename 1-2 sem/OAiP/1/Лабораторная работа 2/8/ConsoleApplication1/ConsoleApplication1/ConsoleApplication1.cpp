#include <iostream>
#include <cmath>
#include <iomanip>
using namespace std;
int main()
{
    long double a, b, c, p, q, t = 0, D, t1 = 0, t2 = 0, x1 = 0, x2, x3, x4, a1, b1, c1, x6 = 0, x7 = 0, x8 = 0, x5 = 0, D1 = 0, D2 = 0, D3=0, D4=0, t3 = 0, t4 = 0, Q, x9 = 0, pi = 3.141592, P, W,f=0,x10,x11,x12,x13,x14,A,B;
    int n;
    cin >> n;
    switch (n) {
    case 1:
        //7.1
        cin >> a >> b >> c;
        if  (c == 0 && b < 0 && a > 0) {
            x1 = -sqrt(-b);
            x2 = sqrt(-b);
            x3 = 0;
            cout << x1 << "\n" << x2 << "\n" << x3;
        }
        if (c == 0 && b > 0 && a > 0) {
            cout << "x = 0";
        }
        if (c == 0 && a < 0 && b > 0) {
            x1 = -sqrt(b);
            x2 = sqrt(b);
            x3 = 0;
            cout << x1 << "\n" << x2 << "\n" << x3;
        }
        if (c == 0 && a < 0 && b < 0) {
            cout << "x = 0";
        }
        if (a == 0 && b == 0 && c == 0) {
            cout << " x = any numder ";
            break;
        }
        else if (a == 0 && b == 0) {
            cout << " there is no solution 1 ";
            break;
        }
        else if ((a == 0 && c == 0) || (b == 0 && c == 0)) {
            cout << " x = 0 ";
                break;
        }
        else if (b == 0) {
            if ((-c / a) < 0) {
                cout << " there is no solution 2 ";
                break;
            }
            else {
                x1 = -powl((-c / a), 1.0 / 4.0);
                x2 = powl((-c / a), 1.0 / 4.0);
                cout << x1 << "\n" << x2 << "\n";
                break;
            }

        }
        D = b * b - 4 * a * c;
        if (D < 0) {
            cout << "error";
            return 0;
        }
        else {
            t1 = (-b + sqrt(D)) / (2 * a);
            t2 = (-b - sqrt(D)) / (2 * a);
        }
        if (t1 < 0 && t2 < 0) {
            cout << "there is no solution 3";
            return 0;
        }
        else if (t1 < 0 && t2 > 0) {
            x3 = sqrt(t2);
            x4 = -(sqrt(t2));
            cout << x3 << "\n" << x4 << "\n";
            return 0;
        }
        else if (t2 < 0 && t1 > 0) {
            x1 = sqrt(t1);
            x2 = -(sqrt(t1));
            cout << x1 << "\n" << x2 << "\n";
            return 0;
        }
        else if (t1 > 0 && t2 > 0) {
            x1 = sqrt(t1);
            x2 = -sqrt(t1);
            x3 = sqrt(t2);
            x4 = -sqrt(t2);
            cout << x1 << "\n" << x2 << "\n" << x3 << "\n" << x4;
            return 0;
        }
        break;
    case(2):
        //7.2
        cin >> a1 >> b1 >> c1;
        if (a1 == 0 && b1 == 0 && c1 == 0) {
            cout << " x = any numder ";
            break;
        }
        else if (a1 == 0 && b1 == 0) {
            cout << " there is no solution 1 ";
            break;
        }
        else if ((a1 == 0 && c1 == 0) || (b1 == 0 && c1 == 0)) {
            cout << " x = 0 ";
            break;
        }
        if (a1 == 0)
        {
            if ((pow(c1, 2) - 4 * pow(b1, 2)) < 0)
            {
                cout << "x = 0" << "\n";
                break;
            }
           // cout << "x = 0" << endl;
            else if (((-c1 + sqrt(pow(c1, 2) - 4 * pow(b1, 2))) / (2 * b1)) == (-(c1 + sqrt(pow(c1, 2) - 4 * pow(b1, 2))) / (2 * b1)))
            {
                x5 = (-c1 + sqrt(pow(c1, 2) - 4 * pow(b1, 2))) / (2 * b1);
                cout << x5 << "\n";
                break;
            }
            x6 = (-c1 + sqrt(pow(c1, 2) - 4 * pow(b1, 2))) / (2 * b1);
            x7 = -(c1 + sqrt(pow(c1, 2) - 4 * pow(b1, 2))) / (2 * b1);
            cout << x6 << "\n" << x7 << "\n";
            break;
        }
        if (b1 == 0)
        {
            if ((-2 * c1 * a1 + 2 * sqrt(powl(c1, 2) - 4 * powl(a1, 2)) * a1) > 0)
            {
                x5 = -(sqrt(-2 * c1 * a1 + 2 * sqrt(powl(c1, 2) - 4 * powl(a1, 2)) * a1)) / (2 * a1);
                x6 = (sqrt(-2 * c1 * a1 + 2 * sqrt(powl(c1, 2) - 4 * powl(a1, 2)) * a1)) / (2 * a1);
                cout << x5 << "\n" << x6 << "\n";
            }
            if ((-2 * c1 * a1 - 2 * sqrt(powl(c1, 2) - 4 * powl(a1, 2)) * a1) > 0)
            {
                x7 = -(sqrt(-2 * c1 * a1 - 2 * sqrt(powl(c1, 2) - 4 * powl(a1, 2)) * a1)) / (2 * a1);
                x8 = (sqrt(-2 * c1 * a1 - 2 * sqrt(powl(c1, 2) - 4 * powl(a1, 2)) * a1)) / (2 * a1);
                cout << x7 << "\n" << x8 << "\n";
                break;
            }
            else
                cout << "there is no solution";
            break;
        }
        else {
            D1 = pow(b1, 2) - 4 * a1 * (c1 - 2 * a1);
            if (D1 < 0) {
                cout << "ERROR 2";
                return 0;
            }
            else if (D1 >= 0) {
                t3 = (-b1 + sqrt(D1)) / (2 * a1);
                t4 = (-b1 - sqrt(D1)) / (2 * a1);
                D4 = pow(t4, 2) - 4;
                D3 = pow(t3, 2) - 4;
            }
            if (t3 <= 0 && t4 <= 0 && D4 >= 0 && D3 <= 0) {
                x7 = (t4 + sqrt(D4)) / 2;
                x8 = (t4 - sqrt(D4)) / 2;
                if (x7 == 0 || x8 == 0) {
                    cout << "ERROR 7";
                    return 0;
                }
                else
                    cout << x7 << "\n" << x8 << "\n";
                return 0;
            }
            else if (t3 <= 0 && t4 <= 0 && D4 <= 0 && D3 >= 0) {
                x5 = (t3 + sqrt(D3)) / 2;
                x6 = (t3 - sqrt(D3)) / 2;
                if (x5 == 0 || x6 == 0) {
                    cout << "ERROR 7";
                    return 0;
                }
                else
                    cout << x5 << "\n" << x6 << "\n";
                return 0;
            }
            else if (t3 <= 0 && t4 >= 0 && D4 >= 0) {
                x7 = (t4 + sqrt(D4)) / 2;
                x8 = (t4 - sqrt(D4)) / 2;
                if (x7 == 0 || x8 == 0) {
                    cout << "ERROR 7";
                    return 0;
                }
                else 
                    cout << x7 << "\n" << x8 << "\n";                
                return 0;
            }
            else if (t4 <= 0 && t3 >= 0 && D3 >= 0) {
                x5 = (t3 + sqrt(D3)) / 2;
                x6 = (t3 - sqrt(D3)) / 2;
                if (x5 == 0 || x6 == 0) {
                    cout << "ERROR 6";
                    return 0;
                }
                else
                    cout << x5 << "\n" << x6 << "\n";
                return 0;

            }
            else if (t3 >= 0 && t4 >= 0) {
                if (D3 < 0 && D4 < 0) {
                    cout << "there is no decision";
                    return 0;
                }
                else if (D3 < 0 && D4 > 0) {
                    x7 = (t4 + sqrt(D4)) / 2;
                    x8 = (t4 - sqrt(D4)) / 2;
                    if (x7 == 0 || x8 == 0) {
                        cout << "ERROR 7";
                        return 0;
                    }
                    else
                        cout << x7 << "\n" << x8 << "\n";
                    return 0;
                }

                else if (D4 < 0 && D3 > 0) {
                    x5 = (t3 + sqrt(D3)) / 2;
                    x6 = (t3 - sqrt(D3)) / 2;
                    if (x5 == 0 || x6 == 0) {
                        cout << "ERROR 8";
                        return 0;
                    }
                    else
                        cout << x5 << "\n" << x6 << "\n";
                    return 0;
                }
                else if (D3 > 0 && D4 > 0) {
                    x5 = (t3 + sqrt(D3)) / 2;
                    x6 = (t3 - sqrt(D3)) / 2;
                    x7 = (t4 + sqrt(D4)) / 2;
                    x8 = (t4 - sqrt(D4)) / 2;
                }
                if (x5 == 0 || x6 == 0 || x7 == 0 || x8 == 0)
                    cout << "error 9";
                else {
                    cout << x5 << "\n" << x6 << "\n" << x7 << "\n" << x8;
                    return 0;
                }
            }
        }
        break;
    case(3):
        //7.3
        cin >> p >> q;
        Q = pow(q / 2, 2);
        P = pow(p / 3, 3);
        W = Q + P;
        if (W < 0) {
            if (q < 0) {
                f = atan((sqrt(-W) * 2) / (- q));
            }
            else if (q > 0) {
                f = atan(((sqrt(-W) * 2) / (-q)) + acos(-1));
            }
            else if (q == 0) {
                f = acos(-1) / 2;
                A = 2 * acos(-1) / 3;
                B = 4 * acos(-1) / 3;
                x9 = 2 * sqrt(-p / 3) * cos(f / 3);
                x10 = 2 * sqrt(-p / 3) * cos((f / 3) + A);
                cout << x9 << "\n" << x10 << "\n";
                return 0;
            }
            A = 2 * acos(-1) / 3;
            B = 4 * acos(-1) / 3;
            x9 = 2 * sqrt(-p / 3) * cos(f/ 3);
            x10 = 2 * sqrt(-p / 3) * cos((f / 3)+A);
            x11 = 2 * sqrt(-p / 3) * cos((f / 3)+B);
            cout << x9 << "\n" << x10 << "\n" << x11 << "\n";
        }
        else if (W > 0) {
            x12 = cbrt((- q / 2) + sqrt(W)) + cbrt((- q / 2) - sqrt(W));
            cout << x12 << "\n";
        }
        else if (W == 0) {
            x13 = 2 * cbrt(-q / 2);
            x14 = -1 * cbrt(-q / 2);
            cout << x13 << "\n" << x14 << "\n";
        }
        break;
    default:
        cout << "error , please write number from 1 to 3";

    }
}
