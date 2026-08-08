using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace task3
{
    internal class DataService
    {
        static public void GetDay(string date)
        {
            int dayin = Convert.ToInt32(date.Substring(0, 2));
            int monthin = Convert.ToInt32(date.Substring(3, 2));
            int yearin = Convert.ToInt32(date.Substring(6, 4));
            DateTime datevalue = new DateTime(yearin, monthin, dayin);
            Console.WriteLine(datevalue.ToString("dddd"));
        }
        static public void GetDaysSpan(int day, int month , int year)
        {
            DateTime datevalue = new DateTime(year, month, day);
            DateTime now = DateTime.Now;
            Console.WriteLine(now.Subtract(datevalue).TotalDays);
        }
    }
}
