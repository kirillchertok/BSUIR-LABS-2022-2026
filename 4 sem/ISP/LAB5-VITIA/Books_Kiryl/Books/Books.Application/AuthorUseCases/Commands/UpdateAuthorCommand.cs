using MediatR;
using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace Books.Application.AuthorUseCases.Commands
{
    public record class UpdateAuthorCommand(Author Author) : IRequest<Author>;
    public class UpdateAuthorHandler(IUnitOfWork unitOfWork) : IRequestHandler<UpdateAuthorCommand, Author>
    {
        public async Task<Author> Handle(UpdateAuthorCommand request, CancellationToken cancellationToken)
        {
            await unitOfWork.AuthorRepository.UpdateAsync(request.Author, cancellationToken);
            return request.Author;
        }
    }
}
