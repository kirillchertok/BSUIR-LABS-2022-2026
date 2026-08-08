using System.Linq.Expressions;

namespace Books.Persistence.Repositories
{
    public class FakeAuthorRepository : IRepository<Author>
    {
        List<Author> _authors;
        public FakeAuthorRepository()
        {
            _authors = new List<Author>();
            var author = new Author("George", "Orwell", 46, new DateTime(1965, 7, 31));
            author.Id = 1;
            var author1 = new Author("George", "Orwell", 46, new DateTime(1965, 7, 31));
            author1.Id = 2;
            _authors.Add(author);
            _authors.Add(author1);
        }
        public Task AddAsync(Author entity, CancellationToken cancellationToken = default)
        {
            _authors.Add(entity);
            return Task.CompletedTask;
        }

        public Task DeleteAsync(Author entity, CancellationToken cancellationToken = default)
        {
            throw new NotImplementedException();
        }

        public Task<Author> FirstOrDefaultAsync(Expression<Func<Author, bool>> filter, CancellationToken cancellationToken = default)
        {
            throw new NotImplementedException();
        }

        public Task<IReadOnlyList<Author>> GetAllAsync(CancellationToken cancellationToken = default)
        {
            throw new NotImplementedException();
        }

        public Task<Author> GetByIdAsync(int id, CancellationToken cancellationToken = default, params Expression<Func<Author, object>>[]? includesProperties)
        {
            throw new NotImplementedException();
        }

        public async Task<IReadOnlyList<Author>> ListAllAsync(CancellationToken cancellationToken = default)
        {
            return await Task.Run(() => _authors);
        }

        public Task<IReadOnlyList<Author>> ListAsync(Expression<Func<Author, bool>> filter, CancellationToken cancellationToken = default, params Expression<Func<Author, object>>[]? includesProperties)
        {
            throw new NotImplementedException();
        }

        public Task UpdateAsync(Author entity, CancellationToken cancellationToken = default)
        {
            throw new NotImplementedException();
        }
    }
}
