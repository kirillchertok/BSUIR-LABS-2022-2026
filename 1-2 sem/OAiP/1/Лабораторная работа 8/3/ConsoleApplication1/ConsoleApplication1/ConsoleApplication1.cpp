#include <iostream>
#include <string>
#include <Windows.h>
#include <fstream>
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
class person
{
public:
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
    void addinformation(person* obj, int num)
    {
        printf("Enter information for ");
        printf("%d", num + 1);
        printf(" student\n");
        printf_s("name(full) : ");
        getline(cin, obj[num].name);
        getline(cin, obj[num].name);
        printf_s("mathexam point : ");
        obj[num].mathexam = InputMenu();
        printf_s("phyisicsexam point : ");
        obj[num].phyisicsexam = InputMenu();
        printf_s("russianexam point : ");
        obj[num].russianexam = InputMenu();
        obj[num].zxc.averagepoint = (obj[num].mathexam + obj[num].phyisicsexam + obj[num].russianexam) / 3.0;
        printf("\n");
    }
    void information(int num, person* obj)
    {
        for (int i = 0; i < num; i++)
        {
            if (obj[i].zxc.averagepoint != -1)
            {
                printf("%d", (i + 1));
                printf(" Student\n");
                printf("--------------\n");
                printf("Name : ");
                printf("%s", obj[i].name.c_str());
                printf("\n");
                printf_s("mathexam point : ");
                printf("%d", obj[i].mathexam);
                printf("\n");
                printf_s("phyisics point : ");
                printf("%d", obj[i].phyisicsexam);
                printf("\n");
                printf_s("russian point : ");
                printf("%d", obj[i].russianexam);
                printf("\n");
                printf("average point : ");
                printf("%f", obj[i].zxc.averagepoint);
                printf("\n");
                printf("--------------\n");
            }
        }
    }
    void information_1(person* obj, int i)
    {
        printf("%d", (i + 1));
        printf(" Student\n");
        printf("--------------\n");
        printf("Name : ");
        printf("%s", obj[i].name.c_str());
        printf("\n");
        printf_s("mathexam point : ");
        printf("%d", obj[i].mathexam);
        printf("\n");
        printf_s("phyisics point : ");
        printf("%d", obj[i].phyisicsexam);
        printf("\n");
        printf_s("russian point : ");
        printf("%d", obj[i].russianexam);
        printf("\n");
        printf("average point : ");
        printf("%f", obj[i].zxc.averagepoint);
        printf("\n");
        printf("--------------\n");
    }
    double average(person* obj, int num)
    {
        double sum = 0;
        for (int i = 0; i < num; i++)
        {
            sum += obj[i].zxc.averagepoint;
        }
        return sum / num;
    }
    int deleteeorchangelement(person* obj, int& num)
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
            //cin >> element;
            element = InputMenu();
            printf("What want to change 1 for name , 2 for math exam , 3 for phyisics exam , 4 for russain exam , 5 for all element\n");
            int ok;
            //scanf_s("%d", &ok);
            //cin >> ok;
            ok = InputMenu();
            if (ok == 1)
            {
                printf_s("name : ");
                getline(cin, obj[element - 1].name);
                getline(cin, obj[element - 1].name);
            }
            if (ok == 2)
            {
                printf_s("mathexam point : ");
                scanf_s("%d", &obj[num].mathexam);
            }
            if (ok == 3)
            {
                printf_s("phyisicsexam point : ");
                scanf_s("%d", &obj[num].phyisicsexam);
            }
            if (ok == 4)
            {
                printf_s("russianexam point : ");
                scanf_s("%d", &obj[num].russianexam);
            }
            if (ok == 5)
            {
                printf_s("name : ");
                getline(cin, obj[element - 1].name);
                getline(cin, obj[element - 1].name);
                printf_s("mathexam point : ");
                scanf_s("%d", &obj[num].mathexam);
                printf_s("phyisicsexam point : ");
                scanf_s("%d", &obj[num].phyisicsexam);
                printf_s("russianexam point : ");
                scanf_s("%d", &obj[num].russianexam);
                printf("\n");
            }
            return element;
        }
        if (flag == 0)
        {
            printf("Which element want to delete?\n");
            int element;
            /*scanf_s("%d", &element);*/
            //cin >> element;
            element = InputMenu();
            for (int i = element - 1; i < num; i++) {
                swap(obj[i], obj[i + 1]);
                if (i + 1 == num - 1)
                {
                    break;
                }
            }
            obj[num - 1].zxc.averagepoint = -1;
            num--;
        }
    }
    void goodstudent(person* obj, int num)
    {
        double asd = average(obj, num);
        for (int i = 0; i < num; i++)
        {
            if (obj[i].zxc.averagepoint > asd)
            {
                information_1(obj,i);
            }
        }
    }
    void find(person* obj, int num)
    {
        printf("What do you want to find?\n");
        printf("To find by exam resaults enter 1 , to find by name  enter 2 , to find by average point\n");
        int otchislen;
        int drist;
        //scanf_s("%d", &otchislen);
        otchislen = InputMenu();
        if (otchislen == 2)
        {
            printf("What name do you want to find?Please enter full name\n");
            string s;
            getline(cin, s);
            for (int i = 0; i < num; i++)
            {
                if (s == obj[i].name)
                {
                    information_1(obj,i);
                }
            }
        }
        if (otchislen == 1)
        {
            printf("What exam resault do you to find?Enter 1 for math , 2 for phyisics , 3 for russian\n");
            int number;
            //scanf_s("%d", &number);
            number = InputMenu();
            printf("What resault you want?");
            if (number == 1)
            {
                //cin >> drist;
                drist = InputMenu();
                for (int i = 0; i < num; i++)
                {
                    if (drist == obj[i].mathexam)
                    {
                        information_1(obj,i);
                    }
                }
            }
            if (number == 2)
            {
                //cin >> drist;
                drist = InputMenu();
                for (int i = 0; i < num; i++)
                {
                    if (drist == obj[i].phyisicsexam)
                    {
                        information_1(obj, i);
                    }
                }
            }
            if (number == 3)
            {
                //cin >> drist;
                drist = InputMenu();
                for (int i = 0; i < num; i++)
                {
                    if (drist == obj[i].russianexam)
                    {
                        information_1(obj, i);
                    }
                }
            }
        }
        if (otchislen == 0)
        {
            printf("What resault you want?");
            double average;
            cin >> average;
            for (int i = 0; i < num; i++)
            {
                if (average == obj[i].zxc.averagepoint)
                {
                     information_1(obj, i);
                }
            }
        }
    }
    void sort(person* obj, int num)
    {
        int min = 0;
        int buf = 0;
        for (int i = 0; i < num; i++)
        {
            min = i;
            for (int j = i + 1; j < num; j++)
            {
                min = (obj[j].phyisicsexam < obj[min].phyisicsexam) ? j : min;
            }
            if (i != min)
            {
                buf = obj[i].phyisicsexam;
                swap(obj[i].mathexam, obj[min].mathexam);
                swap(obj[i].phyisicsexam, obj[min].phyisicsexam);
                swap(obj[i].russianexam, obj[min].russianexam);
                swap(obj[i].zxc.averagepoint, obj[min].zxc.averagepoint);
                swap(obj[i].name, obj[min].name);
                obj[min].phyisicsexam = buf;
            }
        }
    }
private:
    string name;
    int mathexam;
    int phyisicsexam;
    int russianexam;
    union
    {
        double averagepoint;
    }zxc;
};
void menu()
{
    printf_s("Enter a number , which function you want to use\n");
    printf_s("1)Create structure on N elements\n");
    printf_s("2)Check information in structure\n");
    printf_s("3)Add person in structure\n");
    printf_s("4)Show avarage point in university\n");
    printf_s("5)Delete or change element\n");
    printf_s("6)Show students who have average point higher than average point in university\n");
    printf_s("7)The function of searching and displaying structures with a given value element\n");
    printf_s("8)Sort students by physics exam resault\n");
    printf_s("9)Exit programm\n");
}
int main()
{
    setlocale(LC_ALL, "Russian");
    system("cls");
    printf("Ведомость абитуриентов, сдавших вступительные экзамены "
        "в университет, содержит ФИО абитуриента и его оценки.Определить"
        "средний балл по университету и вывести список абитуриентов, средний балл"
        "которых выше среднего балла по университету(сортировка выбором по"
           " возрастанию)\n\n\n");
    person Person;
    int zxc = 1;
    int lox = 0;
    person* arr = new person[zxc];
    int bytesize;
    fstream file;
    file.open("file.bin", std::ios::out);
    file.close();
    for (;;)
    {
        bytesize = sizeof(person);
        menu();
        int function ;
        //scanf_s("%d", &function);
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
                arr = Person.AddStruct(govno,arr);
                Person.addinformation(arr, govno);
                govno++;
                lox = num;
            } while (govno < num);
            file.open("file.bin", ios::binary | ios::app);
            for (int i = 0; i < lox; ++i) 
            {
                file.write((char*)&arr[i], sizeof(person));
            }
            file.close();
            system("cls");
        }
        if (function == 2)
        {
            Person.information(lox, arr);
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
                arr = Person.AddStruct(govno, arr);
                Person.addinformation(arr, govno);
                govno++;
            } while (govno < lox + num);
            lox = lox + num;
            file.open("file.bin", ios::binary | ios::app);
            for (int i = 0; i < lox; ++i)
            {
                file.write((char*)&arr[i], sizeof(person));
            }
            file.close();
            system("cls");
        }
        if (function == 4)
        {
            printf("Average point\n");
            double average = 0;
            average = Person.average(arr, lox);
            printf("%f",average);
            printf("\n");
        }
        if (function == 5)
        {
            int i = Person.deleteeorchangelement(arr, lox);
            FILE* file2;
            fopen_s(&file2, "file.bin", "rb+");
            fseek(file2, sizeof(person) * (i), 0);
            fwrite((char*)&Person, sizeof(person), 1, file2);
            fclose(file2);
            system("cls");
        }
        if (function == 6)
        {
            Person.goodstudent(arr, lox);
        }
        if (function == 7)
        {
            Person.find(arr, lox);
        }
        if (function == 8)
        {
            Person.sort(arr, lox);
        }
        if (function == 9)
        {
            delete[] arr;
            return 0;
        }
        if (function > 9 || function < 1)
        {
            printf_s("ERROR\n");
        }
    }
}