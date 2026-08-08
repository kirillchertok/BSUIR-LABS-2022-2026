using Books.Domain.Entities;
using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace Books.Persistence.Repositories
{
    public class FakeUnitOfWork : IUnitOfWork
    {
        public IRepository<Author> AuthorRepository { get; set; }
        public IRepository<Book> BookRepository { get; set; }

        public FakeUnitOfWork()
        {
            AuthorRepository = new FakeAuthorRepository();
            BookRepository = new FakeBookRepository();
        }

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
