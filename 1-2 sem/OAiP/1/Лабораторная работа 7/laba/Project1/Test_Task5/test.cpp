#include "pch.h"

int Test1Task5();

int Test2Task5();

int Test3Task5();

TEST(Test3x3)
{
	ASSERT_EQ(Test1Task5(), 1);
}
TEST(Test31x31)
{
	ASSERT_EQ(Test2Task5(), 121212121);
}
TEST(Test3x4)
{
	ASSERT_EQ(Test3Task5(), 100);
}
int Test1Task5()
{
	int num = 10;
	return (num + 1) / 10;
}
int Test2Task5()
{
	int num = 1212121212;
	return (num + 1) / 10;
}
int Test3Task5()
{
	int num = 999;
	return (num + 1) / 10;
}