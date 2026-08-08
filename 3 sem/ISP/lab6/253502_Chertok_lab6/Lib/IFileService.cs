using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace Lib
{
    public interface IFileService<T> where T : class
    {
        public IEnumerable<T> ReadFile(string filename);
        public void SaveData(IEnumerable<T> data, string filename);
    }
}
