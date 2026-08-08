using _253502_Chertok_lab3.Entities;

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

ticketWindow.AddCreatedTarif(Minsk_Dubai);
ticketWindow.AddCreatedTarif(Minsk_Moskva);
ticketWindow.AddCreatedTarif(Minsk_Warshava);
ticketWindow.AddCreatedPerson(Kirill);
ticketWindow.AddCreatedPerson(Pasha);
ticketWindow.AddCreatedPerson(Artur);

ticketWindow.BuyTicket(Kirill.Name, Minsk_Dubai);
ticketWindow.BuyTicket(Kirill.Name, Minsk_Moskva);
ticketWindow.BuyTicket(Kirill.Name, Minsk_Warshava);

ticketWindow.BuyTicket(Pasha.Name, Minsk_Warshava);
ticketWindow.BuyTicket(Pasha.Name, Minsk_Dubai);

ticketWindow.BuyTicket(Artur.Name, Minsk_Warshava);

List<string> f1 = ticketWindow.GetTarifsSortedByPrice();
foreach (string f in f1)
{
    Console.WriteLine(f);
}

Console.WriteLine(ticketWindow.GetSumTickets());
Console.WriteLine(ticketWindow.GetPersonPayment(Kirill.Name));
Console.WriteLine(ticketWindow.GetPersonPaymentName(Kirill.Name));
Console.WriteLine(ticketWindow.NumPersonsUpPayment(10));

var f7 = ticketWindow.GetSumList();
foreach (var item in f7)
{
    Console.WriteLine($"{item}");
}
