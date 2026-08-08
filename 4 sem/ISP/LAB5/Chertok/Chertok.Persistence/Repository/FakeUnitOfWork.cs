using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace Chertok.Persistence.Repository
{
    public class FakeUnitOfWork : IUnitOfWork
    {
        private readonly FakeHeroRepositories _heroRepository;
        private readonly FakeAbilityRepositories _abilityRepository;
        public FakeUnitOfWork()
        {
            _heroRepository = new FakeHeroRepositories();
            _abilityRepository = new FakeAbilityRepositories();
        }
        public IRepository<Hero> HeroRepository => _heroRepository;
        public IRepository<Ability> AbilityRepository => _abilityRepository;
        public Task CreateDataBaseAsync()
        {
            throw new NotImplementedException();
        }

        public Task DeleteDataBaseAsync()
        {
            throw new NotImplementedException();
        }

        public Task SaveAllAsync()
        {
            throw new NotImplementedException();
        }
    }
}
