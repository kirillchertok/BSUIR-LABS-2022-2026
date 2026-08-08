#include <iostream>
using namespace std;
int main()
{
    setlocale(LC_ALL, "Rus");
    int a;
    int b=0;
    int c;
    int d=0;
    //cout << "============" << endl;
    cin >> a;
    b = a;
    int** aaa = new int* [a];
    for (int i = 0; i < a; i++)
    {
        aaa[i] = new int[b];
    }
    for (int i = 0; i < a; i++)
    {
        for (int j = 0; j < b; j++) {
            cin >> aaa[i][j];
            if (cin.fail())
            {
                cin.clear();
                cin.ignore();
                //cout << "Ошибка ввода" << endl;
                cout << "Ошибка ввода" << endl;
                cout << "Введите член(ы) массива правильно" << endl;
                cin >> aaa[i][j];
            }
        }
    }
    //cout << "============" << endl;
    cin >> c;
    d = c;
    //cout << "============" << endl;
    int** bbb = new int* [c];
    for (int i = 0; i < c; i++)
    {
        bbb[i] = new int[d];
    }
    int** ccc = new int* [a];
    for (int i = 0; i < a; i++)
    {
        ccc[i] = new int[d];
    }
   
   /* cout << "Наша матрица A" << endl;
    for (int i = 0; i < a; i++)
    {
        for (int j = 0; j < b; j++)
        {
            cout << aaa[i][j] << " ";
        }
        cout << endl;
    }*/
    for (int i = 0; i < c; i++)
    {
        for (int j = 0; j < d; j++) {
            cin >> bbb[i][j];
            if (cin.fail())
            {
                cin.clear();
                cin.ignore();
                //cout << "Ошибка ввода" << endl;
                cout << "Ошибка ввода" << endl;
                cout << "Введите член(ы) массива правильно" << endl;
                cin >> bbb[i][j];
            }
        }
    }
    /*cout << "Наша матрица B" << endl;
    for (int i = 0; i < c; i++)
    {
        for (int j = 0; j < d; j++)
        {
            cout << bbb[i][j] << " ";
        }
        cout << endl;
    }*/
        for (int i = 0; i < a; i++)
        {
            for (int j = 0; j < a; j++)
            {
                ccc[i][j] = 0;
                for (int q = 0; q < c; q++)
                {
                    ccc[i][j] += aaa[i][q] * bbb[q][j];
                }
            }
        }
        //cout << "Наша матрица C" << endl;
        for (int i = 0; i < a; i++)
        {
            for (int j = 0; j < d; j++)
            {
                if (i < d - 1)
                {
                    cout << " ";
                }
                else
                {
                    cout << ccc[i][j];
                }
            }
            cout << endl;
        }
    for (int i = 0; i < a; i++)
    {
        delete[] aaa[i];
    }
    delete[] aaa;
    for (int i = 0; i < a; i++)
    {
        delete[] bbb[i];
    }
    delete[] bbb;

    for (int i = 0; i < a; i++)
    {
        delete[] ccc[i];
    }
    delete[] ccc;
}