namespace Books.Pages;
using Books.ViewModels;
public partial class BookDetailPage : ContentPage
{
	public BookDetailPage(BookDetailViewModel viewModel)
	{
		InitializeComponent();
        BindingContext = viewModel;
    }
}