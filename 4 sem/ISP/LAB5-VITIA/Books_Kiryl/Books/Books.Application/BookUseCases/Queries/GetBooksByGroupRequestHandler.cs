using MediatR;
using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace Books.Application.BookUseCases.Queries
{
    public sealed record GetBooksByGroupRequest(int Id) : IRequest<IEnumerable<Book>>{ }
    public class GetBooksByGroupRequestHandler(IUnitOfWork unitOfWork) : IRequestHandler<GetBooksByGroupRequest, IEnumerable<Book>>
    {
        public async Task<IEnumerable<Book>> Handle( GetBooksByGroupRequest request,
            CancellationToken cancellationToken)
        {
            return await unitOfWork.BookRepository
            .ListAsync(t => t.AuthorId.Equals(request.Id),
           cancellationToken);
        }
    }

}
