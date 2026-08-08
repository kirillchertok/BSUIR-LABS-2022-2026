#include <iostream>
#include <iomanip>
#include <cmath>
using namespace std;
int main()
{
    long double f, a, b,pi=3.141592;
    a = 30;
    cout << sin(a*pi/180)<<"\n";
    b = 0.5;
    cout << asin(b)*180/pi<< "\n";
    cout << sin(asin(b)) << " " << pi / 2;
    
}