using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace Lab5.Domain
{
    public class Sputnik
    {
        private string? name;
        private int distance;
        public string Name 
        { 
            get { return name ?? ""; } 
            set { name = value; }
        }
        public int Distance
        { 
            get { return distance; } 
            set {  distance = value; }
        }
        public Sputnik()
        {
            name = null;
            distance = 0;
        }
        public Sputnik(string name , int distance)
        {
            this.name = name;
            this.distance = distance;
        }
    }
}
