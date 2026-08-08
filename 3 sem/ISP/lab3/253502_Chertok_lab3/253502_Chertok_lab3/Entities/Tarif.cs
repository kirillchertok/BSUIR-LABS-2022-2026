using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Xml.Linq;
using _253502_Chertok_lab3.Entities;

namespace _253502_Chertok_lab3.Entities
{
    public class Tarif
    {
        private string from;
        private string to;
        private List<Person> persons;
        private int price;
        private int sum;
        public Tarif(string from, string to, int price)
        {
            this.from = from;
            this.to = to;
            this.price = price;
            sum = 0;
            persons = new List<Person>();
        }
        public void CreateTarif(string from, string to, int price)
        {
            this.from = from;
            this.to = to;
            this.price = price;
            sum = 0;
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
        public int Sum
        {   
            get { return sum; } 
            set { sum = value; } 
        }
        public void AddPerson(string name, int passport)
        {
            Person newperson = new Person(name, passport);
            persons.Add(newperson);
            newperson.AddPayment(Price);
            sum += price;
        }
        public void AddCreatedPerson(Person person)
        {
            persons.Add(person);
            sum += price;
        }
        public void ShowAllPersons()
        {
            int count = 0;
            foreach (Person person in persons) 
            {
                Console.WriteLine($"{count + 1} : Имя - {person.Name} , Номер пасспорта - {person.Passport}");
                count++;
            }
        }
    }
}