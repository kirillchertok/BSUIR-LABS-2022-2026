using Books.Application.BookUseCases.Commands;
using Books.Pages;
using CommunityToolkit.Mvvm.ComponentModel;
using CommunityToolkit.Mvvm.Input;


namespace Books.ViewModels
{
    [QueryProperty("Book", "Book")]
    public partial class BookDetailViewModel : ObservableObject
    {
        private readonly IMediator _mediator;
        public BookDetailViewModel(IMediator mediator)
        {
            _mediator = mediator;
        }
         
        [ObservableProperty]
        Book book;

        [RelayCommand]
        public async Task UpdateBook() => await GotoUpdateBookPage<UpdateBookPage, Book>((Book book) => _mediator.Send(new UpdateBookCommand(book)), Book);

        [RelayCommand]
        public async Task DeleteBook()
        {
            if (Book is not null)
            {
                await _mediator.Send(new DeleteBookCommand(Book));
                await Shell.Current.GoToAsync("..");
            }
        }
        private static async Task GotoUpdateBookPage<Page, Entity>(Func<Entity, Task<Entity>> method, params object[] entities) where Entity : class
        where Page : ContentPage
        {
            Dictionary<string, object> parameters = new()
            { 
                { "Action", method }
            };

            foreach (object entity in entities)
            {
                string name = entity.GetType().Name;
                parameters.Add(name, entity);
            }

            await Shell.Current.GoToAsync(typeof(Page).Name, parameters);
        }
    }
}
