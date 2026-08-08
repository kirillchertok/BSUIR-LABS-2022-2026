using Books.Persistence.Data;

namespace Books.Persistence.Repositories
{
    public class EfUnitOfWork : IUnitOfWork
    {
        private readonly AppDbContext _context;
        private readonly Lazy<IRepository<Author>> _authorRepository;
        private readonly Lazy<IRepository<Book>> _bookRepository;

        public EfUnitOfWork(AppDbContext context)
        {
            _context = context;
            _authorRepository = new(() => new EfRepository<Author>(context));
            _bookRepository = new(() => new EfRepository<Book>(context));
        }
        public IRepository<Author> AuthorRepository => _authorRepository.Value;
        public IRepository<Book> BookRepository => _bookRepository.Value;
        public async Task CreateDataBaseAsync() => await _context.Database.EnsureCreatedAsync();
        public async Task DeleteDataBaseAsync() => await _context.Database.EnsureDeletedAsync();
        public async Task SaveAllAsync() => await _context.SaveChangesAsync();
    }
}
