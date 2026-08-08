#include "pch.h"

int Test1Task5();

int Test2Task5();

int Test3Task5();

TEST(Test3x3) {
	const int rows = 3;
	const int cols = 3;

	ASSERT_EQ(Test1Task5(), 5);
}
TEST(Test31x31) {
	const int rows = 3;
	const int cols = 3;

	ASSERT_EQ(Test2Task5(), 0);
}
TEST(Test3x4) {
	const int rows = 3;
	const int cols = 5;

	ASSERT_EQ(Test3Task5(), 2344);
}
int Test1Task5() 
{
    const int rows = 3;
    const int cols = 3;
    int arr[rows][cols]{1,2,3,4,5,6,7,8,9};
    int a = 0;
    for (int j = 0; j < rows; j++)
    {
        for (int i = 0; i < cols; i++)
        {
            if (j % 2 == 0)
            {
                if (arr[i][j] % 2 == 1)
                {
                    a++;
                }
            }
        }
    }
    if (a == 0)
    {
        return 0;
    }
    int q = 0;
    int* arr_1 = new int[a] {};
    for (int j = 0; j < rows; j++)
    {
        for (int i = 0; i < cols; i++)
        {
            if (j % 2 == 0)
            {
                if (arr[i][j] % 2 == 1)
                {
                    arr_1[q] = arr[i][j];
                    q++;
                }
            }
        }
    }
    double sum = 0;
    for (int s = 0; s < a; s++)
    {
        sum += arr_1[s];
    }
    int srsum;
    srsum = sum / a;
    delete[] arr_1;
    return srsum;
}
int Test2Task5()
{
    const int rows = 3;
    const int cols = 3;
    int arr[rows][cols]{ 2,1,4,6,5,8,2,8,2 };
    int a = 0;
    for (int j = 0; j < rows; j++)
    {
        for (int i = 0; i < cols; i++)
        {
            if (j % 2 == 0)
            {
                if (arr[i][j] % 2 == 1)
                {
                    a++;
                }
            }
        }
    }
    if (a == 0)
    {
        return 0;
    }
    int q = 0;
    int* arr_1 = new int[a] {};
    for (int j = 0; j < rows; j++)
    {
        for (int i = 0; i < cols; i++)
        {
            if (j % 2 == 0)
            {
                if (arr[i][j] % 2 == 1)
                {
                    arr_1[q] = arr[i][j];
                    q++;
                }
            }
        }
    }
    double sum = 0;
    for (int s = 0; s < a; s++)
    {
        sum += arr_1[s];
    }
    int srsum;
    srsum = sum / a;
    delete[] arr_1;
    return srsum;
}
int Test3Task5()
{
    const int rows = 3;
    const int cols = 4;
    int arr[rows][cols]{31,3132,435,6,234,4356,6567,5654,754,425,54322,5345};
    int a = 0;
    for (int j = 0; j < rows; j++)
    {
        for (int i = 0; i < cols; i++)
        {
            if (j % 2 == 0)
            {
                if (arr[i][j] % 2 == 1)
                {
                    a++;
                }
            }
        }
    }
    if (a == 0)
    {
        return 0;
    }
    int q = 0;
    int* arr_1 = new int[a] {};
    for (int j = 0; j < rows; j++)
    {
        for (int i = 0; i < cols; i++)
        {
            if (j % 2 == 0)
            {
                if (arr[i][j] % 2 == 1)
                {
                    arr_1[q] = arr[i][j];
                    q++;
                }
            }
        }
    }
    double sum = 0;
    for (int s = 0; s < a; s++)
    {
        sum += arr_1[s];
    }
    int srsum;
    srsum = sum / a;
    delete[] arr_1;
    return srsum;
}