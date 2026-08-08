using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace Chertok.Application.HeroUseCases.Commands
{
    public record class UpdateHeroCommand(Hero Hero) : IRequest<Hero>;
    public class UpdateHeroHandler(IUnitOfWork unitOfWork) : IRequestHandler<UpdateHeroCommand, Hero>
    {
        public async Task<Hero> Handle(UpdateHeroCommand request, CancellationToken cancellationToken)
        {
            await unitOfWork.HeroRepository.UpdateAsync(request.Hero, cancellationToken);
            return request.Hero;
        }
    }
}
