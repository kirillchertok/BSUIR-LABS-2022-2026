using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace Chertok.Application.AbilityUseCases.Queries
{
    public record GetAbilityByIdQuery(int Id) : IRequest<Ability>;
    public class GetAbilityByIdHandler(IUnitOfWork unitOfWork) : IRequestHandler<GetAbilityByIdQuery, Ability>
    {
        public async Task<Ability> Handle(GetAbilityByIdQuery request, CancellationToken cancellationToken)
        {
            return await unitOfWork.AbilityRepository.GetByIdAsync(request.Id, cancellationToken);
        }
    }
}
