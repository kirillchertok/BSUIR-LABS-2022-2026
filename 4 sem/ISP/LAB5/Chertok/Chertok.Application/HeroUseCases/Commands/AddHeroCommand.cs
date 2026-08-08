using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace Chertok.Application.HeroUseCases.Commands
{
    public record class AddHeroCommand(Hero Hero) : IRequest<Hero>;
    public class AddHeroHandler(IUnitOfWork unitOfWork) : IRequestHandler<AddHeroCommand, Hero>
    {
        public async Task<Hero> Handle(AddHeroCommand request, CancellationToken cancellationToken)
        {
            await unitOfWork.HeroRepository.AddAsync(request.Hero, cancellationToken);
            return request.Hero;
        }
    }
}
