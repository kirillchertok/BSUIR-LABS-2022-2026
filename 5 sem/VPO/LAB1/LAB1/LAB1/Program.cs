public class Task1Functions
{
    public void PrintGreeting()
    {
        Console.WriteLine("Hello, World!");
        Console.WriteLine("Andhiagain!");
    }
    public string GenerateExclamationString()
    {
        Random rnd = new Random();
        string exclamation = "";
        int numberOfExclmination = rnd.Next(5, 50);

        for (int i = 0; i < numberOfExclmination; i++)
        {
            exclamation += "!";
        }

        return exclamation;
    }
    public void Run()
    {
        PrintGreeting();
        string exclamation = GenerateExclamationString();
        Console.WriteLine(exclamation);
    }
}

class Program
{
    static void Main(string[] args)
    {   
        Task1Functions task = new Task1Functions();
        task.Run();
    }
}