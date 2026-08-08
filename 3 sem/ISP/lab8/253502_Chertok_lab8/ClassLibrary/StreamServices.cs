using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Text.Json;
using System.Threading.Tasks;

namespace ClassLibrary
{
    public class StreamServices<T> where T : class 
    {
        public async Task WriteToStreamAsync(Stream stream, IEnumerable<T> data, IProgress<string> progress)
        {
            Console.WriteLine($"Начало записи в поток {Thread.CurrentThread.ManagedThreadId}");
            lock (stream)
            {
                JsonSerializer.SerializeAsync(stream, data);
            }
            Console.WriteLine($"Окончание записи в поток {Thread.CurrentThread.ManagedThreadId}");
        }
        public async Task CopyFromStreamAsync(Stream stream, string fileName, IProgress<string> progress)
        {
            Console.WriteLine($"Начало записи в файл, поток: {Thread.CurrentThread.ManagedThreadId}");
            await using (var file = File.Open(fileName, FileMode.Create, FileAccess.ReadWrite))
            {
                await Task.Delay(1000);
                stream.Position = 0;
                lock (stream)
                {
                    stream.CopyToAsync(file);
                }
            }
            Console.WriteLine($"Конец записи в файл, поток: {Thread.CurrentThread.ManagedThreadId}");
        }
        public async Task<int> GetStatisticsAsync(string fileName, Func<T, bool> filter)
        {
            List<T> list;
            using (var file = File.Open(fileName, FileMode.Open))
            {
                list = await JsonSerializer.DeserializeAsync<List<T>>(file);
            }
            return list.Where(filter).Count();
        }

    }
}
