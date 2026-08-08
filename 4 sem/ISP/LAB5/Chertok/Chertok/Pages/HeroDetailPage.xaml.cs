using Chertok.ViewModels;

namespace Chertok.Pages;

public partial class HeroDetailPage : ContentPage
{
	public HeroDetailPage(HeroDetailViewModel heroDetailViewModel)
	{
		InitializeComponent();
        BindingContext = heroDetailViewModel;
    }
}