#include "pch.h"

int Test1Task3();

int Test2Task3();

int Test3Task3();

TEST(Test3x3) {
	const int rows = 3;
	const int cols = 3;

	ASSERT_EQ(Test1Task3(), 0);
}

TEST(Test5x2) {
	const int rows = 5;
	const int cols = 2;

	ASSERT_EQ(Test2Task3(), 400);
}

TEST(Test3x4) {
	const int rows = 3;
	const int cols = 4;

	ASSERT_EQ(Test3Task3(), 0);
}
int Test1Task3()
{
    const int rows = 3;
    const int cols = 3;
    int arr[rows][cols]{ 1,2,3,4,5,6,7,8,9};
    int x = 0;
    int y = 0;
    int a = 0;
    while (x < 3 && y < 3)
    {
        if (arr[x][y] % 2 == 0)
        {
            a++;
        }
        x++;
        y++;
    }
    if (a == 0)
    {
        return 0;
    }
    else
    {
        int* arr_1 = new int[a];
        x = 0;
        y = 0;
        int i = 0;
        while (x < 3 && y < 3)
        {
           if (arr[x][y] % 2 == 0)
           {
               arr_1[i] = arr[x][y];
               i++;
           }
            x++;
            y++;
        }
        int multi = 1;
        for (int i = 0; i < a; i++)
        {
            multi *= arr_1[i];
        }
        delete[] arr_1;
        return multi;
    }
}
int Test2Task3()
{
    const int rows = 5;
    const int cols = 2;
    int arr[rows][cols]{ 10,20,30,40,50,60,70,80,90,100 };
    int x = 0;
    int y = 0;
    int a = 0;
    int multi = 1;
    while (x < 5 && y < 2)
    {
        if (arr[x][y] % 2 == 0)
        {
            a++;
        }
        x++;
        y++;
    }
    if (a == 0)
    {
        multi = 0;
        return multi;
    }
    else
    {
        int* arr_1 = new int[a];
        x = 0;
        y = 0;
        int i = 0;
        while (x < 5 && y < 2)
        {
           if (arr[x][y] % 2 == 0)
           {
               arr_1[i] = arr[x][y];
               i++;
           }
            x++;
            y++;
        }
        for (int i = 0; i < a; i++)
        {
            multi *= arr_1[i];
        }
        delete[] arr_1;
        return multi;
    }
}
int Test3Task3()
{
    const int rows = 3;
    const int cols = 4;
    int arr[rows][cols]{0,2,3,4,5,6,7,8,9,1,2,3};
    int x = 0;
    int y = 0;
    int a = 0;
    while (x < 3 && y < 4)
    {
        if (arr[x][y] % 2 == 0)
        {
            a++;
        }
        x++;
        y++;
    }
    if (a == 0)
    {
        return 0;
    }
    else
    {
        int* arr_1 = new int[a];
        x = 0;
        y = 0;
        int i = 0;
        while (x < 3 && y < 4)
        {
            if (arr[x][y] % 2 == 0)
            {
                arr_1[i] = arr[x][y];
                i++;
            }
            x++;
            y++;
        }
        int multi = 1;
        for (int i = 0; i < a; i++)
        {
            multi *= arr_1[i];
        }
        delete[] arr_1;
        return multi;
    }
}
