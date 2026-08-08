#include "pch.h"

int Task8_1();

int Task8_2();

int Task8_3();

TEST(Test1, Test1) {
	ASSERT_EQ(Task8_1(), true);
}

TEST(Test2, Test2) {
	ASSERT_EQ(Task8_2(), false);
}

TEST(Test3, Test3) {
	ASSERT_EQ(Task8_3(), true);
}
int Task8_1()
{
    std::string s = "aaa";
    std::string s1 = "aaaaa";
        bool res = false;
        size_t len = s.size();
        size_t len1 = s1.size();
        for (size_t i = 0; i < len; i++)
        {
            for (size_t j = 0; j < len - i; j++)
            {
                size_t R = i + j;
                int L = len1 - 1 - j;
                if (R < L)
                {
                    continue;
                }
                size_t pos = R - L;
                std::string rev = s.substr(pos, R - pos);
                std::reverse(rev.begin(), rev.end());
                if (s.substr(i, R + 1 - i) + rev == s1)
                {
                    res = true;
                }
            }

        }
        if (!res)
        {
            return false;
        }
        else
        {
            return true;
        }
    
}
int Task8_2()
{
    std::string s = "abcdef";
    std::string s1 = "fedcbc";
    bool res = false;
    size_t len = s.size();
    size_t len1 = s1.size();
    for (size_t i = 0; i < len; i++)
    {
        for (size_t j = 0; j < len - i; j++)
        {
            size_t R = i + j;
            int L = len1 - 1 - j;
            if (R < L)
            {
                continue;
            }
            size_t pos = R - L;
            std::string rev = s.substr(pos, R - pos);
            std::reverse(rev.begin(), rev.end());
            if (s.substr(i, R + 1 - i) + rev == s1)
            {
                res = true;
            }
        }

    }
        if (!res)
        {
            return false;
        }
        else
        {
            return true;
        }
    
}
int Task8_3()
{
    std::string s = "aaabbb";
    std::string s1 = "bbbaaa";
    bool res = false;
    size_t len = s.size();
    size_t len1 = s1.size();
    for (size_t i = 0; i < len; i++)
    {
        for (size_t j = 0; j < len - i; j++)
        {
            size_t R = i + j;
            int L = len1 - 1 - j;
            if (R < L)
            {
                continue;
            }
            size_t pos = R - L;
            std::string rev = s.substr(pos, R - pos);
            std::reverse(rev.begin(), rev.end());
            if (s.substr(i, R + 1 - i) + rev == s1)
            {
                res = true;
            }
        }
    }
        if (!res)
        {
            return false;
        }
        else
        {
            return true;
        }
    
}