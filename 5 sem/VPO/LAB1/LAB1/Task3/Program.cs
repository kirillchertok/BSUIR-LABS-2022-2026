public class Task3Functions 
{
    public double checkNumber(string? input)
    {
        double num = 0;

        if (string.IsNullOrEmpty(input) || input.Length >= 20)
        {
            return -1;
        }

		if (input.Contains("."))
        {
            input = input.Replace(".", ",");
        }

		double.TryParse(input, out num);
        if (num <= 0)
        {
            return -1;
        }

        return num;
    }

    public double checkInputNumber(string textInput, string textError)
    {
        double num = 0;
        bool errorFlag = true;

        while (errorFlag)
        {
            Console.WriteLine(textInput);
            num = checkNumber(Console.ReadLine());

            if (num == -1)
            {
                Console.WriteLine(textError);
                continue;
            }
            errorFlag = false;
        }

        return num;
    }

    public void Run()
    {
        while (true)
        {
            string? continueCheck = "";
            try
            {
                double width = checkInputNumber("Введите ширину: ", "Ошибка в вводе ширины");
                double length = checkInputNumber("Введите длину: ", "Ошибка в вводе длины");

                double square = checked(width * length);

                Console.WriteLine($"Площадь равна: {width} * {length} = {square}");
            }
            catch (Exception e)
            {
                Console.WriteLine($"{e.Message}");
            }
            finally
            {
                Console.WriteLine("Желаете продолжить/повторить? Введите +, если да или все что угодно, если нет");
                continueCheck = Console.ReadLine();
            }
            if (continueCheck != "+")
            {
                break;
            }
            else
            {
                continueCheck = "";
            }
        }
    }
}

class Program
{
    static void Main(string[] args)
    {
        Task3Functions task3 = new Task3Functions();
        task3.Run();
    }
}
