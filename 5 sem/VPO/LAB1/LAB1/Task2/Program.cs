using System;
using System.Text;
public class Person
{
    public Person()
    {
        this.Name = "";
        this.SurName = "";
        this.Age = 0;
    }
    public Person(string? surName, string? name, int age)
    {
        Name = name;
        SurName = surName;
        Age = age;
    }

    public string? Name { get; set; }
    public string? SurName { get; set; }
    public int Age { get; set; }

}
public class Task2Functions
{
    public bool IsNumberContains(string input)
    {
        foreach (char c in input)
            if (Char.IsNumber(c))
                return true;
        return false;
    }

    public Person GetPersonFromInput()
    {
        string? surname = GetValidSurname();
        string? name = GetValidName();
        int age = GetValidAge();

        return new Person(surname, name, age);
    }

    public string GetValidSurname()
    {
        string? surname;
        while (true)
        {
            Console.WriteLine("Введите фамилию: ");
            surname = Console.ReadLine();
            if (string.IsNullOrEmpty(surname) || IsNumberContains(surname) || surname[0] == ' ')
            {
                Console.WriteLine("Ошибка ввода фамилии");
                continue;
            }
            break;
        }
        return surname;
    }
    public string GetValidName()
    {
        string? name;
        while (true)
        {
            Console.WriteLine("Введите имя: ");
            name = Console.ReadLine();
            if (string.IsNullOrEmpty(name) || IsNumberContains(name) || name[0] == ' ')
            {
                Console.WriteLine("Ошибка ввода имени");
                continue;
            }
            break;
        }
        return name;
    }

    public int GetValidAge()
    {
        int age;
        while (true)
        {
            Console.WriteLine("Введите возраст: ");
            if (int.TryParse(Console.ReadLine(), out age) && age > 0 && age <= 99)
            {
                break;
            }
            Console.WriteLine("Ошибка ввода возраста");
        }
        return age;
    }

    public void PrintPersonsAndStatistics(List<Person> persons)
    {
        if (persons.Count == 0)
        {
            Console.WriteLine("Нет данных для подсчета");
            return;
        }

        int oldest = persons[0].Age;
        int youngest = persons[0].Age;
        double totalAge = 0;

        foreach (Person person in persons)
        {

			if (oldest < person.Age) oldest = person.Age;
            if (youngest > person.Age) youngest = person.Age;
            totalAge += person.Age;

            Console.WriteLine($"{person.SurName}     {person.Name}     {person.Age}");
        }

        double averageAge = totalAge / persons.Count;
        Console.WriteLine("---------------");
        Console.WriteLine($"Самый маленький возраст - {youngest}");
        Console.WriteLine($"Самый большой возраст - {oldest}");
        Console.WriteLine($"Средний возраст - {Math.Round(averageAge, 2)}");
    }
    public void InputLoop(List<Person> persons)
    {
        while (true)
        {
            Person person = GetPersonFromInput();
            persons.Add(person);

            Console.WriteLine("Желаете продолжить/повторить? Введите +, если да или любой другой символ, если нет");
            string? continueCheck = Console.ReadLine();

            if (continueCheck != "+")
                break;
        }
    }
    public void AddDefaultPersons(List<Person> persons)
    {
        persons.Add(new Person("Chertok", "Kirill", 19));
        persons.Add(new Person("Sypron", "Arthur", 20));
        persons.Add(new Person("Abmetko", "Pasha", 18));
        persons.Add(new Person("Shopin", "Alexander", 24));
    }

    public void Run()
    {
        List<Person> persons = new List<Person>();

        //Console.WriteLine("? +/-");
        //string? check = Console.ReadLine();

        //if (check == "+")
        //{
        //    AddDefaultPersons(persons);
        //}
        //else
        //{
        //    InputLoop(persons);
        //}

        InputLoop(persons);

        PrintPersonsAndStatistics(persons);
    }
}
class Program
{
    static void Main(string[] args)
    {
		//Console.OutputEncoding = System.Text.Encoding.UTF8;
		//Console.InputEncoding = System.Text.Encoding.UTF8;

		Console.InputEncoding = System.Text.Encoding.GetEncoding("utf-16");

		Task2Functions task2 = new Task2Functions();
        task2.Run();
    }
}