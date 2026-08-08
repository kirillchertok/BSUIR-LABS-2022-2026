using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace Chertok.Application.HeroUseCases.Queries
{
    public record GetHeroByIdQuery(int Id) : IRequest<Hero>;
    public class GetHeroByIdHandler(IUnitOfWork unitOfWork) : IRequestHandler<GetHeroByIdQuery, Hero>
    {
        public async Task<Hero> Handle(GetHeroByIdQuery request, CancellationToken cancellationToken)
        {
            return await unitOfWork.HeroRepository.GetByIdAsync(request.Id, cancellationToken);
        }
    }
}
