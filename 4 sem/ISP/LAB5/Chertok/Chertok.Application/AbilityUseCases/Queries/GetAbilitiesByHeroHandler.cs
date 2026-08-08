using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace Chertok.Application.AbilityUseCases.Queries
{
    public record GetAbilitiesByHeroQuery(int Id) : IRequest<IEnumerable<Ability>>;
    public class GetAbilitiesByHeroHandler(IUnitOfWork unitOfWork) : IRequestHandler<GetAbilitiesByHeroQuery, IEnumerable<Ability>>
    {
        public async Task<IEnumerable<Ability>> Handle(GetAbilitiesByHeroQuery request, CancellationToken cancellationToken)
        {
            return await unitOfWork.AbilityRepository.ListAsync(s => s.HeroId == request.Id, cancellationToken);
        }
    }
}
