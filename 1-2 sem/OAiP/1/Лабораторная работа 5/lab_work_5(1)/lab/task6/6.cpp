#include <iostream>
using namespace std;
long long solve(long long n)
{
    long long t = n % 10;
    if (n == 0)
    {
        return 0;
    }
    return t * (1 + t) / 2 + (n / 10) * 45 + solve(n / 10);
}
long long solve1(long long n, long long m)
{
    return solve(m) - solve(n - 1);
}
int main()
{
    /*int n;
    cin >> n;
    long long** arr = new long long* [n];
    for (int i = 0; i < n; i++)
    {
        arr[i] = new long long[2];
    }*/
    /*long long arr[4][2]{};
    for (int i = 0; i < 4; i++)
    {
        for (int j = 0; j < 2; j++)
        {
            cin >> arr[i][j];
        }
    }
    for (int i = 0; i < 3; i++)
    {
        cout << solve1(arr[i][0], arr[i][1]) << endl;
    }*/
    long long p;
    long long q;
    long long res;
    while (cin >> p >> q) {
        if (p < 0 && q < 0)
        {
            break;
        }
        res = solve1(p,q);
        cout << res << endl;
    }
}