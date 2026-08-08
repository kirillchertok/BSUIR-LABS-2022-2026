using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace lab6
{
    public abstract class Cocktails
    {
        public Cocktails(string name)
        {
            Name = name;
        }
        private string Name { get; set; }
        public abstract int Cost { get; set; }
        public abstract void Shaked();
        public virtual void Bought()
        {
            Console.WriteLine("Someone bought cocktail");
        }
        public string GetName()
        {
            return Name;
        }
    }
    public class Mohito : Cocktails
    {
        public override int Cost { get; set; }
        public Mohito(string name) : base(name) { }
        public override void Bought()
        {
            Console.WriteLine("Someone bought Mohito");
        }
        public override void Shaked()
        {
            Console.WriteLine("Mohito shaked");
        }

    }
    public class BloodyMary : Cocktails
    {
        public override int Cost { get; set; }
        public BloodyMary(string name) : base(name) { }

        public override void Shaked()
        {
            Console.WriteLine("Bloody Mary shaked");
        }
    }
}
