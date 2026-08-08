using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace task1.Services
{
    internal class expression
    {
        static public void solve()
        {
            int z;
            Console.WriteLine("Функция 2 задания\nВыражение : cos(5x)+sin(x/5)+e^x\nВетка 1 : z > 0 -> x = sqrt(z)\nВетка 2 : z <= 0 -> (3*z^3 - z) - 5\nВведите z");
            z = Convert.ToInt32(Console.ReadLine());
            double x;
            int brunchnum;
            if (z > 0)
            {
                x = Math.Sqrt(z);
                brunchnum = 1;
            }
            else
            {
                x = (3 * Math.Pow(z, 3) - z) - 5;
                brunchnum = 2;
            }
            double res = Math.Cos(5 * x) + Math.Sin(x/5) + Math.Exp(x);
            Console.WriteLine($"Ветка : {brunchnum}\nРезультат : {res}\n------------------");
        }
    }
}
