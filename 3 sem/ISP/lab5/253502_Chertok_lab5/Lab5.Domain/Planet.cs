using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace Lab5.Domain
{
    public class Planet : IEquatable<Planet>
    {
        private string? name;
        private int volue;
        private List<Sputnik>? sputniks;

        public Planet()
        {
            name = null;
            volue = 0;
            sputniks = new List<Sputnik>();
        }
        public Planet(string? name, int volue)
        {
            Name = name;
            Volue = volue;
            sputniks = new List<Sputnik>();
        }
        public Planet(string? name, int volue, List<Sputnik>? sputniks)
        {
            Name = name;
            Volue = volue;
            Sputniks = sputniks;
        }

        public string? Name
        {
            get { return name ?? ""; }
            set { name = value; }
        }
        public int Volue
        { 
            get { return volue; }
            set { volue = value; }
        }
        public List<Sputnik>? Sputniks
        { 
            get { return sputniks; } 
            set {  sputniks = value; }
        }
        public void AddSputnik(Sputnik sputnik)
        {
            sputniks.Add(sputnik);
        }
        public bool Equals(Planet? otherplanet)
        {
            if(otherplanet == null) return false;
            if(this.Name == otherplanet.Name && this.Volue == otherplanet.Volue) return true;
            return false;
        }
        public bool Equals<T>(T what , List<T> obs) where T : IEquatable<T>
        {
            foreach (var item in obs)
            {
                if (item.Equals(what))
                {
                    return true;
                }
            }
            return false;
        }
    }
}
