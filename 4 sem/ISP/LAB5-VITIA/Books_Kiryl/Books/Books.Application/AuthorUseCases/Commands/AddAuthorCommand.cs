using Books.Application.BookUseCases.Commands;
using MediatR;
using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace Books.Application.AuthorUseCases.Commands
{
    public record class AddAuthorCommand(Author Author) : IRequest<Author>;
    public class AddAuthorHandler(IUnitOfWork unitOfWork) : IRequestHandler<AddAuthorCommand, Author>
    {
        public async Task<Author> Handle(AddAuthorCommand request, CancellationToken cancellationToken)
        {
            await unitOfWork.AuthorRepository.AddAsync(request.Author, cancellationToken);
            return request.Author;
        }
    }
}
