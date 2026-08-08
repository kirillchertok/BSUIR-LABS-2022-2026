while (true)
{
    Console.WriteLine("Введите трехзначное число");
    int a = Convert.ToInt32(Console.ReadLine());
    string b = a.ToString();
    
    if (b.Length != 3)
    {
        Console.WriteLine("Ошибка , число не трехзначное");
        return;
    }
    else
    {
        int secnum = Convert.ToInt32(b[1]);
        int lastnum = Convert.ToInt32(b[2]);
        if (secnum > lastnum)
        {
            Console.WriteLine("Второе число больше");
        }
        else if (secnum < lastnum)
        {
            Console.WriteLine("Последнее число больше");
        }
        else if (secnum == lastnum)
        {
            Console.WriteLine("Числа равны");
        }
    }
    Console.WriteLine("Желаете продолжить?\n1 - Да\n2 - Нет");
    int no = Convert.ToInt32(Console.ReadLine());
    if(no == 2)
    {
        return;
    }

}