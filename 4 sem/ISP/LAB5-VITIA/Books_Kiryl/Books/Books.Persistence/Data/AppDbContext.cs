using System;
using System.Collections.Generic;
using System.Linq;
using System.Reflection;
using System.Text;
using System.Threading.Tasks;
using Microsoft.EntityFrameworkCore;

namespace Books.Persistence.Data
{
    public class AppDbContext : DbContext
    {
        public DbSet<Author> Author { get; set; }

        public DbSet<Book> Book { get; set; }

        public AppDbContext(DbContextOptions<AppDbContext> options) : base(options)
        {
            Database.EnsureCreated();
        }
    }
}
