using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace Chertok.Application.AbilityUseCases.Commands
{
    public record class AddAbilityCommand(Ability Ability) : IRequest<Ability>;
    public class AddAbilityHandler(IUnitOfWork unitOfWork) : IRequestHandler<AddAbilityCommand, Ability>
    {
        public async Task<Ability> Handle(AddAbilityCommand request, CancellationToken cancellationToken)
        {
            await unitOfWork.AbilityRepository.AddAsync(request.Ability, cancellationToken);
            return request.Ability;
        }
    }
}
