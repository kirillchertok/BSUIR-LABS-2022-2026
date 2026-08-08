#include <iostream>
using namespace std;
int function(int);
int contextmenu(int);
int main()
{
    setlocale(LC_ALL, "Rus");
    contextmenu(1);
    int zxc;
    cout << "Желаете начать ? Если да , введите 1 , иначе введите 2" << endl;;
    cin >> zxc;
    while (zxc == 1)
    {
        int rows_cols;
        cout << "Введите разменость матриц : " << endl;
        cin >> rows_cols;
        function(rows_cols);
        cout << "Желаете переввести значения ? Если да , введите 1 , иначе введите 2" << endl;;
        cin >> zxc;
    }
}