while(true)
{
    Console.WriteLine("Введите x");
    int x = Convert.ToInt32(Console.ReadLine());
    Console.WriteLine("Введите y");
    int y = Convert.ToInt32(Console.ReadLine());
    if(((y == x) && (x <= 0 || y <= 0)) 
        || ((x >= -23 && x <= 0) && y == 0) 
        || ((y <= 0 && y >= -23) && x == -23) )
    {
        Console.WriteLine("На границе");
    }
    else if((x / y >= 1 && x % y > 0) && x < 0 && y < 0)
    {
        Console.WriteLine("Входит");
    }
    else if(x / y < 1 || (x > 0 || y > 0))
    {
        Console.WriteLine("Не входит");
    }
    Console.WriteLine("Желаете продолжить?\n1 - Да\n2 - Нет");
    int no = Convert.ToInt32(Console.ReadLine());
    if(no == 2)
    {
        return;
    }
}
