using Books.ViewModels;

namespace Books.Pages;

public partial class AuthorPage : ContentPage
{
	public AuthorPage(AuthorViewModel viewModel)
	{
		InitializeComponent();
        BindingContext = viewModel;
    }
}