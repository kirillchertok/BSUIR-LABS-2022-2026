using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace Chertok.Application.AbilityUseCases.Queries
{
    public sealed record GetAbilitiesByGroupRequest(int Id) : IRequest<IEnumerable<Ability>> { }
    public class GetAbilitiesByGroupRequestHandler(IUnitOfWork unitOfWork) : IRequestHandler<GetAbilitiesByGroupRequest, IEnumerable<Ability>>
    {
        public async Task<IEnumerable<Ability>> Handle(GetAbilitiesByGroupRequest request,
            CancellationToken cancellationToken)
        {
            return await unitOfWork.AbilityRepository
            .ListAsync(t => t.HeroId.Equals(request.Id),
           cancellationToken);
        }
    }
}
