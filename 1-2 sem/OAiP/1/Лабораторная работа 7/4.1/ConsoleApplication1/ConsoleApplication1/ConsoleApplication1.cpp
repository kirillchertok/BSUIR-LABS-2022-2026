    #include <iostream>
    using namespace std;
    int main()
    {
        int xz;
        cin >> xz;
       // if (xz >= 100)
       // {
            if (xz / 1000 == 1)
            {
                cout << "M";
            }
            if (xz / 1000 == 2)
            {
                cout << "MM";
            }
            if (xz / 1000 == 3)
            {
                cout << "MMM";
            }
            if ((xz % 1000) / 100 == 1)
            {
                cout << "C";
            }
            if ((xz % 1000) / 100 == 2)
            {
                cout << "CC";
            }
            if ((xz % 1000) / 100 == 3)
            {
                cout << "CCC";
            }
            if ((xz % 1000) / 100 == 4)
            {
                cout << "CD";
            }
            if ((xz % 1000) / 100 == 5)
            {
                cout << "D";
            }
            if ((xz % 1000) / 100 == 6)
            {
                cout << "DC";
            }
            if ((xz % 1000) / 100 == 7)
            {
                cout << "DCC";
            }
            if ((xz % 1000) / 100 == 8)
            {
                cout << "DCCC";
            }
            if ((xz % 1000) / 100 == 9)
            {
                cout << "CM";
            }
       // }
       // if (xz >= 10)
       // {
            if ((xz % 100) / 10 == 1)
            {
                cout << "X";
            }
            if ((xz % 100) / 10 == 2)
            {
                cout << "XX";
            }
            if ((xz % 100) / 10 == 3)
            {
                cout << "XXX";
            }
            if ((xz % 100) / 10 == 4)
            {
                cout << "XL";
            }
            if ((xz % 100) / 10 == 5)
            {
                cout << "L";
            }
            if ((xz % 100) / 10 == 6)
            {
                cout << "LX";
            }
            if ((xz % 100) / 10 == 7)
            {
                cout << "LXX";
            }
            if ((xz % 100) / 10 == 8)
            {
                cout << "LXXX";
            }
            if ((xz % 100) / 10 == 9)
            {
                cout << "XC";
            }
       // }
       // if (xz > 0)
      //  {
            if (xz % 10 == 1)
            {
                cout << "I";
            }
            if (xz % 10 == 2)
            {
                cout << "II";
            }
            if (xz % 10 == 3)
            {
                cout << "III";
            }
            if (xz % 10 == 4)
            {
                cout << "IV";
            }
            if (xz % 10 == 5)
            {
                cout << "V";
            }
            if (xz % 10 == 6)
            {
                cout << "VI";
            }
            if (xz % 10 == 7)
            {
                cout << "VII";
            }
            if (xz % 10 == 8)
            {
                cout << "VIII";
            }
            if (xz % 10 == 9)
            {
                cout << "IX";
            }
        //}
    }
