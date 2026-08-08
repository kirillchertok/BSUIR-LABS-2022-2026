using Books.ViewModels;

namespace Books.Pages;

public partial class UpdateeAuthorPage : ContentPage
{
	public UpdateeAuthorPage(UpdateAuthorViewModel viewModel)
	{
		InitializeComponent();
        BindingContext = viewModel;
    }
}