using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace Chertok.Application.HeroUseCases.Commands
{
    public record DeleteHeroCommand(Hero Hero) : IRequest<Hero>;
    public class DeleteHeroHandler(IUnitOfWork unitOfWork) : IRequestHandler<DeleteHeroCommand, Hero>
    {
        public async Task<Hero> Handle(DeleteHeroCommand request, CancellationToken cancellationToken)
        {
            await unitOfWork.HeroRepository.DeleteAsync(request.Hero, cancellationToken);
            return request.Hero;
        }
    }
}
