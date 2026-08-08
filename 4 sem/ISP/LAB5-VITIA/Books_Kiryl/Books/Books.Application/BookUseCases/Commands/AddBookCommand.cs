using MediatR;
using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace Books.Application.BookUseCases.Commands
{
    public record class AddBookCommand(Book Book) : IRequest<Book>;
    public class AddAuthorHandler(IUnitOfWork unitOfWork) : IRequestHandler<AddBookCommand, Book>
    {
        public async Task<Book> Handle(AddBookCommand request, CancellationToken cancellationToken)
        {
            await unitOfWork.BookRepository.AddAsync(request.Book, cancellationToken);
            return request.Book;
        }
    }
}
