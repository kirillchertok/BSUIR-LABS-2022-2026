using Chertok.ViewModels;

namespace Chertok.Pages;

public partial class HeroPage : ContentPage
{
	public HeroPage(HeroViewmodel heroViewmodel)
	{
		InitializeComponent();
		BindingContext = heroViewmodel;
	}
}