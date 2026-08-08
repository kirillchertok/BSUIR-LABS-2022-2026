using Chertok.ViewModels;

namespace Chertok.Pages;

public partial class UpdateHeroPage : ContentPage
{
	public UpdateHeroPage(UpdateHeroViewModel updateHeroViewModel)
	{
		InitializeComponent();
        BindingContext = updateHeroViewModel;
    }
}