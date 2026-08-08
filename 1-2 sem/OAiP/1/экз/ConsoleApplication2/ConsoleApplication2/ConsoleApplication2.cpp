#include <iostream>
#include <fstream>
using namespace std;
int main()
{
    fstream file;
    file.open("file.bin", ios::in | ios::app | ios::binary);
    fstream file1;
    file1.open("potomychtoiadebil.bin", ios::out | ios::in | ios::binary);
    int zxc = 1;
    for (int i = 1; i < 11; i++)
    {
        file.write((char*)&zxc, sizeof(int));
    }
    int k;
    cin >> k;
    while (!file.eof())
    {
        int a;
        file.read((char*)&a, sizeof(int));
        if (a <= k)
        {
            file1.write((char*)&a, sizeof(int));
        }
        if (a > k)
        {
            continue;
        }
    }
    int b;
    while (!file1.eof())
    {
        file1 >> b;
        file << b;
    }
}
