#include "pch.h"

int Test1Task4();

int Test2Task4();

int Test3Task4();

TEST(Test3x3) {
	const int rows = 3;
	const int cols = 3;

	ASSERT_EQ(Test1Task4(), 3);
}

TEST(Test5x2) {
	const int rows = 1;
	const int cols = 10;

	ASSERT_EQ(Test2Task4(), 5);
}

TEST(Test3x4) {
	const int rows = 5;
	const int cols = 5;

	ASSERT_EQ(Test3Task4(), 0);
}
int Test1Task4()
{
    const int rows = 3;
    const int cols = 3;
    int arr[rows][cols]{0,2,3,4,0,6,7,8,0};
    int amount = 0;
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            if (arr[i][j] == 0)
            {
                amount++;
            }
        }
    }
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols / 2; j++)
        {
            double t = arr[i][j];
            arr[i][j] = arr[i][cols - j - 1];
            arr[i][cols - j - 1] = t;
        }
    }
    for (int i = 0; i < rows / 2; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            double t = arr[i][j];
            arr[i][j] = arr[rows - i - 1][j];
            arr[rows - i - 1][j] = t;
        }
    }
    return amount;
}
int Test2Task4()
{
    const int rows = 1;
    const int cols = 10;
    int arr[rows][cols]{1,2.2,3,0,0,1000,0,0,0,-1};
    int amount = 0;
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            if (arr[i][j] == 0)
            {
                amount++;
            }
        }
    }
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols / 2; j++)
        {
            double t = arr[i][j];
            arr[i][j] = arr[i][cols - j - 1];
            arr[i][cols - j - 1] = t;
        }
    }
    for (int i = 0; i < rows / 2; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            double t = arr[i][j];
            arr[i][j] = arr[rows - i - 1][j];
            arr[rows - i - 1][j] = t;
        }
    }
    return amount;
}
int Test3Task4()
{
    const int rows = 5;
    const int cols = 5;
    int arr[rows][cols]{1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25};
    int amount = 0;
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            if (arr[i][j] == 0)
            {
                amount++;
            }
        }
    }
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols / 2; j++)
        {
            double t = arr[i][j];
            arr[i][j] = arr[i][cols - j - 1];
            arr[i][cols - j - 1] = t;
        }
    }
    for (int i = 0; i < rows / 2; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            double t = arr[i][j];
            arr[i][j] = arr[rows - i - 1][j];
            arr[rows - i - 1][j] = t;
        }
    }
    return amount;
}