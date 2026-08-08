using MediatR;
using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace Books.Application.BookUseCases.Queries
{
    public record GetBooksByAuthorQuery(int Id) : IRequest<IEnumerable<Book>>;
    public class GetBooksByAuthorHandler(IUnitOfWork unitOfWork) : IRequestHandler<GetBooksByAuthorQuery, IEnumerable<Book>>
    {
        public async Task<IEnumerable<Book>> Handle(GetBooksByAuthorQuery request, CancellationToken cancellationToken)
        {
            return await unitOfWork.BookRepository.ListAsync(s => s.AuthorId == request.Id, cancellationToken);
        }
    }

}
