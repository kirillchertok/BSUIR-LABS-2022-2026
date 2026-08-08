using _253502_Chertok_lab4;
using System;

string folderPath = "Chertok_lab4";
if(Directory.Exists(folderPath))
{
    Directory.Delete(folderPath, true);
}
Directory.CreateDirectory(folderPath);
string[] extensions = { ".txt", ".rtf", ".dat" };
Random random = new Random();
for (int i = 0; i < 6; i++)
{
    string randomFileName = Path.GetRandomFileName().Replace(".", "");
    string randomExtension = extensions[random.Next(extensions.Length)];
    string filePath = Path.Combine(folderPath, randomFileName + randomExtension);

    using (FileStream fs = File.Create(filePath)) { }
}
var files = Directory.GetFiles(folderPath);
Console.WriteLine("Список файлов : ");
foreach (var file in files)
{
    string fileName = Path.GetFileName(file);
    string fileExtension = Path.GetExtension(file);
    Console.WriteLine($"Файл: {fileName} имеет расширение {fileExtension}");
}
Console.WriteLine("-----------------");


List<Student> students = new List<Student>();
for (int i = 0;i < 6;i++)
{
    int randomage = random.Next(18, 26);
    students.Add(new Student(randomage, Path.GetRandomFileName().Remove(randomage - 15) + "-" + "Студент" + (i + 1).ToString(),randomage % 2 == 0 ? true : false));
}
List<Student> students1 = new List<Student>();


FileS fileS = new FileS();
string rFileName = Path.GetRandomFileName().Replace(".","") + ".txt";
string rFileName2 = Path.GetRandomFileName().Replace(".", "") + ".txt";
fileS.SaveData(students, rFileName);
File.Move(rFileName, rFileName2);
foreach (var student in fileS.ReadFile(rFileName2))
{
    students1.Add(student);
}
File.Delete(rFileName2);


var SortStudentN = students1.OrderBy(student => student, new MyCustomComparer()).ToList();
Console.WriteLine("Списко студентов : ");
foreach (Student student in students)
{
    if(student.OTchislen)
    {
        Console.WriteLine($"{student.Name} , {student.Age}, отчислен");
    }
    else
    {
        Console.WriteLine($"{student.Name} , {student.Age}, не отчислен");
    }
}
Console.WriteLine("-----------------");
Console.WriteLine("Списко отсортированных студентов по имени , полученный из файла : ");
foreach (Student student in SortStudentN)
{
    if (student.OTchislen)
    {
        Console.WriteLine($"{student.Name} , {student.Age}, отчислен");
    }
    else
    {
        Console.WriteLine($"{student.Name} , {student.Age}, не отчислен");
    }
}
var SortStudentA = students.OrderBy(student => student.Age).ToList();
Console.WriteLine("-----------------");
Console.WriteLine("Списко отсортированных студентов по возрасту : ");
foreach (Student student in SortStudentA)
{
    if (student.OTchislen)
    {
        Console.WriteLine($"{student.Name} , {student.Age}, отчислен");
    }
    else
    {
        Console.WriteLine($"{student.Name} , {student.Age}, не отчислен");
    }
}
