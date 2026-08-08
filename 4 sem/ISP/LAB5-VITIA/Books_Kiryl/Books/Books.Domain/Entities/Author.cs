using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace Books.Domain.Entities
{ 
    public class Author : Entity
    {
        public Author() { }

        public Author(string firstName, string lastName, int age, DateTime dateOfBirth) 
        {
            FirstName = firstName;
            LastName = lastName;
            Age = age;
            DateOfBirth = dateOfBirth;
        }

        private List<Book> _books = new();
        public string FirstName { get; set; }
        public string LastName { get; set; }
        public int Age { get; set; }
        public DateTime DateOfBirth { get; set; }

        public IReadOnlyList<Book> Books
        {
            get => _books.AsReadOnly();
        }

    }
}
