#include "pch.h"

int Task5_1();

int Task5_2();

int Task5_3();

TEST(Test1, Test1) {
	ASSERT_EQ(Task5_1(), 676);
}

TEST(Test2, Test2) {
	ASSERT_EQ(Task5_2(), 1);
}

TEST(Test3, Test3) {
	ASSERT_EQ(Task5_3(), 1);
}
unsigned long long solve(unsigned long long x, unsigned long long y, unsigned long long n)
{
    if (!y)
    {
        return 1;
    }
    if (y % 2 == 1)
    {
        return (x * solve((x * x) % n, y / 2, n)) % n;
    }
    return solve((x * x) % n, y / 2, n);
}
int Task5_1()
{
    unsigned long long L = 10;
    unsigned long long m = 1000;
    std::string s1 = "giga";
    std::string s2 = "giga";
    int len1 = s1.size();
    int len2 = s2.size();
    int len = len1 + len2;
    if (len1 > L && len2 > L)
    {
        return 0;
    }
    if (len <= L)
    {
        int flex;
        flex = L - len;
        if (s1 != s2)
        {
            return ((solve(26, flex, m) * 2) % m);
        }
        if (s1 == s2)
        {
            return (solve(26, flex, m) % m);
        }
    }
    if (len > L)
    {
        int zxc;
        int count = 0;
        zxc = len - L;
        if (zxc > len1 || zxc > len2)
        {
            return 0 % m;
        }
        else if (s1.substr(len1 - zxc, zxc - 1) != s2.substr(0, zxc - 1))
        {
            return 0 % m;
        }
        else if (s1.substr(len1 - zxc, zxc - 1) == s2.substr(0, zxc - 1))
        {
            if (s1.substr(0, zxc - 1) == s2.substr(len1 - zxc, zxc - 1))
            {
                return 2 % m;
            }
            else
            {
                return 1 % m;
            }
        }
        else
        {
            return 0 % m;
        }
    }
}
int Task5_2()
{
    unsigned long long L = 12;
    unsigned long long m = 10;
    std::string s1 = "abcdef";
    std::string s2 = "abcdef";
    int len1 = s1.size();
    int len2 = s2.size();
    int len = len1 + len2;
    if (len1 > L && len2 > L)
    {
        return 0;
    }
    if (len <= L)
    {
        int flex;
        flex = L - len;
        if (s1 != s2)
        {
            return (solve(26, flex, m) * 2) % m;
        }
        if (s1 == s2)
        {
            return solve(26, flex, m) % m;
        }
    }
    if (len > L)
    {
        int zxc;
        int count = 0;
        zxc = len - L;
        if (zxc > len1 || zxc > len2)
        {
            return 0 % m;
        }
        else if (s1.substr(len1 - zxc, zxc - 1) != s2.substr(0, zxc - 1))
        {
            return 0 % m;
        }
        else if (s1.substr(len1 - zxc, zxc - 1) == s2.substr(0, zxc - 1))
        {
            if (s1.substr(0, zxc - 1) == s2.substr(len1 - zxc, zxc - 1))
            {
                return 2 % m;
            }
            else
            {
                return 1 % m;
            }
        }
        else
        {
            return 0 % m;
        }
    }
}
int Task5_3()
{
    unsigned long long L = 7;
    unsigned long long m = 15;
    std::string s1 = "abfer";
    std::string s2 = "ferre";
    int len1 = s1.size();
    int len2 = s2.size();
    int len = len1 + len2;
    if (len1 > L && len2 > L)
    {
        return 0;
    }
    if (len <= L)
    {
        int flex;
        flex = L - len;
        if (s1 != s2)
        {
            return (solve(26, flex, m) * 2) % m;
        }
        if (s1 == s2)
        {
            return solve(26, flex, m) % m;
        }
    }
    if (len > L)
    {
        int zxc;
        int count = 0;
        zxc = len - L;
        if (zxc > len1 || zxc > len2)
        {
            return 0 % m;
        }
        else if (s1.substr(len1 - zxc, zxc - 1) != s2.substr(0, zxc - 1))
        {
            return 0 % m;
        }
        else if (s1.substr(len1 - zxc, zxc - 1) == s2.substr(0, zxc - 1))
        {
            if (s1.substr(0, zxc - 1) == s2.substr(len1 - zxc, zxc - 1))
            {
                return 2 % m;
            }
            else
            {
                return 1 % m;
            }
        }
        else
        {
            return 0 % m;
        }
    }
}