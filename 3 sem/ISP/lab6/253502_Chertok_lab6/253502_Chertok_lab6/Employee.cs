using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace _253502_Chertok_lab6
{
    public class Employee
    {
        private int age;
        private string name;
        private bool male;
        public Employee()
        { 
            age = 0;
            name = string.Empty;
            male = false;
        }
        public Employee(int age, string name, bool male)
        {
            this.age = age;
            this.name = name;
            this.male = male;
        }
        public Employee(Employee other)
        {
            this.age = other.age;
            this.name = other.name;
            this.male = other.male;
        }
        public int Age
        { 
            get { return age; }
            set {  age = value; } 
        }
        public string Name
        { 
            get { return name; }
            set { name = value; }
        }
        public bool Male
        { 
            get { return male; } 
            set {  male = value; }
        }
    }
}
