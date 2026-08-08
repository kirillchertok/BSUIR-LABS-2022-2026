

#include <iostream>
void func() {

}


using namespace std;
int main()
{
    setlocale(LC_ALL, "Russian");
    long double x1, x2, y1, y2, r, R, l=0;
    cin >> x1 >> y1 >> r >> x2 >> y2 >> R;
    if (x1 == x2 && y1 == y2) {
        if (r <= R) {
            cout << "Да";
            return 0;
        }
        else if (r >= R) {
            cout << "Да, но справедливо обратное для двух фигур";
            return 0;
        }
    }
    if (x1 != x2 && y1 != y2)
    {
        l = sqrt((x1 - x2) * (x1 - x2) + (y1 - y2) * (y1 - y2));
        if (R >= l + r && R > r) {
            cout << "Да";
            return 0;
        }
        else if (r >= l + R && r > R) {
            cout << "Да, но справедливо обратное для двух фигур";
            return 0;
        }
    }
    if (x1 == x2 || y1 == y2)
    {
        l = sqrt((x1 - x2) * (x1 - x2) + (y1 - y2) * (y1 - y2));
        if (R >= l + r && R > r) {
            cout << "Да";
            return 0;
        }
        else if (r >= l + R && r > R) {
            cout << "Да, но справедливо обратное для двух фигур";
            return 0;
        }
    }
    if (l < R + r && l > R && l > r)
    {
        cout << "Фигуры пересекаются";
    }
    else 
        cout << "Ни одно условие не выполнено";
}

