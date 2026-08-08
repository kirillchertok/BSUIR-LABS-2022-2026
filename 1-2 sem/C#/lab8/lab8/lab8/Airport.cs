using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace lab8
{
    interface ITransportationCostStrategy
    {
        double CalculateCost(double baseCost);
    }

    class RegularTransportationCostStrategy : ITransportationCostStrategy
    {
        public double CalculateCost(double baseCost)
        {
            return baseCost;
        }
    }

    class DiscountedTransportationCostStrategy : ITransportationCostStrategy
    {
        private double discount;

        public DiscountedTransportationCostStrategy(double discount)
        {
            this.discount = discount;
        }

        public double CalculateCost(double baseCost)
        {
            return baseCost - (baseCost * discount);
        }
    }

    class Tariff
    {
        public string Destination { get; set; }
        public double BaseCost { get; set; }
        public ITransportationCostStrategy CostStrategy { get; set; }

        public Tariff(string destination, double baseCost, ITransportationCostStrategy costStrategy)
        {
            Destination = destination;
            BaseCost = baseCost;
            CostStrategy = costStrategy;
        }

        public double CalculateCost()
        {
            return CostStrategy.CalculateCost(BaseCost);
        }
    }

    class Airport
    {
        private List<Tariff> tariffs;

        public Airport()
        {
            tariffs = new List<Tariff>();
        }

        public void AddTariff(Tariff tariff)
        {
            tariffs.Add(tariff);
        }

        public string FindMaxCostDestination()
        {
            double maxCost = 0;
            string destination = "";

            foreach (var tariff in tariffs)
            {
                double cost = tariff.CalculateCost();
                if (cost > maxCost)
                {
                    maxCost = cost;
                    destination = tariff.Destination;
                }
            }

            return destination;
        }
    }
}
