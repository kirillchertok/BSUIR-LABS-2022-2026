using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using _253502_Chertok_lab2.Collections;

namespace _253502_Chertok_lab2.Entities
{
    public class Journal
    {
        private MyCustomCollection<string> logs;
        public Journal() { logs = new MyCustomCollection<string>(); }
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
