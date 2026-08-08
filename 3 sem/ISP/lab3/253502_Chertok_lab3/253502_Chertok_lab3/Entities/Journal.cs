using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace _253502_Chertok_lab3.Entities
{
    public class Journal
    {
        private List<string> logs;
        public Journal() { logs = new List<string>(); }
        public void Log(string log)
        {
            logs.Add(log);
        }
        public void GetLogs()
        {
            foreach (var log in logs)
            {
                Console.WriteLine(log);
            }
        }
    }
}
