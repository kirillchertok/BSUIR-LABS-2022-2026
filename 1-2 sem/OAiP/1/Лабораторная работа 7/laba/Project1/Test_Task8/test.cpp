#include "pch.h"

int Test1Task8();

int Test2Task8();

int Test3Task8();

TEST(Test3x3)
{
	ASSERT_EQ(Test1Task8(), 1);
}
TEST(Test31x31)
{
	ASSERT_EQ(Test2Task8(), 2);
}
TEST(Test3x4)
{
	ASSERT_EQ(Test3Task8(), 3);
}
int Test1Task8()
{
    long long num = 1;
    int n = 1000;
    long long* zxc = new long long[n] {};
    long long lox;
    long long i = 0;
    if (num == 3)
    {
        return 3;
    }
    while (num / 3 > 0) // O(n)
    {
        if (num % 3 != 0)
        {
            lox = num % 3;
            zxc[i] = lox;
            num = num / 3;
        }
        else if (num % 3 == 0)
        {
            zxc[i] = 3;
            num = (num / 3) - 1;
        }
        i++;
        if (num / 3 < 3)
        {
            continue;
        }
    }
    zxc[i] = num;
    for (int j = i; j >= 0; j--) // O(n)
    {
        if (zxc[j] != 0)
        {
            return zxc[j];
        }
    }
    delete[] zxc;
}
int Test2Task8()
{
    long long num = 2;
    int n = 1000;
    long long* zxc = new long long[n] {};
    long long lox;
    long long i = 0;
    if (num == 3)
    {
        return 3;
    }
    while (num / 3 > 0) // O(n)
    {
        if (num % 3 != 0)
        {
            lox = num % 3;
            zxc[i] = lox;
            num = num / 3;
        }
        else if (num % 3 == 0)
        {
            zxc[i] = 3;
            num = (num / 3) - 1;
        }
        i++;
        if (num / 3 < 3)
        {
            continue;
        }
    }
    zxc[i] = num;
    for (int j = i; j >= 0; j--) // O(n)
    {
        if (zxc[j] != 0)
        {
            return zxc[j];
        }
    }
    delete[] zxc;
}
int Test3Task8()
{
    long long num = 3;
    int n = 1000;
    long long* zxc = new long long[n] {};
    long long lox;
    long long i = 0;
    if (num == 3)
    {
        return 3;
    }
    while (num / 3 > 0) // O(n)
    {
        if (num % 3 != 0)
        {
            lox = num % 3;
            zxc[i] = lox;
            num = num / 3;
        }
        else if (num % 3 == 0)
        {
            zxc[i] = 3;
            num = (num / 3) - 1;
        }
        i++;
        if (num / 3 < 3)
        {
            continue;
        }
    }
    zxc[i] = num;
    for (int j = i; j >= 0; j--) // O(n)
    {
        if (zxc[j] != 0)
        {
            return zxc[j];
        }
    }
    delete[] zxc;
}