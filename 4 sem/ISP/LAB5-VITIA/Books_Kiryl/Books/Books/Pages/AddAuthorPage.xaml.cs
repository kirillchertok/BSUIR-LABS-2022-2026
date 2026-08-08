using Books.ViewModels;

namespace Books.Pages;

public partial class AddAuthorPage : ContentPage
{
	public AddAuthorPage(AddAuthorViewModel viewModel)
	{
		InitializeComponent();
		BindingContext = viewModel;
	}
}