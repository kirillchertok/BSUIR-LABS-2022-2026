using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace _253502_Chertok_lab4
{
    public class Student
    {
        private int age;
        private string name;
        private bool otchislen;
        public int Age
        {
            get { return age; } 
            set { value = age; }
        }
        public string Name
        { 
            get { return name; } 
            set {  name = value; } 
        }
        public bool OTchislen
        { 
            get { return otchislen; } 
            set { otchislen = value; } 
        }
        public Student(int age, string name, bool otchislen)
        {
            this.age = age;
            this.name = name;
            this.otchislen = otchislen;
        }
    }
}
