using CommunityToolkit.Mvvm.ComponentModel;
using CommunityToolkit.Mvvm.Input;

namespace Books.ViewModels
{
    [QueryProperty("Update", "Action")]
    [QueryProperty("AuthorToUpdate", nameof(Author))]
    public partial class UpdateAuthorViewModel : ObservableObject
    {
        [ObservableProperty]
        Author authorToUpdate = new();

        [ObservableProperty]
        Author auhtor = new();
        public Func<Author, Task<Author>> Update { get; set; }

        [RelayCommand]
        public async Task UpdateAuthor()
        {
            await Update(AuthorToUpdate);
            await Shell.Current.GoToAsync("..");
        }

    }
}
