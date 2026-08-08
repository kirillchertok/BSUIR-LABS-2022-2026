using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using static System.Runtime.InteropServices.JavaScript.JSType;

namespace Books.Domain.Entities
{
    public class Book : Entity
    {
        public Book() { }

        public Book(int rating, string title, string description, DateTime datePublished) 
        {
            Rating = rating;
            Title = title;
            Description = description;
            DatePublished = datePublished;
        }
        public int AuthorId { get; set; }

        public Author Author { get; set; }
        public int Rating { get; set; }
        public string Title { get; set; }
        public string Description { get; set; }
        public DateTime DatePublished { get; set; }

        public void UpdateRating(int newRating)
        {
            if (newRating < 1 || newRating > 10)
                return;
            Rating = newRating;
        }

        public void PublishBook(int authorId)
        {
            AuthorId = authorId;
        }

    }
}
