using MediatR;

namespace Books.Application.AuthorUseCases.Commands
{
    public record DeleteAuthorCommand(Author Author) : IRequest<Author>;
    public class DeleteAuthorHandler(IUnitOfWork unitOfWork) : IRequestHandler<DeleteAuthorCommand, Author>
    {
        public async Task<Author> Handle(DeleteAuthorCommand request, CancellationToken cancellationToken)
        {
            await unitOfWork.AuthorRepository.DeleteAsync(request.Author, cancellationToken);
            return request.Author;
        }
    }
}
