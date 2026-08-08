using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace lab4
{
    class Airport
    {
        private Tickets tickets = new Tickets();
        private string AirportName { get; set; }
        private int Amountplaces { get; set; }
        public string getAiroportName()
        {
            return AirportName;
        }
        public int getAmountplaces()
        {
            return Amountplaces;
        }
        public void setAirportName(string name)
        {
            AirportName = name;
        }
        public void setAmountplaces(int num)
        {
            Amountplaces = num;
        }
        public void intializetickets(int cost, int amount)
        {
            tickets.setCost(cost);
            tickets.setAmountSaled(amount);
        }
        public void getticketsinf()
        {
            Console.WriteLine($"Всего билетов продано : {tickets.getAmountsales()}");
            Console.WriteLine($"Цена 1 билета : {tickets.getCost()}");
        }
        private static Airport instance;
        private Airport(){}
        public static Airport getInstance()
        {
            if(instance == null)
            {
                instance = new Airport();
            }
            return instance;
        }
        public void UpCost()
        {
            tickets.CostUp();
        }
        public void UpCost(int num)
        {
            tickets.CostUp(num);
        }
        public void DownCost()
        {
            tickets.CostDown();
        }
        public void DownCost(int num)
        {
            tickets.CostDown(num);
        }
        public int AllSales()
        {
            return tickets.allCost();
        }
    }
    class Tickets 
    {
        private int AmountSaled { get; set; }
        private int Cost { get; set; }
        public int getCost()
        {
            return Cost;
        }
        public void setCost(int other)
        {
            Cost = other;
        }
        public int getAmountsales()
        {
            return AmountSaled;
        }
        public void setAmountSaled(int n)
        {
            AmountSaled = n;
        }
        public int allCost()
        {
            return Cost * AmountSaled;
        }
        public void CostUp()
        {
            Cost++;
        }
        public void CostUp(int num)
        {
            Cost += num;
        }
        public void CostDown()
        {
            Cost--;
        }
        public void CostDown(int num)
        {
            Cost -= num;
        }
    }

}
