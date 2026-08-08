using Microsoft.EntityFrameworkCore;

namespace Chertok.Persistence.Data
{
    public class AppDbContext : DbContext
    {
        DbSet<Hero> Heroes { get; }
        DbSet<Ability> Abilities { get; }

        public AppDbContext(DbContextOptions<AppDbContext> options) : base(options)
        {
            Database.EnsureCreated();
        }

        protected override void OnModelCreating(ModelBuilder modelBuilder)
        {
            modelBuilder.Entity<Ability>().OwnsOne<AbilityInfo>(t => t.AbilityInfo);
        }
    }
}
