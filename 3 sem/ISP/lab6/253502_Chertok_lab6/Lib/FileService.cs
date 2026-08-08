using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Text.Json;

namespace Lib
{
    public class FileService<T> : IFileService<T> where T : class
    {
        public IEnumerable<T> ReadFile(string filename)
        {
            string jsonStr = File.ReadAllText(filename);
            var list = JsonSerializer.Deserialize<List<T>>(jsonStr);
            foreach(var item in list)
            {
                yield return item;
            }
        }
        public void SaveData(IEnumerable<T> data, string filename)
        {
            string jsonStr = JsonSerializer.Serialize(data);
            File.WriteAllText(filename, jsonStr);
        }
    }
}
