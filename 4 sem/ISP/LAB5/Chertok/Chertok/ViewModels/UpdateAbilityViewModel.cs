using CommunityToolkit.Mvvm.ComponentModel;
using CommunityToolkit.Mvvm.Input;
using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace Chertok.ViewModels
{
    [QueryProperty("Update", "Action")]
    [QueryProperty("AbilityToUpdate", nameof(Ability))]
    public partial class UpdateAbilityViewModel : ObservableObject
    {
        [ObservableProperty]
        Ability abilityToUpdate = new();

        [ObservableProperty]
        Ability ability = new();
        public Func<Ability, Task<Ability>> Update { get; set; }

        [RelayCommand]
        public async Task UpdateAuthor()
        {
            AbilityToUpdate.HeroId = AbilityToUpdate.HeroId;
            await Update(AbilityToUpdate);

            await Shell.Current.GoToAsync("..");
        }

    }
}
