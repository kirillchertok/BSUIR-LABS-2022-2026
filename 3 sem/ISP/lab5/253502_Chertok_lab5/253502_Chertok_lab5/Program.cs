using Lab5.Domain;
using SerializerLib;

List<Planet> planets = new List<Planet>();
Planet planet1 = new Planet("planet1",100);
Planet planet2 = new Planet("planet2",200);
planet1.AddSputnik(new Sputnik("sputnik11", 70));
planet1.AddSputnik(new Sputnik("sputnik12", 80));
planet2.AddSputnik(new Sputnik("sputnik21", 65));
planet2.AddSputnik(new Sputnik("sputnik22", 75));
planets.Add(planet1);
planets.Add(planet2);

Serializer serializer = new Serializer();
serializer.SerializeByLINQ(planets,"file.linq");
serializer.SerializeXML(planets, "file.xml");
serializer.SerializeJSON(planets, "file.json");

List<Planet> COPYplanetsJSON = serializer.DeSerializeJSON("file.json").ToList();
List<Planet> COPYplanetsXML = serializer.DeSerializeXML("file.xml").ToList();
List<Planet> COPYplanetsLINQ = serializer.DeSerializeByLINQ("file.linq").ToList();
for (int i = 0;i < 2; i++)
{
    if(i == 0)
    {
        Console.WriteLine($"Сравнение с JSON({i + 1}) : {planet1.Equals(COPYplanetsJSON[0])}");
    }
    else
    {
        Console.WriteLine($"Сравнение с JSON({i + 1}) : {planet2.Equals(COPYplanetsJSON[1])}");
    }
}
for (int i = 0; i < 2; i++)
{
    if (i == 0)
    {
        Console.WriteLine($"Сравнение с XML({i + 1}) : {planet1.Equals(COPYplanetsXML[0])}");
    }
    else
    {
        Console.WriteLine($"Сравнение с XML({i + 1}) : {planet2.Equals(COPYplanetsXML[1])}");
    }
}
for (int i = 0; i < 2; i++)
{
    if (i == 0)
    {
        Console.WriteLine($"Сравнение с LINQ({i + 1}) : {planet1.Equals(COPYplanetsLINQ[0])}");
    }
    else
    {
        Console.WriteLine($"Сравнение с LINQ({i + 1}) : {planet2.Equals(COPYplanetsLINQ[1])}");
    }
}
Console.WriteLine();
Console.WriteLine("JSON FILE : ");
foreach (Planet planet in serializer.DeSerializeJSON("file.json"))
{
    Console.WriteLine(planet.Name);
    Console.WriteLine(planet.Volue);
    foreach (var sputnik in planet.Sputniks)
    {
        Console.WriteLine($"{sputnik.Name} {sputnik.Distance}");
    }
    Console.WriteLine();
}

Console.WriteLine("XML FILE : ");
foreach (Planet planet in serializer.DeSerializeXML("file.xml"))
{
    Console.WriteLine(planet.Name);
    foreach (var sputnik in planet.Sputniks)
    {
        Console.WriteLine($"{sputnik.Name} {sputnik.Distance}");
    }
    Console.WriteLine();
}

Console.WriteLine("LINQ FILE : ");
foreach (Planet planet in serializer.DeSerializeByLINQ("file.linq"))
{
    Console.WriteLine(planet.Name);
    foreach (var sputnik in planet.Sputniks)
    {
        Console.WriteLine($"{sputnik.Name} {sputnik.Distance}");
    }
    Console.WriteLine();
}

