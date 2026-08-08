using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace _253502_Chertok_lab2.Exprecions
{
    public class NotFound : ArgumentException
    {
        public NotFound(string message) :base(message) { }
        public NotFound() : base() { }
    }
}
