using lab8;
class Program
{
    static void Main(string[] args)
    {
        Airport airport = new Airport();

        Tariff regularTariff = new Tariff("Нью Йорк", 1000, new RegularTransportationCostStrategy());
        Tariff discountedTariff = new Tariff("Лондон", 1500, new DiscountedTransportationCostStrategy(0.2));
        airport.AddTariff(regularTariff);
        airport.AddTariff(discountedTariff);

        string maxCostDestination = airport.FindMaxCostDestination();
        Console.WriteLine("Маршрут с максимальной стоимостью: " + maxCostDestination);
    }
}
