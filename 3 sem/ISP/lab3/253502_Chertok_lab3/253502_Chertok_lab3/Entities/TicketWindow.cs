using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Xml.Linq;
using _253502_Chertok_lab3.Entities;

namespace _253502_Chertok_lab3.Entities
{
    public class MyCustomEventArgs : EventArgs
    {
        public string EventMessage { get; set; }
        public MyCustomEventArgs(string message) 
        { 
            EventMessage = message;
        }

    }
    public class TicketWindow
    {
        private Dictionary<string,Tarif> tarifs;
        private List<Person> persons;

        public event EventHandler? addPerson;
        public event EventHandler? removePerson;
        public event EventHandler? addTarif;
        public event EventHandler? removeTarif;
        public event EventHandler? addBuyTicket;
        public TicketWindow()
        {
            tarifs = new Dictionary<string, Tarif>();
            persons = new List<Person>();
        }
        public void AddCreatedPerson(Person person)
        {
            persons.Add(person);
            addPerson?.Invoke(this,new MyCustomEventArgs($"Новый пассажир {person.Name}"));
        }
        public void AddPerson(string name, int passport)
        {
            Person person = new Person(name, passport);
            persons.Add(person);
        }
        public void RemoveCreatedPerson(Person person)
        {
            if(persons.Remove(person))
            {
                removePerson?.Invoke(this, new MyCustomEventArgs($"Удален пассажир {person.Name}"));
            }
            else
            {
                removePerson?.Invoke(this, new MyCustomEventArgs($"Пассажир с именем {person.Name} не найден"));
            }
        }
        public void AddCreatedTarif(Tarif tarif)
        {
            tarifs.Add(tarif.From + tarif.To,tarif);
            addTarif?.Invoke(this,new MyCustomEventArgs($"Новый тариф из {tarif.From} в {tarif.To} , имеющий стоимость {tarif.Price}"));
        }
        public void RemoveCreatedTarif(Tarif tarif)
        {
            if(tarifs.Remove(tarif.From + tarif.To))
            {
                removeTarif?.Invoke(this, new MyCustomEventArgs($"Удален тариф из {tarif.From} в {tarif.To} , имеющий стоимость {tarif.Price}"));
            }
            else
            {
                removeTarif?.Invoke(this, new MyCustomEventArgs($"Tариф из {tarif.From} в {tarif.To} - не найден"));
            }
        }
        public void AddTarif(string from, string to, int price)
        {
            Tarif tarif = new Tarif(from, to, price);
            tarifs.Add(from + to,tarif);
        }
        public void ShowTarif(string from, string to)
        {
            if(tarifs.TryGetValue(from + to, out Tarif? value))
            {
                value.ShowAllPersons();
            }
            else
            {
                Console.WriteLine($"Tариф из {from} в {to} - не найден");
            }
        }
        public void BuyTicket(string name, Tarif tarif)
        {
            if (tarifs.TryGetValue(tarif.From + tarif.To, out Tarif? TarifValue))
            {
                int count = 0;
                for (int i = 0; i < persons.Count; i++)
                {
                    if (persons[i].Name == name)
                    {
                        TarifValue.AddPerson(persons[i].Name,persons[i].Passport);
                        persons[i].AddPayment(TarifValue.Price);
                        addBuyTicket?.Invoke(this,new MyCustomEventArgs($"Пассажир {name} купил билет на маршрут из {tarif.From} в {tarif.To} , имеющий стоимость {tarif.Price}"));
                        break;
                    }
                    count++;
                }
                if(count == persons.Count)
                {
                    addBuyTicket?.Invoke(this, new MyCustomEventArgs($"Не найден пассажир {name}"));
                }
            }
            else
            {
                Console.WriteLine($"Tариф из {tarif.From} в {tarif.To} - не найден");
                addBuyTicket?.Invoke(this, new MyCustomEventArgs($"Tариф из {tarif.From} в {tarif.To} - не найден"));
                return;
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

        //lab3

        public List<string> GetTarifsSortedByPrice()
        {
            return (from tarif in tarifs
                    orderby tarif.Value.Price descending
                    select tarif.Key).ToList();
        }
        public int GetSumTickets()
        {
            return (from person in persons
                    select person.Payment).Sum();
        }
        public int GetPersonPayment(string name)
        {
            return (from person in persons
                    where person.Name == name
                    select person.Payment).First();
        }
        public string GetPersonPaymentName(string name)
        {
            return (from person in persons
                    orderby person.Payment descending
                    select person.Name).First();
        }
        public int NumPersonsUpPayment(int minpayment)
        {
            return persons.Aggregate(0, (num,person) =>
            {
                if(person.Payment >= minpayment)
                {
                    num++;
                }
                return num;
            });
        }
        public IEnumerable<(string Name, decimal Total)> GetSumList()
        {
            return (from person in persons
                    group person.payment by person.Name into g
                    select (g.Key, g.Sum()));
        }
    }
}
