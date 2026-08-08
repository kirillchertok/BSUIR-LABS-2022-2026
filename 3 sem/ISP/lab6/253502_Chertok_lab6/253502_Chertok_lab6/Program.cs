using _253502_Chertok_lab6;
using System.Reflection;

List<Employee> employees = new List<Employee>();
employees.Add(new Employee(20, "person1", true));
employees.Add(new Employee(23, "person2", false));
employees.Add(new Employee(18, "person3", true));
employees.Add(new Employee(25, "person4", true));
employees.Add(new Employee(21, "person5", true));

Assembly lib = Assembly.LoadFrom("C:\\253502\\ISP\\lab6\\253502_Chertok_lab6\\Lib\\bin\\Debug\\net7.0\\Lib.dll");
string fileName = "file.json";
Type? type = lib.GetType("Lib.FileService`1");
var genType = type.MakeGenericType(new[] { typeof(Employee) });
var instance = Activator.CreateInstance(genType);

genType.GetMethod("SaveData", BindingFlags.Instance | BindingFlags.Public)
                .Invoke(instance, new object[] { employees, fileName });
var list = (IEnumerable<Employee>)genType.GetMethod("ReadFile", BindingFlags.Instance | BindingFlags.Public)
                .Invoke(instance, new object[] { fileName });

foreach (var employee in list)
{
    Console.WriteLine($"{employee.Age} {employee.Name} {employee.Male}");
}
