using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace Lab5.Domain
{
    public interface ISerializer
    {
        IEnumerable<Planet> DeSerializeByLINQ(string fileName);
        IEnumerable<Planet> DeSerializeXML(string fileName);
        IEnumerable<Planet> DeSerializeJSON(string fileName);

        void SerializeByLINQ(IEnumerable<Planet> list, string fileName);
        void SerializeXML(IEnumerable<Planet> list, string fileName);
        void SerializeJSON(IEnumerable<Planet> list, string fileName);
    }
}
