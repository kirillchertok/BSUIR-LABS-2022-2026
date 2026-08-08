#include <iostream>
using namespace std;
int solve(int n)
{
    if (n % 10 > 0)
    {
        return n % 10;
    }
    if (n == 0)
    {
        return 0;
    }
    return solve(n / 10);
}
int solve1(int n, int m)
{
    int sum = 0;
    for (int i = n; i <= m; i++)
    {
        sum += solve(i);
    }
    return sum;
}
int main()
{
    int n;
    cin >> n;
    long long** arr = new long long*[n];
    for (int i = 0; i < n; i++)
    {
        arr[i] = new long long[2];
    }
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < 2; j++)
        {
            cin >> arr[i][j];
        }
    }
    for (int i = 0; i < n; i++)
    {
        cout << solve1(arr[i][0], arr[i][1]) << endl;
    }
}

