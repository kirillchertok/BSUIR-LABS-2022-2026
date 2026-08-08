#include <iostream>
using namespace std;
int main() {
    long long W, H, w, h, x1, x2, y1, y2, distancew, distanceh, w1, h1;
    cin >> W >> H >> x1 >> y1 >> x2 >> y2 >> w >> h;
    w1 = x2 - x1;
    h1 = y2 - y1;
    if (w1 + w > W && h1 + h > H || W < w || H < h || W < w1 || H < h1) {
        cout << "-1";
        return 0;
    }
    if (w1 < W) {
        if (W - x2 >= w || x1 >= w) {
            distancew = 0;
        }
        else if (w - W + x2 <= w - x1) {
            distancew = w - W + x2;
        }
        else
            distancew = w - x1;
    }
    if (h1 < H) {
        if (h - y2 >= h || y1 >= h) {
            distanceh = 0;
        }
        else if (h - H + y2 <= h - y1) {
            distanceh = h - H + y2;
        }
        else distanceh = h - y1;
    }
    if (distancew == 0 && distanceh == 0) {
        cout << 0;
    }
    else if (distancew <= distanceh) {
        cout << distancew;
    }
    else cout << distanceh;

    return 0;
}

