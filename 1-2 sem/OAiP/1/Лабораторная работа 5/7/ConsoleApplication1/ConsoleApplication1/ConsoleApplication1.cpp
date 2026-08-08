#include <iostream>
#include <cmath>
using namespace std;
unsigned long long solve(unsigned long long x, unsigned long long y, unsigned long long n)
{
    if (!y)
    {
        return 1;
    }
    if (y % 2 != 0)
    {
        return (x * solve((x * x) % n, y / 2, n)) % n;
    }
    return solve((x * x) % n, y / 2, n);
}
int main()
{
    int n;
    cin >> n;
    unsigned long long** arr = new unsigned long long* [n];
    for (int i = 0; i < n; i++)
    {
        arr[i] = new unsigned long long[3];
    }
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            cin >> arr[i][j];
        }
    }
    unsigned long long m = 1;
    unsigned long long result;
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < arr[i][2]; j++)
        {
            m *= 10;
        }
        result = solve(arr[i][0] % m, arr[i][1], m);
        cout <<"Case #" << i + 1 << " = " << result << endl;
        m = 1;
    }
    for (int i = 0; i < n; i++)
    {
        delete[] arr[i];
    }
    delete[] arr;
}
