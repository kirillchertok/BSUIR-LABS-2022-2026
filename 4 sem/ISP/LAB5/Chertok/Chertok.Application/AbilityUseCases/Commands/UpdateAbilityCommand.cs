using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace Chertok.Application.AbilityUseCases.Commands
{
    public record class UpdateAbilityCommand(Ability Ability) : IRequest<Ability>;
    public class UpdateAbilityHandler(IUnitOfWork unitOfWork) : IRequestHandler<UpdateAbilityCommand, Ability>
    {
        public async Task<Ability> Handle(UpdateAbilityCommand request, CancellationToken cancellationToken)
        {
            await unitOfWork.AbilityRepository.UpdateAsync(request.Ability, cancellationToken);
            return request.Ability;
        }
    }
}
