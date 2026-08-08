using Chertok.ViewModels;

namespace Chertok.Pages;

public partial class AddHeroPage : ContentPage
{
	public AddHeroPage(AddHeroViewModel addHeroViewModel)
	{
		InitializeComponent();
		BindingContext = addHeroViewModel;
	}
}