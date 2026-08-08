using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using _253502_Chertok_lab3.Entities;
using System.Numerics;

namespace _253502_Chertok_lab3.Entities
{
    public class Person
    {
        private string name;
        private int passport;
        public decimal payment = 0;
        public Person(string name, int passport)
        {
            this.name = name;
            this.passport = passport;
        }
        public string Name
        {
            get { return name; }
            set { name = value; }
        }
        public int Passport
        {
            get { return passport; }
            set { passport = value; }
        }
        public int Payment
        {
           get { return (int)payment; }
           set { payment = value; }
        }
        public static T Add<T>(T x, T y) where T : INumber<T>
        {
            return x + y;
        }
        public void AddPayment(int price)
        {
            payment = Add(payment,price);
        }
        public void ShowPayment()
        {
            Console.WriteLine($"{Name} потратил - {payment}");
        }
    }
}
