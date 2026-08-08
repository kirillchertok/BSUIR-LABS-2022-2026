using MediatR;
using System;
using System.Collections.Generic;
using System.Linq;
using System.Reflection;
using System.Text;
using System.Threading.Tasks;

namespace Books.Application.BookUseCases.Commands
{
    public record class UpdateBookCommand(Book Book) : IRequest<Book>;

    public class UpdateBookHandler(IUnitOfWork unitOfWork) : IRequestHandler<UpdateBookCommand, Book>
    {
        public async Task<Book> Handle(UpdateBookCommand request, CancellationToken cancellationToken)
        {
            await unitOfWork.BookRepository.UpdateAsync(request.Book, cancellationToken);
            return request.Book;
        }
    }

}
