using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using _253502_Chertok_lab2.Collections;
using _253502_Chertok_lab2.Entities;
using _253502_Chertok_lab2.Contracts;

namespace _253502_Chertok_lab2.Entities
{
    public class TicketWindow : TWInterface
    {
        private MyCustomCollection<Tarif> tarifs;
        private MyCustomCollection<Person> persons;

        public delegate void AddPersonDelegate(string message);
        public event AddPersonDelegate? addPerson;

        public delegate void RemovePersonDelegate(string message);
        public event RemovePersonDelegate? removePerson;

        public delegate void AddTarifDelegate(string message);
        public event AddTarifDelegate? addTarif;

        //public event EventHandler MyEvent;

        public delegate void RemoveTarifDelegate(string message);
        public event RemoveTarifDelegate? removeTarif;

        public delegate void AddBuyTicketDelegate(string message);
        public event AddBuyTicketDelegate? addBuyTicket;
        public TicketWindow()
        {
            tarifs = new MyCustomCollection<Tarif>();
            persons = new MyCustomCollection<Person>();
        }
        public void AddCreatedPerson(Person person)
        {
            persons.Add(person);
            addPerson?.Invoke($"Новый пассажир {person.Name}");
        }
        public void AddPerson(string name, int passport)
        {
            Person person = new Person(name, passport);
            persons.Add(person);
        }
        public void RemoveCreatedPerson(Person person)
        {
            persons.Remove(person);
            removePerson?.Invoke($"Удален пассажир {person.Name}");
        }
        public void AddCreatedTarif(Tarif tarif)
        {
            tarifs.Add(tarif);
            addTarif?.Invoke($"Новый тариф из {tarif.From} в {tarif.To} , имеющий стоимость {tarif.Price}");
        }
        public void RemoveCreatedTarif(Tarif tarif)
        {
            tarifs.Remove(tarif);
            removeTarif?.Invoke($"Удален тариф из {tarif.From} в {tarif.To} , имеющий стоимость {tarif.Price}");
        }
        public void AddTarif(string from, string to, int price)
        {
            Tarif tarif = new Tarif(from, to, price);
            tarifs.Add(tarif);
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
                            addBuyTicket?.Invoke($"Пассажир {name} купил билет на маршрут из {tarif.From} в {tarif.To} , имеющий стоимость {tarif.Price}");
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
