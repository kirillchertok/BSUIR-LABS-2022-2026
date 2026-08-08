using Chertok.Persistence.Data;
using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace Chertok.Persistence.Repository
{
    public class EfUnitOfWork : IUnitOfWork
    {
        private readonly AppDbContext _context;
        private readonly Lazy<IRepository<Hero>> _heroRepository;
        private readonly Lazy<IRepository<Ability>> _abilityRepository;
        public EfUnitOfWork(AppDbContext context)
        {
            _context = context;
            _heroRepository = new Lazy<IRepository<Hero>>(() => new EfRepository<Hero>(context));
            _abilityRepository = new Lazy<IRepository<Ability>>(() => new EfRepository<Ability>(context));
        }
        public IRepository<Hero> HeroRepository => _heroRepository.Value;
        public IRepository<Ability> AbilityRepository => _abilityRepository.Value;
        public async Task CreateDataBaseAsync() => await _context.Database.EnsureCreatedAsync();
        public async Task DeleteDataBaseAsync() => await _context.Database.EnsureDeletedAsync();
        public async Task SaveAllAsync() => await _context.SaveChangesAsync();
    }
}
