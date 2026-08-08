using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace Chertok.Application.HeroUseCases.Queries
{
    public sealed record GetHeroesRequest : IRequest<IEnumerable<Hero>>;
    internal class GetHeroesRequestHandler(IUnitOfWork unitOfWork) : IRequestHandler<GetHeroesRequest, IEnumerable<Hero>>
    {
        public async Task<IEnumerable<Hero>> Handle(GetHeroesRequest request, CancellationToken cancellationToken)
        {
            return await unitOfWork.HeroRepository.ListAllAsync(cancellationToken);
        }
    }
}
