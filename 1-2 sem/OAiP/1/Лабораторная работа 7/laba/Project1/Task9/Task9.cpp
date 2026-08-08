#include <iostream>
using namespace std;
//int main()
//{
//    int bochka;
//    int rab1 = 0;
//    int rab2 = 0;
//    int rab3 = 0;
//    int rab4 = 0;
//    int rab5 = 0;
//    int barrel = 1;
//    int res = 0;
//    double death = 0;
//    cin >> bochka;
//    double time = 0;
//    for(int i = 0; i <= 48; i++)
//    {
//        time = time + 0.5;
//        rab1 = barrel;
//        if (barrel == bochka)
//        {
//            /*death = time + 24;*/
//            res = 1;
//            death = time;
//        }
//        barrel++;
//        rab2 = barrel;
//        if (barrel == bochka)
//        {
//            /*death = time + 24;*/
//            res = 2;
//            death = time;
//        }
//        barrel++;
//        rab3 = barrel;
//        if (barrel == bochka)
//        {
//            /*death = time + 24;*/
//            res = 3;
//            death = time;
//        }
//        barrel++;
//        rab4 = barrel;
//        if (barrel == bochka)
//        {
//            /*death = time + 24;*/
//            res = 4;
//            death = time;
//        }
//        barrel++;
//        rab5 = barrel;
//        if (barrel == bochka)
//        {
//            /*death = time + 24;*/
//            res = 5;
//            death = time;
//        }
//        barrel++;
//    }
//    int hueta;
//    hueta = ((death - 0.5) / 0.5) * 5 + res;
//    cout << hueta;
//}



//int main()
//{
//	int bochka;
//	cin >> bochka;
//	int deadrab;
//	deadrab = bochka % 5;
//	long double timedeath;
//	int dayn;
//	dayn = ((bochka - 1)/ 5) + 1;
//	timedeath = (dayn * 0.5) - 0.5;
//	int i = 0;
//	long double time = -0.5;
//	long double rab1 = -0.5;
//	long double rab2 = -0.5;
//	long double rab3 = -0.5;
//	long double rab4 = -0.5;
//	long double rab5 = -0.5;
//	int bochakagovna = 0;
//	while(time <= 24)
//	{
//		time = time + 0.5;
//		rab1 = time;
//		if (rab1 == timedeath && deadrab == 1)
//		{
//			bochakagovna = i + 1;
//			break;
//		}
//		i++;
//		rab2 = time;
//		if (rab2 == timedeath && deadrab == 2)
//		{
//			bochakagovna = i + 1;
//			break;
//		}
//		i++;
//		rab3 = time;
//		if (rab3 == timedeath && deadrab == 3)
//		{
//			bochakagovna = i + 1;
//			break;
//		}
//		i++;
//		rab4 = time;
//		if (rab4 == timedeath && deadrab == 4)
//		{
//			bochakagovna = i + 1;
//			break;
//		}
//		i++;
//		rab5 = time;
//		if (rab5 == timedeath && deadrab == 0)
//		{
//			bochakagovna = i + 1;
//			break;
//		}
//		i++;
//	}
//	cout << deadrab << endl;
//	cout << timedeath << endl;
//	cout << time << endl;
//	cout << bochakagovna;
//}

#include <iostream>
using namespace std;
int main()
{
    int bochka;
    cin >> bochka;
    int num = 0;
    int zxc;
    bochka = bochka - 1;
    const int size = 240;
    string barrels[size];
    for (int i = 0; i < 240; i++) // O(n)
    {
        num = i + 1;
        while (num / 3 > 0) // O(n^2)
        {
            zxc = num % 3;
            if (zxc == 0)
            {
                barrels[i].push_back('0');
            }
            if (zxc == 1)
            {
                barrels[i].push_back('1');
            }
            if (zxc == 2)
            {
                barrels[i].push_back('2');
            }
            num = num / 3;
        }
        if (num == 0)
        {
            barrels[i].push_back('0');
        }
        if (num == 1)
        {
            barrels[i].push_back('1');
        }
        if (num == 2)
        {
            barrels[i].push_back('2');
        }
        while (barrels[i].size() < 5) // O(n^2)
        {
            barrels[i].push_back('0');
        }
        reverse(barrels[i].begin(), barrels[i].end());
    }
    for (int i = 0; i < 240; i++) // O(n)
    {
        cout << barrels[i] << "   " << i + 1;
        cout << endl;
    }
    cout << "=======================================================" << endl;
    int g = 0;
    int arr_1[5]{};
    for (int i = 0; i < 5; i++)
    {
        arr_1[i] = -1;
    }
    int i = 0;
    for (int j = 0; j < 5; j++) // O(n)
    {
        if (barrels[bochka][j] == '0')
        {
            g++;
            arr_1[i] = j;
            i++;
        }
    }
    int b = 0;
    int t = 0;
    int kolvo = 0;
    const int arrsize = 240;
    int arr[arrsize]{};
    for (int i = 0; i < 240; i++) // O(n)
    {
        for (int j = 0; j < 5; j++) // O(n)
        {
            if (barrels[i][j] == '0')
            {
                t++;
            }
        }
        if (t == g)
        {
            for (int j = 0; j < 5; j++) // O(n^2)
            {
                if (barrels[i][j] == barrels[bochka][j] && barrels[bochka][j] == '0')
                {
                    b++;
                }
            }
            if (b == g)
            {
                arr[kolvo] = i;
                kolvo++;
            }
            b = 0;
        }
        t = 0;
    }
    cout << "---------------" << endl;
    for (int i = 0; i < 5; i++)
    {
        cout << "V pervii den " << i + 1 << " rab pil bochki" << endl;
        for (int j = 0; j < 240; j++)
        {
            if (barrels[j][i] == '0')
            {
                cout << j + 1 << " ";
            }
        }
        cout << endl <<  "---------------" << endl;
    }
    cout << "V pervii den ymerli rabi ";
    for (int i = 0; i < 5; i++)
    {
        if (arr_1[i] != -1)
        {
            cout << arr_1[i] + 1 << " ";
        }
    }
    cout << endl;
    cout << "Sledovatelno nam potencialno podxodiat bochki pod nomerom" << endl;
    int zxc_1=0;
    for (int i = 0; i < 240; i++)
    {
        if (arr[i] != 0)
        {
            zxc_1++;
        }
    }
    cout << endl << zxc_1 << endl;
    for (int i = 0; i < kolvo; i++) // O(n)
    {
        cout << barrels[arr[i]] << " " << arr[i] + 1 << endl;
    }
    cout << "=======================================================" << endl;
    cout << "---------------" << endl;
    for (int i = 0; i < 5; i++)
    {
        cout << "Vo vtoroi den " << i + 1 << " rab pil bochki" << endl;
        for (int j = 0; j < zxc_1; j++)
        {
            if (barrels[arr[j]][i] == '1')
            {
                cout << arr[j] + 1 << " ";
            }
        }
        cout << endl << "---------------" << endl;
    }
    cout << "Teper v zavisimosti ot togo kakoi rab(radi) ymer(ymerli) opredelim kakaia bochka otravlena" << endl;
    int res = 0;
    int go = 0;
    int arr_2[5]{};
    for (int i = 0; i < 5; i++)
    {
        arr_2[i] = -1;
    }
    int lox = 0;
    for (int j = 0; j < 5; j++) // O(n)
    {
        if (barrels[bochka][j] == '1')
        {
            arr_2[lox] = j;
            go++;
            lox++;
        }
    }
    cout << "Vo vtoroi den ymerli" << endl;
    for (int i = 0; i < 5; i++)
    {
        if (arr_2[i] != -1)
        {
            cout << arr_2[i] << " ";
        }
    }
    cout << endl;
    int go1 = 0;
    int m = 0;
    for (int i = 0; i < kolvo; i++) // O(n)
    {
        for (int u = 0; u < 5; u++) // O(n^2)
        {
            if (barrels[arr[i]][u] == '1')
            {
                go1++;
            }
        }
        if (go1 == go)
        {
            for (int j = 0; j < 5; j++) // O(n^2)
            {
                if (barrels[arr[i]][j] == barrels[bochka][j] && barrels[bochka][j] == '1')
                {
                    m++;
                }
            }
            if (m == go)
            {
                res = arr[i];
            }
            m = 0;
        }
        go1 = 0;
    }
    cout << res + 1;
}
