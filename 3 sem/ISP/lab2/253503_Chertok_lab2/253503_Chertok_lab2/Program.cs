using _253502_Chertok_lab2.Collections;
using _253502_Chertok_lab2.Entities;
using _253502_Chertok_lab2.Exprecions;

string name_1 = "Кирилл";
int passport_1 = 123456789;
string name_2 = "Паша";
int passport_2 = 987654321;
string name_3 = "Артур";
int passport_3 = 567843210;

Tarif Minsk_Warshava = new Tarif("Минск", "Варшава", 100);
Tarif Minsk_Moskva = new Tarif("Минск", "Москва", 75);
Tarif Minsk_Dubai = new Tarif("Минск", "Дубай", 100);

Person Kirill = new Person(name_1, passport_1);
Person Pasha = new Person(name_2, passport_2);
Person Artur = new Person(name_3, passport_3);

TicketWindow ticketWindow = new();

Journal journal = new();
ticketWindow.addPerson += journal.Log;
ticketWindow.addTarif += journal.Log;
ticketWindow.addBuyTicket += (string message) => Console.WriteLine(message);


ticketWindow.AddCreatedPerson(Kirill);

ticketWindow.AddCreatedTarif(Minsk_Dubai);

Console.WriteLine("Журнал :");
journal.GetLogs();

Console.WriteLine("-----------------------------------------------");

ticketWindow.BuyTicket(Kirill.Name, Minsk_Dubai);

Console.WriteLine("-----------------------------------------------");

MyCustomCollection<int> collection = new MyCustomCollection<int>();

collection.Add(1);
collection.Add(2);
collection.Add(3);
collection.Add(4);

Console.WriteLine("Элементы коллекции");
foreach (var item in collection)
{
    Console.Write(item);
}
Console.WriteLine();

collection.Remove(1);

Console.WriteLine("Элементы коллекции");
foreach (var item in collection)
{
    Console.Write(item);
}
Console.WriteLine();

try
{
    collection.Remove(10);
}
catch (NotFound ex)
{
    Console.WriteLine(ex.Message);
}

try
{
    int v = collection[10];
}
catch (IndexOutOfRangeException ex)
{
    Console.WriteLine(ex.Message);
}
