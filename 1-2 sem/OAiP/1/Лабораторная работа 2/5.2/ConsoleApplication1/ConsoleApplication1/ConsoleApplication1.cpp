#include <iostream>
#include <cmath>
#include <iomanip>

using namespace std;

int main() {
    cout.precision(22);
    double k, x, y,r=0;


    cin >> k;

    cin >> x;

    cin >> y;


    if (k > 0) {



        if (x >= 0 && y <= 0 && y <= k) {
            r = -y;
            cout << r << endl;
        }
        else if (x <= 0 && y >= 0 && y <= k)
        {
            r = -x;
            cout << r << endl;
        }
        else if (x >= k && y >= 0 && y <= k)
        {
            r = x - k;
            cout << r << endl;
        }
        else if (y >= k && x >= 0 && x <= k)
        {
            r = y - k;
            cout << r << endl;
        }
        else if (x < 0 && y > k)
        {
            r = sqrt(x * x + (y - k) * (y - k));
            cout << r << endl;
        }
        else if (x < 0 && y < 0)
        {
            r = sqrt(x * x + y * y);
            cout << r << endl;
        }
        else if (x > k && y > k)
        {
            r = sqrt((x - k) * (x - k) + (y - k) * (y - k));
            cout << r << endl;
        }
        else if (x > k && y < 0)
        {
            r = sqrt((x - k) * (x - k) + y * y);
            cout << r << endl;
        }





        else if (y <= x && y <= (k - x)) {
            r = y;
            cout << r << endl;
        }
        else if (y >= x && y <= (k - x)) {
            r = x;
            cout << r << endl;
        }
        else if (y >= x && y >= (k - x)) {
            r = -k + y;
            cout << r << endl;
        }
        else {
            r = -k + x;
            cout << r << endl;
        }
    }





    if (k < 0) {



        if (y <= k && x >= k && x < 0) {
            r = abs(y - k);
            cout << r << endl;
        }
        else if (x <= k && y >= k && y <= 0) {
            r = abs(x - k);
            cout << r << endl;
        }
        else if (x <= 0 && x >= k && y >= 0) {
            r = y;
            cout << r << endl;
        }
        else if (x >= 0 && y >= k && y <= 0) {
            r = x;
            cout << r << endl;
        }
        else if (y < k && x < k) {
            r = sqrt((x - k) * (x - k) + (y - k) * (y - k));
            cout << r << endl;
        }
        else if (y > 0 && x < k) {
            r = sqrt((x - k) * (x - k) + (y * y));
            cout << r << endl;
        }
        else if (y > 0 && x > 0) {
            r = sqrt((x * x) + (y * y));
            cout << r << endl;
        }
        else if (y < k && x>0) {
            r = sqrt((x * x) + (y - k) * (y - k));
            cout << r << endl;
        }




        else if (y <= x && y >= (k - x)) {
            r = -x;
            cout << r << endl;
        }
        else if (y >= x && y >= (k - x)) {
            r = -y;
            cout << r << endl;
        }
        else if (y <= (-k - x) && y <= x) {
            r = abs(-y+k);
            cout << r << endl;
        }
        else {
            r = abs(-x+k);
            cout << r << endl;
        }
    }


    if (k == 0) {
        cout << "the square doesn't exist";
    }

    return 0;
}
