#include <iostream>
#include <iomanip>
#include <cmath>
using namespace std;
int main() {
    cout.precision(22);
    long double x, y, k, length1, length2, length3 = 0, length4 = 0, length5 = 0, length6 = 0,length7 = 0,length8 = 0, length9 = 0, length10, length11, length12, length13, length14;
    cin >> k >> x >> y;
    if (k > 0 && x >= k && y <=k && y > 0 ) {
    length1 = abs(x-k);
    cout << length1;
    }
    else if (k > 0 && x <= 0 && y <= k && y > 0) {
    length14 = abs(x);
    cout << length14;
    }
    else if ( (k > 0 && x <= 0 && y >= k) || (k > 0 && x >= k && y >= k) ) {
    length2 = sqrt(pow(x - k, 2) + pow(y - k, 2));
    cout << length2;
    }
    else if ( (k > 0 && x <= 0 && y <= 0) || (k > 0 && x <= k && y <= 0) ) {
    length3 = sqrt(pow(x - k, 2) + pow(y - k, 2));
    cout << length3;
    }
    else if (y >= k && k > 0 && x < k && x > 0) {
    length4 = abs(y - k);
    cout << length4;
    }
    else if (y <= 0 && k > 0 && x < k && x > 0) {
    length5 = abs(y);
    cout << length5;
    }
    else if (y < k && x < k && k > 0)
    {
    length6 = x;//2
    length7 = k - x;//7
    length8 = y;//3
    length9 = k - y;//6
    }
    else if (length6 <= length9 && length6 <= length7 && length6 <= length8) {
    cout << length6;
    }
    else if (length7 <= length6 && length7 <= length8 && length7 <= length9) {
    cout << length7;
    }
    else if (length8 <= length6 && length8 <= length7 && length8 <= length9){
    cout << length8;
    }
    else if (length9 <= length6 && length9 <= length7 && length9 <= length8) {
    cout << length9;
    }
    // k<0
    else if ( (k < 0 && y >= k && y <= 0 && x > 0 ) || (k < 0 && y >= k && y <= 0 && x > k )) {
    length10 = x;
    cout << length10;
    return 0;
    }
    else if ( (k < 0 && y >= 0 && x >= 0 )|| (x <= k && k < 0 && y >= 0) || (x <= k && k < 0 && y <= k) || (x <= 0 && k < 0 && y <= k) ) {
    length11 = sqrt(pow(x - k, 2) + pow(y - k, 2));
    cout << length11;
    }
    else if (k < 0 && x >= k && y > 0 && x <= 0) {
    length12 = y;
    cout << length12;
    }
    else if (k < 0 && x >= k && y > 0 && x <= 0) {
    length13 = abs(y - k);
    cout << length13;
    }
    return 0;
    }