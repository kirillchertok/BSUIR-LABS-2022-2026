#include <iostream>
#include <string>
using namespace std;
int main()
{
    string n;
    /*int ind;
    cin >> n;
    cin >> ind;
    cout << n[ind-1]*/;
    int index;
    int a = 0;
    int b = 0;
    int c = 0;
    int lenght = 0;
    bool zxc;
    cin >> n;
    cin >> index;
    //cout << n << endl;
    lenght = n.size();
    //cout << lenght;
    for (int i = 0; i < lenght; i++) {
        zxc = true;
        if (i == 0)
        {
            a++;
        }
        for (int q = 0; q < i; q++)
        {
            if (n[i] == n[q])
            {
                zxc = false;
            }
        }
        if (zxc && i) {
            a++;
        }
    }
    cout << a << endl;
    int* arr = new int[lenght];
    for (int i = lenght - 1 ; i > 0; i--)
    {
            arr[lenght - i - 1] = n[i];
    }
    /*for (int i = 0; i < lenght; i++)
    {
        cout << arr[i] << " ";
    }
    cout << endl;*/
    //b = n[index - 1];
    //cout << n[index - 1] << endl;
    for (int i = 0; i < lenght; i++)
    {
        if (arr[i] == n[index - 1])
       {
            cout << i << " ";
       }
    }
    cout << endl;
}
