public class Task5Functions 
{
    public List<string> getFiles(string path, string extension)
    {
        try
        {
            List<string> targetFiles = new List<string>();

            var files = Directory.GetFiles(path);
            var folders = Directory.GetDirectories(path);

            if (files.Length != 0)
            {
                foreach (var file in files)
                {
                    if (Path.GetExtension(file) == extension)
                    {
                        targetFiles.Add(file);
                    }
                }
            }

            if (folders.Length != 0)
            {
                foreach (var folder in folders)
                {
                    var newFiles = getFiles(folder, extension);
                    targetFiles.AddRange(newFiles);
                }
            }

            return targetFiles;
        }
        catch (Exception ex)
        {
            return new List<string> { "Ошибка", ex.Message };
        }

    }
    public void Run(string folderName, string fileExtension)
    {
        string path = $"C:\\{folderName}";

        List<string> files = new List<string>();

        try
        {
            if (!Directory.Exists(path))
            {
                throw new Exception("Не найдена папка");
            }
            else
            {
                files = getFiles(path, fileExtension);

                if (files.Count != 0)
                {
                    if (files[0] == "Ошибка")
                    {
                        throw new Exception(files[1]);
                    }
                }
            }
        }
        catch (Exception ex)
        {
            Console.WriteLine(ex.Message);
        }
        if(files.Count > 0)
        {
            foreach (string file in files)
            {
                Console.WriteLine(file);
            }
        }
        else
        {
            Console.WriteLine("Файлы не найдены");
        }
    }
}

class StartClass
{
    static void Main(string[] args)
    {
		Console.InputEncoding = System.Text.Encoding.GetEncoding("utf-16");

		string folderName = args[0];
        string fileExtension = args[1];

        Task5Functions task = new Task5Functions();
        task.Run(folderName, fileExtension);
    }
}