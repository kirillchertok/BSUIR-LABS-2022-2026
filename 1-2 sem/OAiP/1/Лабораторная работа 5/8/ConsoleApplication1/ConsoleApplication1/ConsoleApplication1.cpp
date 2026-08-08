#include <iostream>
using namespace std;
long long solve(long long q)
{
    long long k = (q + 1) / 2;
    if (q == 0)
    {
        return 0;
    }
    return k * k + solve(q / 2);
}
int main()
{
    int n;
    cin >> n;
    long long* arr = new long long[n];
    for (int i = 0; i < n; i++)
    {
        cin >> arr[i];
    }
    for (int i = 0; i < n; i++)
    {
        if (i != n - 1)
        {
            cout << solve(arr[i]) << endl;
        }
        else if (i == n - 1)
        {
            cout << solve(arr[i]);
        }
    }
}

