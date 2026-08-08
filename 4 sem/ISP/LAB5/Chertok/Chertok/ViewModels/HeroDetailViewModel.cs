using Chertok.Application.AbilityUseCases.Commands;
using Chertok.Application.HeroUseCases.Commands;
using Chertok.Pages;
using CommunityToolkit.Mvvm.ComponentModel;
using CommunityToolkit.Mvvm.Input;
using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace Chertok.ViewModels
{
    [QueryProperty("Ability", "Ability")]
    public partial class HeroDetailViewModel : ObservableObject
    {
        private readonly IMediator _mediator;
        public HeroDetailViewModel(IMediator mediator)
        {
            _mediator = mediator;
        }

        [ObservableProperty]
        Ability ability;

        [RelayCommand]
        public async Task UpdateBook() => await GotoUpdateBookPage<UpdateHeroPage, Ability>((Ability ability) => _mediator.Send(new UpdateAbilityCommand(ability)), Ability);

        [RelayCommand]
        public async Task DeleteBook()
        {
            if (Ability is not null)
            {
                await _mediator.Send(new DeleteAbilityCommand(Ability));
                await Shell.Current.GoToAsync("..");
            }
        }
        private static async Task GotoUpdateBookPage<Page, Entity>(Func<Entity, Task<Entity>> method, params object[] entities) where Entity : class
        where Page : ContentPage
        {
            Dictionary<string, object> parameters = new()
            {
                { "Action", method }
            };

            foreach (object entity in entities)
            {
                string name = entity.GetType().Name;
                parameters.Add(name, entity);
            }

            await Shell.Current.GoToAsync(typeof(Page).Name, parameters);
        }
    }
}
