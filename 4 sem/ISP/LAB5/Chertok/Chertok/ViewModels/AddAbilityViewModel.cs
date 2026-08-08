using CommunityToolkit.Mvvm.ComponentModel;
using CommunityToolkit.Mvvm.Input;
using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace Chertok.ViewModels
{
    [QueryProperty("Add", "Action")]
    [QueryProperty("AbilityToAdd", nameof(Ability))]
    [QueryProperty("Hero", nameof(Ability))]
    public partial class AddAbilityViewModel : ObservableObject
    {
        [ObservableProperty]
        Ability abilityToAdd = new();
        public Func<Ability, Task<Ability>> Add { get; set; }

        [RelayCommand]
        public async Task AddAbility()
        {
            AbilityToAdd.HeroId = AbilityToAdd.HeroId;
            AbilityToAdd.AbilityInfo = AbilityToAdd.AbilityInfo;
            await Add(AbilityToAdd);

            var abilityInfo = new AbilityInfo($"Ability4", 'A');
            var ability = new Ability(abilityInfo, 100 ,10);
            ability.AddToHero(1);

            await Add(ability);

            await Shell.Current.GoToAsync("..");
        }
    }
}
