using ClassLibrary;

class Program
{
    public static async Task Main(string[] args)
    {
        List<Students> students = new List<Students>();

        var rnd = new Random();
        for (int i = 0; i < 1000; i++)
        {
            Students student = new Students();
            student.Id = i;
            student.Name = $"Студент {i}";
            student.AvarageScore = rnd.NextDouble()*10;
            students.Add(student);
        }

        StreamServices<Students> streamService = new StreamServices<Students>();

        IProgress<string> progress = new Progress<string>();

        MemoryStream memoryStream = new MemoryStream();

        streamService.WriteToStreamAsync(memoryStream, students, progress);
        //Console.WriteLine("Привет1");
        Thread.Sleep(100);
        var t1 = streamService.CopyFromStreamAsync(memoryStream, "file.txt", progress);
        //Console.WriteLine("Привет2");

        Task.WaitAll(t1);

        Console.WriteLine(await streamService.GetStatisticsAsync("file.txt", (Students car) => car.AvarageScore >= 9));
    }
}
