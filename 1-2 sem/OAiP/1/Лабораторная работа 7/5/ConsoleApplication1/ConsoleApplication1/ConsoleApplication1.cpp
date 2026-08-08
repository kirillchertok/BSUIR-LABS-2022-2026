#include <iostream>
using namespace std;
int main()
{
    int t;
    cin >> t;
    for (int i = 0; i < t; i++)
    {
        long long num;
        cin >> num;
        cout << (num + 1) / 10 << endl;
    }
}
