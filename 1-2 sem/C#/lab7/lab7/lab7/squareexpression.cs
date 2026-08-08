using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace lab7
{
    class squareexpression
    {
        public int a { get; set; }
        public int b { get; set; }
        public int c { get; set; }
        public double x1 { get; set; }
        public double x2 { get; set; }
        public bool hasSolution { get; set; }
        public squareexpression(int a, int b, int c)
        {
            this.a = a;
            this.b = b;
            this.c = c;
            this.Solve();
        }
        public void Solve()
        {
            int D = b * b - 4 * a * c;
            if(D >= 0)
            {
                x1 = (-b + Math.Sqrt(D)) / (2.0 * a);
                x2 = (b + Math.Sqrt(D)) / (2.0 * a);
                hasSolution = true;
            }
            else
            {
                hasSolution = false;
            }
        }
        public static squareexpression operator+(squareexpression other,int num)
        {
            return new squareexpression(other.a + num, other.b + num, other.c + num);
        }
        public static squareexpression operator++(squareexpression other)
        {
            return new squareexpression(other.a + 1, other.b + 1, other.c + 1);
        }
        public static squareexpression operator-(squareexpression other, int num)
        {
            return new squareexpression(other.a - num, other.b - num, other.c - num);
        }
        public static squareexpression operator--(squareexpression other)
        {
            return new squareexpression(other.a - 1, other.b - 1, other.c - 1);
        }
        public static squareexpression operator*(squareexpression other,int num)
        {
            return new squareexpression(other.a * num, other.b * num, other.c * num);
        }
        public static squareexpression operator/(squareexpression other, int num)
        {
            if(num == 0)
            {
                throw new DivideByZeroException();
            }
            else
            {
                return new squareexpression(other.a / num, other.b / num, other.c / num);
            }
        }
        public static bool operator==(squareexpression squareexpression1 , squareexpression squareexpression2)
        {
            if(ReferenceEquals(squareexpression1, squareexpression2))
            {
                return true;
            }
            if(ReferenceEquals(squareexpression1,null) || ReferenceEquals(squareexpression2,null))
            {
                return false;
            }
            return squareexpression1.a == squareexpression2.a && squareexpression1.b == squareexpression2.b && squareexpression1.c == squareexpression2.c;
        }
        public static bool operator!=(squareexpression se1,squareexpression se2)
        {
            return !(se1 == se2);
        }
        public static explicit operator string(squareexpression equation)
        {
            string aStr = equation.a != 0 ? $"{equation.a}x^2 " : "";
            string bStr = equation.b != 0 ? $"{(equation.b > 0 ? "+" : "-")}{Math.Abs(equation.b)}x " : "";
            string cStr = equation.c != 0 ? $"{(equation.c > 0 ? "+" : "-")}{Math.Abs(equation.c)}" : "";
            return $"{aStr}{bStr}{cStr} = 0";
        }
        public static explicit operator int(squareexpression eq)
        {
            return eq.a;
        }
    }
}
