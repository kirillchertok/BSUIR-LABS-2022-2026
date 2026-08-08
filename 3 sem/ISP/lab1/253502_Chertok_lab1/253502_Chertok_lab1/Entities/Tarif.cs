using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using _253502_Chertok_lab1.Collections;
using _253502_Chertok_lab1.Entities;

namespace _253502_Chertok_lab1.Entities
{
    public class Tarif
    {
        private string from;
        private string to;
        private MyCustomCollection<Person> persons;
        private int price;
        public Tarif(string from,string to , int price)
        {
            this.from = from;
            this.to = to;
            this.price = price;
            persons = new MyCustomCollection<Person>();
        }
        public void CreateTarif(string from, string to, int price)
        {
            this.from = from;
            this.to = to;
            this.price = price;
        }
        public string From
        {
            get { return from; }
            set { from = value; }
        }
        public string To
        {
            get { return to; }
            set { to = value; }
        }
        public int Price
        {
            get { return price; }
            set { price = value; }
        }
        public void AddPerson(string name , int passport)
        {
            Person newperson = new Person(name, passport);
            persons.Add(newperson);
            newperson.AddPayment(Price);
        }
        public void AddCreatedPerson(Person person)
        {
            persons.Add(person);
        }
        public void ShowAllPersons()
        {
            int count = 0;
            Console.WriteLine($"Маршрут от {From} до {To}") ;
            while (count < persons.Count)
            {
                string name = persons.Current().Name;
                int passport = persons.Current().Passport;
                persons.Next();
                Console.WriteLine($"{count + 1} : Имя - {name} , Номер пасспорта - {passport}");
                count++;
            }
            Console.WriteLine("-----------------------------------------------");
            persons.Reset();
        }
    }
}
