using System;
using System.Collections.Generic;
using System.Linq;
using System.Linq.Expressions;
using System.Text;
using System.Threading.Tasks;

namespace Chertok.Persistence.Repository
{
    public class FakeHeroRepositories : IRepository<Hero>
    {
        public readonly List<Hero> _heroes;
        public FakeHeroRepositories()
        {
            _heroes = new List<Hero>();

            var hero = new Hero("Герой", DateTime.Parse("12-01-2004"));
            hero.Id = 1;
            _heroes.Add(hero);
            var hero2 = new Hero("Герой2", DateTime.Parse("01-01-2001"));
            hero2.Id = 2;
            _heroes.Add(hero2);
        }

        public Task AddAsync(Hero entity, CancellationToken cancellationToken = default)
        {
            _heroes.Add(entity);
            throw new NotImplementedException();
        }

        public Task DeleteAsync(Hero entity, CancellationToken cancellationToken = default)
        {
            throw new NotImplementedException();
        }

        public Task<Hero> FirstOrDefaultAsync(Expression<Func<Hero, bool>> filter, CancellationToken cancellationToken = default)
        {
            throw new NotImplementedException();
        }

        public Task<Hero> GetByIdAsync(int id, CancellationToken cancellationToken = default, params Expression<Func<Hero, object>>[]? includesProperties)
        {
            throw new NotImplementedException();
        }

        public Task<List<Hero>> ListAllAsync(CancellationToken cancellationToken = default)
        {
            return Task.Run(() => _heroes);
        }

        public Task<List<Hero>> ListAsync(Expression<Func<Hero, bool>> filter, CancellationToken cancellationToken = default, params Expression<Func<Hero, object>>[]? includesProperties)
        {
            throw new NotImplementedException();
        }

        public Task UpdateAsync(Hero entity, CancellationToken cancellationToken = default)
        {
            throw new NotImplementedException();
        }
    }
    public class FakeAbilityRepositories : IRepository<Ability>
    {
        List<Ability> _abilities = new List<Ability>();
        public FakeAbilityRepositories()
        {
            int k = 1;
            for (int i = 0; i <= 2; i++) 
            {
                for (int j = 0; j <= 2; j++)
                {
                    var ability = new Ability(new AbilityInfo($"Ability {k++}", 'A'), Random.Shared.NextDouble() * 10, 100);
                    ability.AddToHero(i);
                    _abilities.Add(ability);
                }
            }
        }
        public Task AddAsync(Ability entity, CancellationToken cancellationToken = default)
        {
            throw new NotImplementedException();
        }

        public Task DeleteAsync(Ability entity, CancellationToken cancellationToken = default)
        {
            throw new NotImplementedException();
        }

        public Task<Ability> FirstOrDefaultAsync(Expression<Func<Ability, bool>> filter, CancellationToken cancellationToken = default)
        {
            throw new NotImplementedException();
        }

        public Task<Ability> GetByIdAsync(int id, CancellationToken cancellationToken = default, params Expression<Func<Ability, object>>[]? includesProperties)
        {
            throw new NotImplementedException();
        }

        public Task<List<Ability>> ListAllAsync(CancellationToken cancellationToken = default)
        {
            throw new NotImplementedException();
        }

        public Task<List<Ability>> ListAsync(Expression<Func<Ability, bool>> filter, CancellationToken cancellationToken = default, params Expression<Func<Ability, object>>[]? includesProperties)
        {
            IQueryable<Ability> data = _abilities.AsQueryable();
            return Task.Run(() => data.Where(filter).ToList() as List<Ability>);
        }

        public Task UpdateAsync(Ability entity, CancellationToken cancellationToken = default)
        {
            throw new NotImplementedException();
        }
    }
}
