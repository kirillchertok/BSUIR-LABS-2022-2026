using Books.ViewModels;

namespace Books.Pages;

public partial class AddBookPage : ContentPage
{
	public AddBookPage(AddBookViewModel viewModel)
	{
		InitializeComponent();
		BindingContext = viewModel;
	}
}