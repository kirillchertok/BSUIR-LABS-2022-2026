using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using _253502_Chertok_lab1.Collections;
using _253502_Chertok_lab1.Entities;
using _253502_Chertok_lab1.Contracts;

namespace _253502_Chertok_lab1.Entities
{
    public class TicketWindow : TWInterface
    {
        private MyCustomCollection<Tarif> tarifs;
        private MyCustomCollection<Person> persons;
        public TicketWindow()
        {
            tarifs = new MyCustomCollection<Tarif>();
            persons = new MyCustomCollection<Person>();
        }
        public void AddCreatedPerson(Person person)
        {
            persons.Add(person);
        }
        public void AddPerson(string name, int passport)
        {
            Person person = new Person(name, passport);
            persons.Add(person);
        }
        public void AddCreatedTarif(Tarif tarif)
        {
            tarifs.Add(tarif);
        }
        public void AddTarif(string from, string to, int price)
        {
            Tarif tarif = new Tarif(from, to, price);
            tarifs.Add(tarif);
            Console.WriteLine($"Добавлен тариф из {from} в {to} со стоимостью билета - {price}");
        }
        public void ShowTarif(string from, string to)
        {
            for (int i = 0; i < tarifs.Count; i++)
            {
                if (tarifs[i].From == from && tarifs[i].To == to)
                {
                    tarifs[i].ShowAllPersons();
                }
            }
        }
        public void BuyTicket(string name, Tarif tarif)
        {
            for (int i = 0; i < persons.Count; i++)
            {
                if (persons[i].Name == name)
                {
                    for (int j = 0; j < tarifs.Count; j++)
                    {
                        if (tarifs[j].From == tarif.From && tarifs[j].To == tarif.To)
                        {
                            persons[i].AddPayment(tarifs[j].Price);
                            tarifs[j].AddCreatedPerson(persons[i]);
                        }
                    }
                }
            }
        }
        public void ShowPersonPayment(string name)
        {
            for (int i = 0; i < persons.Count; i++)
            {
                if (persons[i].Name == name)
                {
                    persons[i].ShowPayment();
                }
            }
        }
    }
}
