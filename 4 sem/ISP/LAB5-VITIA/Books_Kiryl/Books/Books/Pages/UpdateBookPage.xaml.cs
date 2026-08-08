using Books.ViewModels;

namespace Books.Pages;

public partial class UpdateBookPage : ContentPage
{
	public UpdateBookPage(UpdateBookViewModel viewModel)
	{
		InitializeComponent();
        BindingContext = viewModel;
    }
}