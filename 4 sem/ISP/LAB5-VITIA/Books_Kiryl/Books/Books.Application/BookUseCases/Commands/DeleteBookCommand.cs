using MediatR;
using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace Books.Application.BookUseCases.Commands
{
    public record DeleteBookCommand(Book Book) : IRequest<Book>;
    public class DeleteSongHandler(IUnitOfWork unitOfWork) : IRequestHandler<DeleteBookCommand, Book>
    {
        public async Task<Book> Handle(DeleteBookCommand request, CancellationToken cancellationToken)
        {
            await unitOfWork.BookRepository.DeleteAsync(request.Book, cancellationToken);
            return request.Book;
        }
    }
}
