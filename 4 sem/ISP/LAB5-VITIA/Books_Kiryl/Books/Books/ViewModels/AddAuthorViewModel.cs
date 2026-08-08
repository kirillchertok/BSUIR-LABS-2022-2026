using CommunityToolkit.Mvvm.ComponentModel;
using CommunityToolkit.Mvvm.Input;
using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace Books.ViewModels
{
    [QueryProperty("Add", "Action")]
    [QueryProperty("AuthorToAdd", nameof(Author))]
    [QueryProperty("Author", nameof(Author))]
    public partial class AddAuthorViewModel : ObservableObject
    {
        [ObservableProperty]
        Author authorToAdd = new();
        public Func<Author, Task<Author>> Add { get; set; }

        [RelayCommand]
        public async Task AddAuthor()
        {
            await Add(AuthorToAdd);
            await Shell.Current.GoToAsync("..");
        }
    }
}
