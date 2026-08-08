#include <iostream>
#include <stdio.h>
#include <string>
using namespace std;
void ERRORRR() {
    printf("Input error\n");
}
int InputMenu() {
    string n;
    int i = 0;
    while (1) {
        bool alpha = false;
        i = -1;
        getline(std::cin, n);
        if (n.size() == 0) {
            alpha = true;
        }
        for (int i = 0; i < n.size(); i++) {
            if (!isdigit(n[i])) {
                alpha = true;
            }
        }
        if (alpha == false) {
            long long y = stoll(n);
            if (y > 2147483647 || y < 0) alpha = true;
        }
        if (!alpha) {
            i = std::stoi(n);
            break;
        }
        else {
            ERRORRR();
            //system("pause");
        }
    }
    return i;
}
struct deviceinformation
{
    string name;
    string surname;
    string devicename;
    int date;
    int month;
    int year;
    bool ready;
};
void menu()
{
    printf_s("Enter a number , which function you want to use\n");
    printf_s("1)Create structure on N elements\n");
    printf_s("2)Check information in structure\n");
    printf_s("3)Add paragraph in structure\n");
    printf_s("4)Show devices which are not ready\n");
    printf_s("5)Delete or change element\n");
    printf_s("6)Sort structure sort alphabetically descending(from Z to A)\n");
    printf_s("7)The function of searching and displaying structures with a given value element\n");
    printf_s("8)Exit programm\n");
}
deviceinformation* AddStruct(int num , deviceinformation * obj)
{
    if (num == 0)
    {
        obj = new deviceinformation[num + 1];
    }
    else
    {
        deviceinformation* tempObj = new deviceinformation[num + 1];
        for (int i = 0; i < num; i++)
        {
            tempObj[i] = obj[i];
        }
        delete[] obj;
        obj = tempObj;
    }
    return obj;
}
void addinformation(deviceinformation * obj , int num)
{
        printf("Enter information for ");
        printf("%d", num + 1);
        printf(" element\n");
        printf_s("name : ");
        getline(cin, obj[num].name);
        getline(cin, obj[num].name);
        printf_s("surname : ");
        getline(cin, obj[num].surname);
        printf_s("devicename : ");
        getline(cin, obj[num].devicename);
        printf_s("date when device was given(date,month,year) : ");
        //scanf_s("%d", &obj[num].date);
        //scanf_s("%d", &obj[num].month);
        //scanf_s("%d", &obj[num].year);
        obj[num].date = InputMenu();
        obj[num].month = InputMenu();
        obj[num].year = InputMenu();
        printf("Entet ready or not.If yes - enter 1 , if no - enter 0 : ");
        int flag;
        scanf_s("%d", &flag);
        if (flag == 0)
        {
            obj[num].ready = false;
        }
        if (flag == 1)
        {
            obj[num].ready = true;
        }
        printf("\n");
}
void information(int num,deviceinformation * obj)
{
    for (int i = 0; i < num; i++)
    {
        printf("%d", (i + 1));
        printf(" Device\n");
        printf("--------------\n");
        printf("Name : ");
        printf("%s", obj[i].name.c_str());
        printf("\n");
        printf("Surname : ");
        printf("%s", obj[i].surname.c_str());
        printf("\n");
        printf("Devicename : ");
        printf("%s", obj[i].devicename.c_str());
        printf("\n");
        printf("Date : ");
        printf("%d", obj[i].date);
        printf(".");
        printf("%d", obj[i].month);
        printf(".");
        printf("%d", obj[i].year);
        printf("\n");
        if (obj[i].ready)
        {
            printf("Ready\n");
        }
        if (!(obj[i].ready))
        {
            printf("Not ready\n");
        }
        printf("--------------\n");
    }
}
void information_1(int num, deviceinformation* obj)
{
        printf("%d", (num + 1));
        printf(" Device\n");
        printf("--------------\n");
        printf("Name : ");
        printf("%s", obj[num].name.c_str());
        printf("\n");
        printf("Surname : ");
        printf("%s", obj[num].surname.c_str());
        printf("\n");
        printf("Devicename : ");
        printf("%s", obj[num].devicename.c_str());
        printf("\n");
        printf("Date : ");
        printf("%d", obj[num].date);
        printf(".");
        printf("%d", obj[num].month);
        printf(".");
        printf("%d", obj[num].year);
        printf("\n");
        if (obj[num].ready)
        {
            printf("Ready\n");
        }
        if (!(obj[num].ready))
        {
            printf("Not ready\n");
        }
        printf("--------------\n");
}
void notready(deviceinformation * obj,int num)
{
    for (int i = 0; i < num; i++)
    {
        if (!(obj[i].ready))
        {
            information_1(i, obj);
        }
    }
}
void deleteeorchangelement(deviceinformation* obj, int &num)
{
    printf("Want to change or delete element?For change enter 1 , for delete enter 0\n");
    int flag;
    scanf_s("%d", &flag);
    if (flag == 1)
    {
        system("cls");
        printf("Which element(device) information want to change?\n");
        int element;
        //scanf_s("%d", &element);
        element = InputMenu();
        printf("What want to change 1 for name , 2 for surname , 3 for device name , 4 for data , 5 for state of readiness , 6 for all element\n");
        int ok;
        //scanf_s("%d", &ok);
        ok = InputMenu();
        if (ok == 1)
        {
            printf_s("name : ");
            getline(cin, obj[element - 1].name);
            getline(cin, obj[element - 1].name);
        }
        if (ok == 2)
        {
            printf_s("surname : ");
            getline(cin, obj[element - 1].surname);
            getline(cin, obj[element - 1].surname);
        }
        if (ok == 3)
        {
            printf_s("devicename : ");
            getline(cin, obj[element - 1].devicename);
            getline(cin, obj[element - 1].devicename);
        }
        if (ok == 4)
        {
            printf_s("date when device was given(date,month,year) : ");
            scanf_s("%d", &obj[element - 1].date);
            scanf_s("%d", &obj[element - 1].month);
            scanf_s("%d", &obj[element - 1].year);
        }
        if (ok == 5)
        {
            printf("Entet ready or not.If yes - enter 1 , if no - enter 0 : ");
            int flag;
            scanf_s("%d", &flag);
            if (flag == 0)
            {
                obj[element - 1].ready = false;
            }
            if (flag == 1)
            {
                obj[element - 1].ready = true;
            }
        }
        if (ok == 6)
        {
            printf_s("name : ");
            getline(cin, obj[element - 1].name);
            getline(cin, obj[element - 1].name);
            printf_s("surname : ");
            getline(cin, obj[element - 1].surname);
            printf_s("devicename : ");
            getline(cin, obj[element - 1].devicename);
            printf_s("date when device was given(date,month,year) : ");
            //scanf_s("%d", &obj[element - 1].date);
            //scanf_s("%d", &obj[element - 1].month);
            //scanf_s("%d", &obj[element - 1].year);
            obj[element - 1].date = InputMenu();
            obj[element - 1].month = InputMenu();
            obj[element - 1].year = InputMenu();
            printf("Entet ready or not.If yes - enter 1 , if no - enter 0 : ");
            int flag;
            scanf_s("%d", &flag);
            if (flag == 0)
            {
                obj[element - 1].ready = false;
            }
            if (flag == 1)
            {
                obj[element - 1].ready = true;
            }
            printf("\n");
        }
    }
    if (flag == 0)
    {
        printf("Which element want to delete?\n");
        int element;
        //scanf_s("%d", &element);
        element = InputMenu();
        for (int i = element - 1; i < num; i++) {
            swap(obj[i], obj[i + 1]);
            if (i + 1 == num - 1)
            {
                break;
            }
        }

        num--;
    }
}
void sort(deviceinformation* obj, int num)
{
    for (int i = 1; i < num; ++i)
    {
        for (int r = 0; r < num - i; r++)
        {
            int letter1 = obj[r].devicename[0];
            int letter2 = obj[r + 1].devicename[0];
            if (letter1 < letter2)
            {
                swap(obj[r].name, obj[r + 1].name);
                swap(obj[r].surname, obj[r + 1].surname);
                swap(obj[r].devicename, obj[r + 1].devicename);
                swap(obj[r].date, obj[r + 1].date);
                swap(obj[r].month, obj[r + 1].month);
                swap(obj[r].year, obj[r + 1].year);
                swap(obj[r].ready, obj[r + 1].ready);
            }
        }
    }
}
void find(deviceinformation* obj , int num)
{
    printf("What do you want to find?\n");
    printf("To find by date enter 1 , to find by name or surname or devicename enter 2 , to find enter 0 and go to function 4\n");
    int otchislen;
    int drist;
    //scanf_s("%d", &otchislen);
    otchislen = InputMenu();
    if (otchislen == 2)
    {
        printf("What do you want to find?\n");
        string s;
        getline(cin, s);
        for (int i = 0; i < num; i++)
        {
            if (s == obj[i].name || s == obj[i].surname || s == obj[i].devicename)
            {
                information_1(i, obj);
            }
        }
    }
    if (otchislen == 1)
    {
        printf("What do you to find?\n");
        /*scanf_s("&d",&drist);*/
        //cin >> drist;
        drist = InputMenu();
        for (int i = 0; i < num; i++)
        {
            if (drist == obj[i].date || drist == obj[i].month || drist == obj[i].year)
            {
                information_1(i, obj);
            }
        }
    }
    if (otchislen == 0)
    {
        exit;
    }
}
int main()
{
    int zxc = 1;
    int lox = 0;
    deviceinformation* arr = new deviceinformation[zxc];
    for(;;)
    {
        menu();
        int function;
        //scanf_s("%d",&function);
        function = InputMenu();
        system("cls");
        if (function == 1)
        {
            int govno = 0;
            printf_s("Enter , how many elemets you want to create\n");
            int num;
            //scanf_s("%d", &num);
            num = InputMenu();
            do
            {
                arr = AddStruct(govno, arr);
                addinformation(arr, govno);
                govno++;
                lox = num;
            } while (govno < num);
            system("cls");
        }
        if (function == 2)
        {
            information(lox, arr);
        }
        if (function == 3)
        {
            int govno = lox;
            printf_s("Enter , how many elemets you want to add\n");
            int num;
            //scanf_s("%d", &num);
            num = InputMenu();
            do
            {
                arr = AddStruct(govno, arr);
                addinformation(arr, govno);
                govno++;
            } while (govno < lox + num);
            lox = lox + num;
            system("cls");
        }
        if (function == 4)
        {
            notready(arr,lox);
        }
        if (function == 5)
        {
            deleteeorchangelement(arr, lox);
        }
        if (function == 6)
        {
            sort(arr, lox);
        }
        if (function == 7)
        {
            find(arr, lox);
        }
        if (function == 8)
        {
            delete[] arr;
            return 0;
        }
        if (function > 8 || function < 1)
        {
            printf_s("ERROR\n");
        }
    }
}