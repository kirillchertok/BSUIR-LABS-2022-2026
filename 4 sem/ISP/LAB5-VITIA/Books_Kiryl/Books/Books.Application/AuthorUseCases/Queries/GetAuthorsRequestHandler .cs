using MediatR;
using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace Books.Application.AuthorUseCases.Queries
{
    public sealed record GetAuthorsRequest : IRequest<IEnumerable<Author>>;
    internal class GetAuthorsRequestHandler(IUnitOfWork unitOfWork) : IRequestHandler<GetAuthorsRequest, IEnumerable<Author>>
    {
        public async Task<IEnumerable<Author>> Handle(GetAuthorsRequest request, CancellationToken cancellationToken)
        {
            return await unitOfWork.AuthorRepository.ListAllAsync(cancellationToken);
        }
    }
}
