using MediatR;
using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace Books.Application.BookUseCases.Queries
{
    public sealed record GetBookByIdQuery(int Id) : IRequest<Book> { }

    internal class GetBookByIdHandler(IUnitOfWork unitOfWork) :
            IRequestHandler<GetBookByIdQuery, Book>
    {
        public async Task<Book> Handle(GetBookByIdQuery request,
            CancellationToken cancellationToken)
        {
            return await unitOfWork
                .BookRepository
                .FirstOrDefaultAsync(s => s.Id == request.Id, cancellationToken);
        }

    }
}
