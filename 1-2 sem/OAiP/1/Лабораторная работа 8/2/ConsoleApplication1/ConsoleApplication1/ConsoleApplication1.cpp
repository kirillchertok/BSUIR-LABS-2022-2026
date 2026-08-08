#include <iostream>
#include <fstream>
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
struct person
{
    int number{};
    string NSP;
    string adress;
    int date{};
    int year{};
    int month{};
};
void menu()
{
    printf("1)Create structure and put information in it\n");
    printf("2)Add information\n");
    printf("3)Delete information\n");
    printf("4)Change information\n");
    printf("5)Check information\n");
    printf("6)Delete elements which have same adress or name\n");
    printf("7)Exit programm\n");
}
person* AddStruct(int num, person* obj)
{
    if (num == 0)
    {
        obj = new person[num + 1];
    }
    else
    {
        person* tempObj = new person[num + 1];
        for (int i = 0; i < num; i++)
        {
            tempObj[i] = obj[i];
        }
        delete[] obj;
        obj = tempObj;
    }
    return obj;
}
void putinformation(person* &obj , int &num)
{
    fstream fs("C:\\253506\\input.txt", ios::in);
    int i = num;
    do
    {
        obj = AddStruct(i,obj);
        fs >> obj[i].number;
        char a;
        fs >> obj[i].NSP;
        while (fs.get(a))
        {
            if (a == '\n')
            {
                break;
            }
            obj[i].NSP.push_back(a);
        }
        while (fs.get(a))
        {
            if (a == '\n')
            {
                break;
            }
            obj[i].adress.push_back(a);
        }
        fs >> obj[i].date;
        fs >> obj[i].month;
        fs >> obj[i].year;
        i++;
        if (fs.eof())
        {
            continue;
        }
        num = i + 1;
    } while (i < num);
    fs.close();
}
void information(int num, person* obj)
{
    for (int i = 0; i < num; i++)
    {
        if (obj[i].number != -1)
        {
            printf("%d", (i + 1));
            printf(" Client\n");
            printf("--------------\n");
            printf("Number : ");
            printf("%d", obj[i].number);
            printf("\n");
            printf("Name : ");
            printf("%s", obj[i].NSP.c_str());
            printf("\n");
            printf("Adress : ");
            printf("%s", obj[i].adress.c_str());
            printf("\n");
            printf("Date : ");
            printf("%d", obj[i].date);
            printf(".");
            printf("%d", obj[i].month);
            printf(".");
            printf("%d", obj[i].year);
            printf("\n");
            printf("--------------\n");
        }
    }
}
void addinformation(person* obj, int num)
{
    printf("Enter information for ");
    printf("%d", num + 1);
    printf(" element\n");
    printf("number :");
    //scanf_s("%d", &obj[num].number);
    obj[num].number = InputMenu();
    printf_s("name(full) : ");
    getline(cin, obj[num].NSP);
    getline(cin, obj[num].NSP);
    printf_s("adress : ");
    getline(cin, obj[num].adress);
    printf_s("date(date,month,year) : ");
    //scanf_s("%d", &obj[num].date);
    //scanf_s("%d", &obj[num].month);
    //scanf_s("%d", &obj[num].year);
    obj[num].date = InputMenu();
    obj[num].month = InputMenu();
    obj[num].year = InputMenu();
    printf("\n");
}
void addinformationtooutput(person* obj,int num)
{
    if (obj[num].number != -1)
    {
        fstream fs("C:\\253506\\output.txt", ios::out | ios::app);
        fs << obj[num].number << "\n" << obj[num].NSP << "\n" << obj[num].adress << "\n" << obj[num].date << "." << obj[num].month << "." << obj[num].year << "\n";
        fs.close();
    }
}
void deleteinformation(person* obj,int &num)
{
    printf("Which element want to delete?\n");
    int element;
    //scanf_s("%d", &element);
    element = InputMenu();
    if (num > 2)
    {
        for (int i = element - 1; i < num; i++) {
            swap(obj[i], obj[i + 1]);
            if (i + 1 == num - 1)
            {
                break;
            }
        }
    }
    obj[num - 1].number = -1;
    num--;
}
void deleteinformation1(person* obj, int num,int j)
{
    if (num > 2)
    {
        for (int i = j - 1; i < num; i++) {
            swap(obj[i], obj[i + 1]);
            if (i + 1 == num - 1)
            {
                break;
            }
        }
    }
    obj[num - 1].number = -1;
}
void changeinformation(person* obj, int num)
{
    printf("Which element(persson) information want to change?\n");
    int element;
    //scanf_s("%d", &element);
    element = InputMenu();
    printf("What want to change 1 for name , 2 for data , 3 for adress , 4 for numbers, 0 for all element\n");
    int ok;
    //scanf_s("%d", &ok);
    ok = InputMenu();
    if (ok == 1)
    {
        printf_s("name : ");
        getline(cin, obj[element - 1].NSP);
        getline(cin, obj[element - 1].NSP);
    }
    if (ok == 2)
    {
        printf_s("date when device was given(date,month,year) : ");
        scanf_s("%d", &obj[element - 1].date);
        scanf_s("%d", &obj[element - 1].month);
        scanf_s("%d", &obj[element - 1].year);
    }
    if (ok == 3)
    {
        printf_s("adress : ");
        getline(cin, obj[element - 1].adress);
        getline(cin, obj[element - 1].adress);
    }
    if (ok == 4)
    {
        printf_s("number : ");
        scanf_s("%d", &obj[element - 1].number);
    }
    if (ok == 0)
    {
        printf_s("name : ");
        getline(cin, obj[element - 1].NSP);
        getline(cin, obj[element - 1].NSP);
        printf_s("adress : ");
        getline(cin, obj[element - 1].adress);
        printf_s("date when device was given(date,month,year) : ");
        scanf_s("%d", &obj[element - 1].date);
        scanf_s("%d", &obj[element - 1].month);
        scanf_s("%d", &obj[element - 1].year);
        printf("\n");
    }
}
void sort(person* obj, int &num)
{
    printf_s("What to delete by name or by adress? Enter 0 for name , 1 for adress\n");
    int parametr;
    /*scanf_s("%d", &parametr);*/
    //cin >> parametr;
    parametr = InputMenu();
    if (parametr == 0)
    {
        printf("Elements with what name(full) you want to delete?\n");
        string s;
        getline(cin, s);
        getline(cin, s);
        for (int i = 0; i < num; i++)
        {
            if (obj[i].NSP == s)
            {
                deleteinformation1(obj, num, i);
                num--;
            }
        }
    }
    if (parametr == 1)
    {
        printf("Elements with what adress you want to delete?\n");
        string s;
        getline(cin, s);
        getline(cin, s);
        for (int i = 0; i < num; i++)
        {
            if (obj[i].adress == s)
            {
                deleteinformation1(obj, num, i);
                num--;
            }
        }
    }
}
int main()
{
    fstream fs("C:\\253506\\output.txt", ios::out | ios::trunc);
    int zxc = 1;
    person* arr = new person[zxc];
    int n = 0;
    for (;;)
    {
        menu();
        int function;
        //scanf_s("%d", &function);
        function = InputMenu();
        system("cls");
        if (function == 1)
        {
            fstream fs("C:\\253506\\output.txt", ios::out | ios::trunc);
            putinformation(arr, n);
            for (int i = 0; i < n; i++)
            {
                addinformationtooutput(arr, i);
            }
            system("cls");
        }
        if (function == 2)
        {
            int govno = n;
            printf_s("Enter , how many elemets you want to add\n");
            int num;
            //scanf_s("%d", &num);
            num = InputMenu();
            do
            {
                arr = AddStruct(govno, arr);
                addinformation(arr, govno);
                govno++;
            } while (govno < n + num);
            for (int i = n; i < n + num; i++)
            {
                 addinformationtooutput(arr, i);
            }
            n = n + num;
            system("cls");
        }
        if (function == 3)
        {
            deleteinformation(arr, n);
            fstream fs("C:\\253506\\output.txt", ios::out | ios::trunc);
            for (int i = 0; i < n; i++)
            {
                addinformationtooutput(arr, i);
            }
            system("cls");
        }
        if (function == 4)
        {
            changeinformation(arr, n);
            fstream fs("C:\\253506\\output.txt", ios::out | ios::trunc);
            for (int i = 0; i < n; i++)
            {
                addinformationtooutput(arr, i);
            }
            system("cls");
        }
        if (function == 5)
        {
            information(n, arr);
        }
        if (function == 6)
        {
            sort(arr, n);
            fstream fs("C:\\253506\\output.txt", ios::out | ios::trunc);
            for (int i = 0; i < n; i++)
            {
                addinformationtooutput(arr, i);
            }
            system("cls");
        }
        if (function == 7)
        {
            delete[] arr;
            return 0;
        }
        if (function > 8 || function < 1)
        {
            printf("ERROR\n");
        }
    }
}