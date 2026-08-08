using ClassLibrary;
IntergarlCalc integral = new IntergarlCalc();
integral.Step = 0.00000001;
integral.ProcentEvent += (percent) =>
{
    int id = Thread.CurrentThread.ManagedThreadId;
    int progressBar = (int)(percent + 0.01) / 5;
    lock (Console.Out)
    {
        //Console.Clear();
        Console.SetCursorPosition(0, id);
        Console.WriteLine($" ID потока : {id}. Шкала прогресса : [{"=".Repeat(progressBar)}{">".Repeat((progressBar < 20) ? 1 : 0)}{" ".Repeat(19 - progressBar)}]{percent:F1}%]");
    }
};
integral.EndEvent += (resault) =>
{
    int id = Thread.CurrentThread.ManagedThreadId;
    lock (Console.Out)
    {
        //Console.Clear();
        Console.SetCursorPosition(0, id+6);
        Console.WriteLine($" ID закончившегося потока : {id}. Результат : {resault}");
    }
};
integral.TimeEvent += (time) =>
{
    int id = Thread.CurrentThread.ManagedThreadId;
    lock (Console.Out)
    {
        //Console.Clear();
        Console.SetCursorPosition(64, id);
        Console.WriteLine($" Время выполнения : {time}ms. Приоритет потока :" + Thread.CurrentThread.Priority.ToString());
    }
};



Thread thread1 = new Thread(integral.Integrate);
thread1.Priority = ThreadPriority.Highest;
thread1.Start();

Thread thread2 = new Thread(integral.Integrate);
thread2.Priority = ThreadPriority.Lowest;
thread2.Start();

Thread thread3 = new Thread(integral.Integrate);
thread3.Start();

Thread thread4 = new Thread(integral.Integrate);
thread4.Start();

Thread thread5 = new Thread(integral.Integrate);
thread5.Start();

public static class StringExtensions
{
    public static string Repeat(this string value, int count)
    {
        count = Math.Max(0, count);
        return string.Concat(Enumerable.Repeat(value, count));
    }
}
