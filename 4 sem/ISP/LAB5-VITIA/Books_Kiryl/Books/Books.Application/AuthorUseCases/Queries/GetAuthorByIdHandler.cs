using MediatR;
using System;
using System.Collections.Generic;
using System.Linq;
using System.Reflection;
using System.Text;
using System.Threading.Tasks;

namespace Books.Application.AuthorUseCases.Queries
{
    public record GetAuthorByIdQuery(int Id) : IRequest<Author>;
    public class GetAuthorByIdHandler(IUnitOfWork unitOfWork) : IRequestHandler<GetAuthorByIdQuery, Author>
    {
        public async Task<Author> Handle(GetAuthorByIdQuery request, CancellationToken cancellationToken)
        {
            return await unitOfWork.AuthorRepository.GetByIdAsync(request.Id, cancellationToken);
        }
    }
}
