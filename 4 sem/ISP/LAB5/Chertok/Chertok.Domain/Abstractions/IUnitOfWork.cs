using Chertok.Domain.Entities;
using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace Chertok.Domain.Abstractions
{
    public interface IUnitOfWork
    {
        IRepository<Hero> HeroRepository { get; }
        IRepository<Ability> AbilityRepository { get; }
        public Task SaveAllAsync();
        public Task DeleteDataBaseAsync();
        public Task CreateDataBaseAsync();
    }
}
