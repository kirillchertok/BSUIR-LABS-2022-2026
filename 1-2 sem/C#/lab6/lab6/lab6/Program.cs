using lab6;
var mohito = new Mohito("Мохито")
{
    Cost = 100
};
Console.WriteLine($"Название коктеля : {mohito.GetName()}");
Console.WriteLine($"Цена коктеля : {mohito.Cost}");
mohito.Shaked();
mohito.Bought();
var bloodymary = new BloodyMary("Кровавая мери")
{
    Cost = 120
};
Console.WriteLine($"Название коктеля : {bloodymary.GetName()}");
Console.WriteLine($"Цена коктеля : {bloodymary.Cost}");
bloodymary.Shaked();
bloodymary.Bought();

