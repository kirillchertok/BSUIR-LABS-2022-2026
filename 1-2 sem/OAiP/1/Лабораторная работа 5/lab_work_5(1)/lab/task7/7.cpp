#include <iostream>
#include <cmath>
using namespace std;
unsigned long long solve(unsigned long long x, unsigned long long y, unsigned long long n)
{
    if (y == 0)
    {
        return 1;
    }
    if (y % 2 != 0)
    {
        return (x * solve((x * x) % n, y / 2, n)) % n;
    }
    return solve((x * x) % n, y / 2, n);
}
int main() {
    int test = 1;
    unsigned long long k;
    unsigned long long t;
    unsigned long long n;
    unsigned long long result;
    unsigned long long m;
    while (cin >> k >> n >> t)
    {
        if (!k && !n && !t)
        {
            break;
        }
        m = 1;
        for (int i = 0; i < t; i++)
        {
            m *= 10;
        }
        result = solve(k % m, n, m);
        cout << "Case #" << test++ << ": " << result << endl;
    }
    return 0;
}
