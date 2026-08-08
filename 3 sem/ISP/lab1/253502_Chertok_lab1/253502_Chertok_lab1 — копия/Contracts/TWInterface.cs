using _253502_Chertok_lab1.Entities;
using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace _253502_Chertok_lab1.Contracts
{
    internal interface TWInterface
    {
        public void BuyTicket(string name, Tarif tarif);
        public void ShowPersonPayment(string name);
        public void ShowTarif(string from, string to);
        public void AddCreatedTarif(Tarif tarif);
        public void AddTarif(string from, string to, int price);
        public void AddCreatedPerson(Person person);
        public void AddPerson(string name, int passport);
    }
}
