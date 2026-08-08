using Chertok.ViewModels;

namespace Chertok.Pages;

public partial class AddAbilityPage : ContentPage
{
	public AddAbilityPage(AddAbilityViewModel addAbilityViewModel)
	{
		InitializeComponent();
        BindingContext = addAbilityViewModel;
    }
}