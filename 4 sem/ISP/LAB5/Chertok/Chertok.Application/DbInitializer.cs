using Microsoft.Extensions.DependencyInjection;
using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace Chertok.Application
{
    public static class DbInitializer
    {
        public static async Task Initialize(IServiceProvider services)
        {
            var unitOfWork = services.GetRequiredService<IUnitOfWork>();

            await unitOfWork.DeleteDataBaseAsync();
            await unitOfWork.CreateDataBaseAsync();


            IReadOnlyList<Hero> heroes =
                [
                    new() { Name = "DbHero", DateOfBirth = new DateTime(2000,10,10) },
                    new() { Name = "DbHero2", DateOfBirth = new DateTime(1999,11,11) },
                ];
            heroes[0].Id = 1;
            heroes[1].Id = 2;

            foreach (var hero in heroes)
                await unitOfWork.HeroRepository.AddAsync(hero);

            await unitOfWork.SaveAllAsync();

            Random rnd = new Random();

            for (int i = 0; i < 4; i++)
            {
                double value = rnd.Next(0,99);
                var abilityInfo = new AbilityInfo($"Ability{i}", 'A');
                await unitOfWork.AbilityRepository.AddAsync(
                    new()
                    {
                        AbilityInfo = abilityInfo,
                        MaxDevelopment = 100,
                        ProcentDevelopment = value,
                        HeroId = i < 2 ? heroes[0].Id : heroes[1].Id,
                    });
            }

            await unitOfWork.SaveAllAsync();
        }
    }
}
