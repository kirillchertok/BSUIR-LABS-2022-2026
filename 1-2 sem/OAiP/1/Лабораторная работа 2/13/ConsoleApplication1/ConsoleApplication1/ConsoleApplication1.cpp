#include <iostream>
using namespace std;

int main() {
    setlocale(LC_ALL, "Russian");
    long long k;
    cin >> k;
    if (k < 0) {
        cout << "Incorrect input";
    }
    else {
        if (k % 10 == 0 || k == 0)
        {
            cout << "Мы нашли " << k << " грибов в лесу";
            return 0;
        }
        else {
            if (k > 1 && k < 5)
            {
                cout << "Мы нашли " << k << " гриба в лесу";
                return 0;
            }
            else {
                if (k > 4 && k < 21)
                {
                    cout << "Мы нашли " << k << " грибов в лесу";
                    return 0;
                }
                else {
                    if (k % 10 > 1 && k % 10 < 5 && k > 20)
                    {
                        cout << "Мы нашли " << k << " гриба в лесу";
                        return 0;
                    }
                    else {
                        if (k % 10 > 4 && k % 10 < 10)
                        {
                            cout << "Мы нашли " << k << " грибов в лесу";
                            return 0;
                        }
                        else {
                            if (k % 10 == 1)
                            {
                                cout << "Мы нашли " << k << " гриб в лесу";
                                return 0;
                            }
                        }
                    }
                }
            }
        }
    }
}