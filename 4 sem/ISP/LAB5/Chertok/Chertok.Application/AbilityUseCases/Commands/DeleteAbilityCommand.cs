using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace Chertok.Application.AbilityUseCases.Commands
{
    public record DeleteAbilityCommand(Ability Ability) : IRequest<Ability>;
    public class DeleteAbilityHandler(IUnitOfWork unitOfWork) : IRequestHandler<DeleteAbilityCommand, Ability>
    {
        public async Task<Ability> Handle(DeleteAbilityCommand request, CancellationToken cancellationToken)
        {
            await unitOfWork.AbilityRepository.DeleteAsync(request.Ability, cancellationToken);
            return request.Ability;
        }
    }
}
