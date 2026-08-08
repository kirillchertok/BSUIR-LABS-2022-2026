using Books.Application.AuthorUseCases.Commands;
using Books.Application.AuthorUseCases.Queries;
using Books.Application.BookUseCases.Commands;
using Books.Application.BookUseCases.Queries;
using Books.Pages;
using CommunityToolkit.Mvvm.ComponentModel;
using CommunityToolkit.Mvvm.Input;

using System;
using System.Collections.Generic;
using System.Collections.ObjectModel;
using System.Linq;
using System.Reflection;
using System.Text;
using System.Threading.Tasks;

namespace Books.ViewModels
{
    public partial class AuthorViewModel : ObservableObject
    {
        private readonly IMediator _mediator;
        public AuthorViewModel(IMediator mediator)
        {
            _mediator = mediator;
        }
        public ObservableCollection<Book> Books { get; set; } = new();
        public ObservableCollection<Author> Authors { get; set; } = new();
    
        [ObservableProperty]
        Author selectedAuthor;

        [RelayCommand]
        async Task UpdateBookList() => await GetBooks();
      
        [RelayCommand]
        async Task UpdateAuthorList() => await GetAuthors();

        [RelayCommand]
        async Task ShowDetails(Book book) => await GotoDetailsPage(book);
        private async Task GotoDetailsPage(Book book)
        {
            IDictionary<string, object> parameters =
            new Dictionary<string, object>()
            {
            { "Book", book }
            };
            await Shell.Current
                .GoToAsync(nameof(BookDetailPage), parameters);
        }


        [RelayCommand]
        public async Task AddAuthor() => await GotoAddPage<AddAuthorPage, Author>((Author author) => _mediator.Send(new AddAuthorCommand(author)));

        [RelayCommand]
        public async Task AddBook() => await GotoAddPage<AddBookPage, Book>((Book book) => _mediator.Send(new AddBookCommand(book)));

        [RelayCommand]
        private async Task UpdateAuthor()
        {
            if (SelectedAuthor is not null)
            {
                await GotoUpdatePage<UpdateeAuthorPage, Author>((Author author) => _mediator.Send(new UpdateAuthorCommand(author)), SelectedAuthor);
            }
        }

        [RelayCommand]
        public async Task DeleteAuthor()
        {
            if (SelectedAuthor is not null)
            {
                await _mediator.Send(new DeleteAuthorCommand(SelectedAuthor));
                await UpdateAuthorList();
            }
        }

        public async Task GetAuthors()
        {
            var cources = await _mediator.Send(new GetAuthorsRequest());
            Console.WriteLine(cources);
            await MainThread.InvokeOnMainThreadAsync(() =>
            {
                Authors.Clear();
                foreach (var cource in cources)
                    Authors.Add(cource);
            });
        }
        public async Task GetBooks()
        {
            if (SelectedAuthor is null)
            {
                Books.Clear();
                return;
            }
            var books = await _mediator.Send(new
           GetBooksByGroupRequest(SelectedAuthor.Id));
            await MainThread.InvokeOnMainThreadAsync(() =>
            {
                Books.Clear();
                foreach (var book in books)
                    Books.Add(book);
            });
        }
        private static async Task GotoAddPage<Page, Entity>(Func<Entity, Task<Entity>> method, params object[] entities) where Entity : class
       where Page : ContentPage
        {
            Dictionary<string, object> parameters = new()
            {
                { "Action", method }
            };

            foreach (object entity in entities)
            {
                if (entity is not null)
                {
                    string name = entity.GetType().Name;
                    parameters.Add(name, entity);
                }
            }

            await Shell.Current.GoToAsync(typeof(Page).Name, parameters);
        }

        private static async Task GotoUpdatePage<Page, Entity>(Func<Entity, Task<Entity>> method, params object[] entities)
       where Entity : class
       where Page : ContentPage
        {
            Dictionary<string, object> parameters = new()
            {
                { "Action", method }
            };

            foreach (object entity in entities)
            {
                if (entity is not null)
                {
                    string name = entity.GetType().Name;
                    parameters.Add(name, entity);
                }
            }

            await Shell.Current.GoToAsync(typeof(Page).Name, parameters);
        }

    }
}
