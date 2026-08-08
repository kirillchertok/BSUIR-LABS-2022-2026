using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace task1
{
    class math
    {
        static public double min(double a , double b)
        {
            if(a < b)
            {
                return a;
            }
            else
            {
                return b;
            }
        }
        static public double max(double a, double b)
        {
            if (a > b)
            {
                return a;
            }
            else
            {
                return b;
            }
        }
        static public double fx(double x)
        {
            return x - Math.Sin(x);
        }
        static public double fx2(double x)
        {
            return Math.Cos(x) - Math.Sin(2*x);
        }
        static public double fn(int n)
        {
            return Math.Pow(n, 2);
        }
        static public double fxn(int n , double x)
        {
            return (Math.Pow(x, n)) / n;
        }
        static public void zeroordivide(ref int a)
        {
            if(a % 2 == 1)
            {
                a = 0;
            }
            else
            {
                a /= 2;
            }
        }
        static public void twoorthree(ref int a)
        {
            if(a % 2 == 0)
            {
                a /= 2;
            }
            else
            {
                a *= 3;
            }
        }
        static public void twonumber(ref int a)
        {
            int b = a;
            int counter = 0;
            while(b != 0)
            {
                b /= 10;
                counter++;
            }
            if(counter == 2)
            {
                string number = Convert.ToString(a);
                char[] help = number.ToCharArray();
                Array.Reverse(help);
                number = new string(help);
                a = Convert.ToInt32(number);
            }
        }
        static public void threenumber(ref int a)
        {
            int b = a;
            int counter = 0;
            while(b!=0)
            {
                b /= 10;
                counter++;
            }
            if(counter == 3)
            {
                string number = Convert.ToString(a);
                char[] help = new char[3];
                help[0] = number[2];
                help[1] = number[1];
                help[2] = number[0];
                number = new string(help);
                a = Convert.ToInt32(number);
            }
        }
    }
}
