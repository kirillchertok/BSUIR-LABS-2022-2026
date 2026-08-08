using System;
using System.IO;
using System.Net.Http;
using System.Threading.Tasks;

public class Task6Functions
{
    private readonly HttpClient _httpClient;

    public Task6Functions(HttpClient httpClient)
    {
        _httpClient = httpClient ?? throw new ArgumentNullException(nameof(httpClient));
    }

    public async Task<byte[]> DownloadFileAsync(string url)
    {
        if (string.IsNullOrWhiteSpace(url))
            throw new ArgumentException("URL не должен быть пустым", nameof(url));

        try
        {
            return await _httpClient.GetByteArrayAsync(url);
        }
        catch (HttpRequestException e)
        {
            throw new Exception($"Ошибка при загрузке файла: {e.Message}", e);
        }
    }

    public async Task<string> SaveFileAsync(byte[] fileBytes, string folderPath, string fileName)
    {
        if (fileBytes == null || fileBytes.Length == 0)
            throw new ArgumentException("Файл пустой или не был загружен", nameof(fileBytes));

        if (string.IsNullOrWhiteSpace(folderPath))
            throw new ArgumentException("Путь к папке не должен быть пустым", nameof(folderPath));

        if (string.IsNullOrWhiteSpace(fileName))
            throw new ArgumentException("Имя файла не должно быть пустым", nameof(fileName));

        try
        {
            if (!Directory.Exists(folderPath))
            {
                Directory.CreateDirectory(folderPath);
            }

            string filePath = Path.Combine(folderPath, fileName);
            await File.WriteAllBytesAsync(filePath, fileBytes);

            return filePath;
        }
        catch (IOException e)
        {
            throw new Exception($"Ошибка при сохранении файла: {e.Message}", e);
        }
    }

    public string GetFileNameFromUrl(string url)
    {
        try
        {
            string fileName = Path.GetFileName(new Uri(url).LocalPath);
            return string.IsNullOrWhiteSpace(fileName) ? "downloaded_file" : fileName;
        }
        catch (UriFormatException e)
        {
            throw new ArgumentException($"Некорректный URL: {e.Message}", nameof(url));
        }
    }
}

public class Program
{
    public static async Task Main(string[] args)
    {
        if (args.Length < 2)
        {
            Console.WriteLine("Использование: <URL> <путь к папке>");
            return;
        }

        string url = args[0];
        string folderPath = args[1];

        var downloader = new Task6Functions(new HttpClient());

        try
        {
            string fileName = downloader.GetFileNameFromUrl(url);
            byte[] fileBytes = await downloader.DownloadFileAsync(url);
            string savedFilePath = await downloader.SaveFileAsync(fileBytes, folderPath, fileName);
            Console.WriteLine($"Файл успешно сохранён в: {savedFilePath}");
        }
        catch (Exception ex)
        {
            Console.WriteLine($"Ошибка: {ex.Message}");
        }
    }
}
