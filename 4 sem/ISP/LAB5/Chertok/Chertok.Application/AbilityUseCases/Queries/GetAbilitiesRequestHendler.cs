using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace Chertok.Application.AbilityUseCases.Queries
{
    public sealed record GetAbilitiesRequest : IRequest<IEnumerable<Ability>>;
    internal class GetAbilitiesRequestHandler(IUnitOfWork unitOfWork) : IRequestHandler<GetAbilitiesRequest, IEnumerable<Ability>>
    {
        public async Task<IEnumerable<Ability>> Handle(GetAbilitiesRequest request, CancellationToken cancellationToken)
        {
            return await unitOfWork.AbilityRepository.ListAllAsync(cancellationToken);
        }
    }
}
