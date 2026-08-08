using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using _253502_Chertok_lab1.Collections;
using _253502_Chertok_lab1.Entities;
using System.Numerics;

namespace _253502_Chertok_lab1.Entities
{
    public class Person
    {
        private string name;
        private int passport;
        private int payment = 0;
        public Person(string name,int passport)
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
        public static T Add<T>(T x, T y) where T : INumber<T>
        {
            return x + y;
        }
        public void AddPayment(int price)
        {
            //payment += price;
            payment += price;
        }
        public void ShowPayment()
        {
            Console.WriteLine($"{Name} потратил - {payment}");
        }
    }
}
