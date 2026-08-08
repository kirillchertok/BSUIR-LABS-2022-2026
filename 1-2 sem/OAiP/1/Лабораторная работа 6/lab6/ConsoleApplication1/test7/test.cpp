#include "pch.h"

int Task7_1();

int Task7_2();

int Task7_3();

TEST(Test1, Test1) {
	ASSERT_EQ(Task7_1(), 5);
}

TEST(Test2, Test2) {
	ASSERT_EQ(Task7_2(), -1);
}

TEST(Test3, Test3) {
	ASSERT_EQ(Task7_3(), 16);
}
int Task7_1()
{
    int len;
    int start;
    int count = 1;
    std::string s = "aabbaa";
    std::string s1;
    len = s.size();
    start = 0;
    s1 = s;
    int j = 0;
    for (int i = len - 1; i >= 0; i--)
    {
        s1[j] = s[i];
        j++;
    }
    if (s != s1)
    {
        return len;
    }
    for (int i = 1; i <= len; i++)
    {
        if (s[0] == s[i])
        {
            count++;
        }
    }
    if (count == len)
    {
        return -1;
    }
    if (s.size() % 2 == 1)
    {
        len = s.size() - 1;
        int zxc = s.size() / 2;
        int count_1 = 0;
        while (len > zxc && zxc > start)
        {
            if (s[start] == s[len])
            {
                count_1++;
            }
            len--;
            start++;
        }
        if (count_1 == zxc)
        {
            return s.size() - 1;
        }
    }
    if (s.size() % 2 == 0)
    {
        len = s.size() - 1;
        start = 0;
        int count_2 = 0;
        while (len > start)
        {
            if (s[start] == s[len])
            {
                count_2++;
            }
            len--;
            start++;
        }
        if (count_2 == s.size() / 2)
        {
            return s.size() - 1;
        }
    }
}
int Task7_2()
{
    int len;
    int start;
    int count = 1;
    std::string s = "aaaaaaaaaaaaaaaaa";
    std::string s1;
    len = s.size();
    start = 0;
    s1 = s;
    int j = 0;
    for (int i = len - 1; i >= 0; i--)
    {
        s1[j] = s[i];
        j++;
    }
    if (s != s1)
    {
        return len;
    }
    for (int i = 1; i <= len; i++)
    {
        if (s[0] == s[i])
        {
            count++;
        }
    }
    if (count == len)
    {
        return -1;
    }
    if (s.size() % 2 == 1)
    {
        len = s.size() - 1;
        int zxc = s.size() / 2;
        int count_1 = 0;
        while (len > zxc && zxc > start)
        {
            if (s[start] == s[len])
            {
                count_1++;
            }
            len--;
            start++;
        }
        if (count_1 == zxc)
        {
            return s.size() - 1;
        }
    }
    if (s.size() % 2 == 0)
    {
        len = s.size() - 1;
        start = 0;
        int count_2 = 0;
        while (len > start)
        {
            if (s[start] == s[len])
            {
                count_2++;
            }
            len--;
            start++;
        }
        if (count_2 == s.size() / 2)
        {
            return s.size() - 1;
        }
    }
}
int Task7_3()
{
    int len;
    int start;
    int count = 1;
    std::string s = "abcdefghabcdefgh";
    std::string s1;
    len = s.size();
    start = 0;
    s1 = s;
    int j = 0;
    for (int i = len - 1; i >= 0; i--)
    {
        s1[j] = s[i];
        j++;
    }
    if (s != s1)
    {
        return len;
    }
    for (int i = 1; i <= len; i++)
    {
        if (s[0] == s[i])
        {
            count++;
        }
    }
    if (count == len)
    {
        return -1;
    }
    if (s.size() % 2 == 1)
    {
        len = s.size() - 1;
        int zxc = s.size() / 2;
        int count_1 = 0;
        while (len > zxc && zxc > start)
        {
            if (s[start] == s[len])
            {
                count_1++;
            }
            len--;
            start++;
        }
        if (count_1 == zxc)
        {
            return s.size() - 1;
        }
    }
    if (s.size() % 2 == 0)
    {
        len = s.size() - 1;
        start = 0;
        int count_2 = 0;
        while (len > start)
        {
            if (s[start] == s[len])
            {
                count_2++;
            }
            len--;
            start++;
        }
        if (count_2 == s.size() / 2)
        {
            return s.size() - 1;
        }
    }
}