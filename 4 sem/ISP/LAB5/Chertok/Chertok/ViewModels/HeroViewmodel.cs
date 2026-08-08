using Chertok.Application.AbilityUseCases.Commands;
using Chertok.Application.AbilityUseCases.Queries;
using Chertok.Application.HeroUseCases.Commands;
using Chertok.Application.HeroUseCases.Queries;
using CommunityToolkit.Mvvm.ComponentModel;
using CommunityToolkit.Mvvm.Input;
using System.Collections.ObjectModel;
using Chertok.Pages;


namespace Chertok.ViewModels
{
    public partial class HeroViewmodel : ObservableObject
    {
        private readonly IMediator _mediator;
        public HeroViewmodel(IMediator mediator)
        {
            _mediator = mediator;
        }
        public ObservableCollection<Ability> Abilities { get; set; } = new();
        public ObservableCollection<Hero> Heroes { get; set; } = new();

        [ObservableProperty]
        Hero selectedHero;

        [RelayCommand]
        async Task UpdateAbilitiesList() => await GetAbilities();

        [RelayCommand]
        async Task UpdateHeroList() => await GetHeroes();

        [RelayCommand]
        async Task ShowDetails(Ability ability) => await GotoDetailsPage(ability);
        private async Task GotoDetailsPage(Ability ability)
        {
            IDictionary<string, object> parameters =
                new Dictionary<string, object>()
                {
                    { "Ability", ability }
                };
            await Shell.Current.GoToAsync(nameof(HeroDetailPage), parameters);
        }


        [RelayCommand]
        public async Task AddHero() => await GotoAddPage<AddHeroPage, Hero>((Hero hero) => _mediator.Send(new AddHeroCommand(hero)));

        [RelayCommand]
        public async Task AddAbility() => await GotoAddPage<AddAbilityPage, Ability>((Ability ability) => _mediator.Send(new AddAbilityCommand(ability)));

        [RelayCommand]
        private async Task UpdateHero()
        {
            if (SelectedHero is not null)
            {
                await GotoUpdatePage<UpdateHeroPage, Hero>((Hero hero) => _mediator.Send(new UpdateHeroCommand(hero)), SelectedHero);
            }
        }

        [RelayCommand]
        public async Task DeleteHero()
        {
            if (SelectedHero is not null)
            {
                await _mediator.Send(new DeleteHeroCommand(SelectedHero));
                await UpdateHeroList();
            }
        }

        public async Task GetHeroes()
        {
            var heroes = await _mediator.Send(new GetHeroesRequest());
            await MainThread.InvokeOnMainThreadAsync(() =>
            {
                Heroes.Clear();
                foreach (var hero in heroes)
                    Heroes.Add(hero);
            });
        }
        public async Task GetAbilities()
        {
            if (SelectedHero is null)
            {
                Abilities.Clear();
                return;
            }
            var abilities = await _mediator.Send(new
           GetAbilitiesByGroupRequest(SelectedHero.Id));
            await MainThread.InvokeOnMainThreadAsync(() =>
            {
                Abilities.Clear();
                foreach (var adility in abilities)
                    Abilities.Add(adility);
            });
        }
        private static async Task GotoAddPage<Page, Entity>(Func<Entity, Task<Entity>> method, params object[] entities) where Entity : class
       where Page : ContentPage
        {
            Dictionary<string, object> parameters = new()
            {
                { "Action", method }
            };

            foreach (object entity in entities)
            {
                if (entity is not null)
                {
                    string name = entity.GetType().Name;
                    parameters.Add(name, entity);
                }
            }

            await Shell.Current.GoToAsync(typeof(Page).Name, parameters);
        }

        private static async Task GotoUpdatePage<Page, Entity>(Func<Entity, Task<Entity>> method, params object[] entities)
       where Entity : class
       where Page : ContentPage
        {
            Dictionary<string, object> parameters = new()
            {
                { "Action", method }
            };

            foreach (object entity in entities)
            {
                if (entity is not null)
                {
                    string name = entity.GetType().Name;
                    parameters.Add(name, entity);
                }
            }

            await Shell.Current.GoToAsync(typeof(Page).Name, parameters);
        }

    }
}
