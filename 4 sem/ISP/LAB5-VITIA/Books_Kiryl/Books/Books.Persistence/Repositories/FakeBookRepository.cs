using Books.Domain.Entities;
using System;
using System.Collections;
using System.Collections.Generic;
using System.Linq;
using System.Linq.Expressions;
using System.Text;
using System.Threading.Tasks;

namespace Books.Persistence.Repositories
{
    public class FakeBookRepository : IRepository<Book>
    {
        List<Book> _books = new List<Book>();
        public FakeBookRepository()
        {
            var book = new Book(1, "Title", "qrqrqr", new(2020 - 02 - 02));
            var book1 = new Book(1, "Title", "qrqrqr", new(2020 - 02 - 02));
            book.AuthorId = 1;
            book1.AuthorId = 2;
            _books.Add(book);
            _books.Add(book1);
        }
        public Task AddAsync(Book entity, CancellationToken cancellationToken = default)
        {
            throw new NotImplementedException();
        }

        public Task DeleteAsync(Book entity, CancellationToken cancellationToken = default)
        {
            throw new NotImplementedException();
        }

        public Task<Book> FirstOrDefaultAsync(Expression<Func<Book, bool>> filter, CancellationToken cancellationToken = default)
        {
            throw new NotImplementedException();
        }

        public Task<Book> GetByIdAsync(int id, CancellationToken cancellationToken = default, params Expression<Func<Book, object>>[]? includesProperties)
        {
            throw new NotImplementedException();
        }

        public async Task<IReadOnlyList<Book>> ListAllAsync(CancellationToken cancellationToken = default)
        {
            return await Task.Run(() => _books);
        }

        public async Task<IReadOnlyList<Book>> ListAsync(Expression<Func<Book, bool>> filter, CancellationToken
                cancellationToken = default, params Expression<Func<Book, object>>[]? includesProperties)
        {
            var data = _books.AsQueryable();
            return data.Where(filter).ToList();
        } 

        public Task UpdateAsync(Book entity, CancellationToken cancellationToken = default)
            {
                throw new NotImplementedException();
            }
        }
     
}
