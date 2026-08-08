using lab4;
internal class Program
{
    private static void Main()
    {
        Airport airport = Airport.getInstance();
        airport.setAirportName("Domodedovo");
        airport.setAmountplaces(100);
        int cost = 10;
        int amount = 75;
        airport.intializetickets(cost,amount);
        Console.WriteLine(airport.getAiroportName());
        Console.WriteLine(airport.getAmountplaces());
        airport.getticketsinf();
        //
        airport.DownCost();
        airport.getticketsinf();
    }
}