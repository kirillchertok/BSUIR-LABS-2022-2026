#include "pch.h"

char Test1Task4();

char Test2Task4();

char Test3Task4();

TEST(Test3x3) 
{
	ASSERT_EQ(Test1Task4(), 'I');
}
TEST(Test31x31)
{
	ASSERT_EQ(Test2Task4(), 'C');
}
TEST(Test3x4) 
{
	ASSERT_EQ(Test3Task4(), 'X');
}
char Test1Task4()
{
    int xz = 1;
    if (xz / 1000 == 1)
    {
        return 'M';
    }
    if (xz / 1000 == 2)
    {
        return 'MM';
    }
    if (xz / 1000 == 3)
    {
        return 'MMM';
    }
    if ((xz % 1000) / 100 == 1)
    {
        return 'C';
    }
    if ((xz % 1000) / 100 == 2)
    {
        return 'CC';
    }
    if ((xz % 1000) / 100 == 3)
    {
        return 'CCC';
    }
    if ((xz % 1000) / 100 == 4)
    {
        return 'CD';
    }
    if ((xz % 1000) / 100 == 5)
    {
        return 'D';
    }
    if ((xz % 1000) / 100 == 6)
    {
        return 'DC';
    }
    if ((xz % 1000) / 100 == 7)
    {
        return 'DCC';
    }
    if ((xz % 1000) / 100 == 8)
    {
        return 'DCCC';
    }
    if ((xz % 1000) / 100 == 9)
    {
        return 'CM';
    }
    if ((xz % 100) / 10 == 1)
    {
        return 'X';
    }
    if ((xz % 100) / 10 == 2)
    {
        return 'XX';
    }
    if ((xz % 100) / 10 == 3)
    {
        return 'XXX';
    }
    if ((xz % 100) / 10 == 4)
    {
        return 'XL';
    }
    if ((xz % 100) / 10 == 5)
    {
        return 'L';
    }
    if ((xz % 100) / 10 == 6)
    {
        return 'LX';
    }
    if ((xz % 100) / 10 == 7)
    {
        return 'LXX';
    }
    if ((xz % 100) / 10 == 8)
    {
        return 'LXXX';
    }
    if ((xz % 100) / 10 == 9)
    {
        return 'XC';
    }
    if (xz % 10 == 1)
    {
        return 'I';
    }
    if (xz % 10 == 2)
    {
        return 'II';
    }
    if (xz % 10 == 3)
    {
        return 'III';
    }
    if (xz % 10 == 4)
    {
        return 'IV';
    }
    if (xz % 10 == 5)
    {
        return 'V';
    }
    if (xz % 10 == 6)
    {
        return 'VI';
    }
    if (xz % 10 == 7)
    {
        return 'VII';
    }
    if (xz % 10 == 8)
    {
        return 'VIII';
    }
    if (xz % 10 == 9)
    {
        return 'IX';
    }
}
char Test2Task4()
{
    int xz = 100;
    if (xz / 1000 == 1)
    {
        return 'M';
    }
    if (xz / 1000 == 2)
    {
        return 'MM';
    }
    if (xz / 1000 == 3)
    {
        return 'MMM';
    }
    if ((xz % 1000) / 100 == 1)
    {
        return 'C';
    }
    if ((xz % 1000) / 100 == 2)
    {
        return 'CC';
    }
    if ((xz % 1000) / 100 == 3)
    {
        return 'CCC';
    }
    if ((xz % 1000) / 100 == 4)
    {
        return 'CD';
    }
    if ((xz % 1000) / 100 == 5)
    {
        return 'D';
    }
    if ((xz % 1000) / 100 == 6)
    {
        return 'DC';
    }
    if ((xz % 1000) / 100 == 7)
    {
        return 'DCC';
    }
    if ((xz % 1000) / 100 == 8)
    {
        return 'DCCC';
    }
    if ((xz % 1000) / 100 == 9)
    {
        return 'CM';
    }
    if ((xz % 100) / 10 == 1)
    {
        return 'X';
    }
    if ((xz % 100) / 10 == 2)
    {
        return 'XX';
    }
    if ((xz % 100) / 10 == 3)
    {
        return 'XXX';
    }
    if ((xz % 100) / 10 == 4)
    {
        return 'XL';
    }
    if ((xz % 100) / 10 == 5)
    {
        return 'L';
    }
    if ((xz % 100) / 10 == 6)
    {
        return 'LX';
    }
    if ((xz % 100) / 10 == 7)
    {
        return 'LXX';
    }
    if ((xz % 100) / 10 == 8)
    {
        return 'LXXX';
    }
    if ((xz % 100) / 10 == 9)
    {
        return 'XC';
    }
    if (xz % 10 == 1)
    {
        return 'I';
    }
    if (xz % 10 == 2)
    {
        return 'II';
    }
    if (xz % 10 == 3)
    {
        return 'III';
    }
    if (xz % 10 == 4)
    {
        return 'IV';
    }
    if (xz % 10 == 5)
    {
        return 'V';
    }
    if (xz % 10 == 6)
    {
        return 'VI';
    }
    if (xz % 10 == 7)
    {
        return 'VII';
    }
    if (xz % 10 == 8)
    {
        return 'VIII';
    }
    if (xz % 10 == 9)
    {
        return 'IX';
    }
}
char Test3Task4()
{
    int xz = 10;
    if (xz / 1000 == 1)
    {
        return 'M';
    }
    if (xz / 1000 == 2)
    {
        return 'MM';
    }
    if (xz / 1000 == 3)
    {
        return 'MMM';
    }
    if ((xz % 1000) / 100 == 1)
    {
        return 'C';
    }
    if ((xz % 1000) / 100 == 2)
    {
        return 'CC';
    }
    if ((xz % 1000) / 100 == 3)
    {
        return 'CCC';
    }
    if ((xz % 1000) / 100 == 4)
    {
        return 'CD';
    }
    if ((xz % 1000) / 100 == 5)
    {
        return 'D';
    }
    if ((xz % 1000) / 100 == 6)
    {
        return 'DC';
    }
    if ((xz % 1000) / 100 == 7)
    {
        return 'DCC';
    }
    if ((xz % 1000) / 100 == 8)
    {
        return 'DCCC';
    }
    if ((xz % 1000) / 100 == 9)
    {
        return 'CM';
    }
    if ((xz % 100) / 10 == 1)
    {
        return 'X';
    }
    if ((xz % 100) / 10 == 2)
    {
        return 'XX';
    }
    if ((xz % 100) / 10 == 3)
    {
        return 'XXX';
    }
    if ((xz % 100) / 10 == 4)
    {
        return 'XL';
    }
    if ((xz % 100) / 10 == 5)
    {
        return 'L';
    }
    if ((xz % 100) / 10 == 6)
    {
        return 'LX';
    }
    if ((xz % 100) / 10 == 7)
    {
        return 'LXX';
    }
    if ((xz % 100) / 10 == 8)
    {
        return 'LXXX';
    }
    if ((xz % 100) / 10 == 9)
    {
        return 'XC';
    }
    if (xz % 10 == 1)
    {
        return 'I';
    }
    if (xz % 10 == 2)
    {
        return 'II';
    }
    if (xz % 10 == 3)
    {
        return 'III';
    }
    if (xz % 10 == 4)
    {
        return 'IV';
    }
    if (xz % 10 == 5)
    {
        return 'V';
    }
    if (xz % 10 == 6)
    {
        return 'VI';
    }
    if (xz % 10 == 7)
    {
        return 'VII';
    }
    if (xz % 10 == 8)
    {
        return 'VIII';
    }
    if (xz % 10 == 9)
    {
        return 'IX';
    }
}