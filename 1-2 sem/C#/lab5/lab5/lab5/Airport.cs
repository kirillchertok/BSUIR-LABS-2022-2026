using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Xml.Linq;

namespace lab5
{
    class Airport
    {
        public Person persons = new Person();
        int amountpersons = 0;
        public void createperson(string passnum , string name , int age )
        {
            persons.setpassnum(passnum);
            persons.setname(name);
            persons.setage(age);
        }
        public void addticket(string s)
        {
            persons.addticket(s);
        }
    }
    class Person
    {
        public Passport passport = new Passport();
        public Tickets tickets = new Tickets();
        public void setpassnum(string s)
        {
            passport.SetPassNum(s);
        }
        public void setname(string s)
        {
            passport.SetName(s);
        }
        public void setage(int n)
        {
            passport.SetAge(n);
        }
        public string GetPassNum()
        {
            return passport.GetPassNum();
        }
        public string GetName()
        {
            return passport.GetName();
        }
        public int GetAge()
        {
            return passport.GetAge();
        }
        public void addticket(string s)
        {
            if(s == "первый класс")
            {
                tickets.upfirst();
            }
            else if(s == "бизнесс класс")
            {
                tickets.upbusiness();
            }
            else if(s == "эконом класс")
            {
                tickets.upeconom();
            }
        }
    }
    class Passport
    {
        private string passnum;
        private string name;
        private int age;
        public void SetPassNum(string s)
        {
            passnum = s;
        }
        public void SetName(string s)
        {
            name = s;
        }
        public void SetAge(int n)
        {
            age = n;
        }
        public string GetPassNum()
        {
            return passnum;
        }
        public string GetName()
        {
            return name;
        }
        public int GetAge()
        {
            return age;
        }
    }
    class Tickets
    {
        private int econom;
        public int economcost;
        private int business;
        public int businesscost;
        private int first;
        public int firstcost;
        private int all;
        private int allcost;

        public Tickets()
        {
            econom = 0;
            business = 0;
            first = 0;
            economcost = 10;
            businesscost = 10;
            firstcost = 10;
            allcost = 0;
            all = econom + business + first;
        }
        public int getallcost()
        {
            return allcost;
        }
        public void seteconomcost(int n)
        {
            economcost = n;
        }
        public void setbusinesscost(int n)
        {
            businesscost = n;
        }
        public void setfirstcost(int n)
        {
            first = n;
        }
        public int geteconom()
        {
            return econom;
        }
        public int getbusiness()
        {
            return business;
        }
        public int getfirst()
        {
            return first;
        }
        public int getall()
        {
            return all;
        }
        public void upeconom()
        {
            econom++;
            allcost += economcost;
            all++;
        }
        public void upbusiness()
        {
            business++;
            allcost += businesscost;
            all++;
        }
        public void upfirst()
        {
            first++;
            allcost += firstcost;
            all++;
        }
    }
}
