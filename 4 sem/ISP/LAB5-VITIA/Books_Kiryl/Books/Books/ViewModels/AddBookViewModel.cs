using CommunityToolkit.Mvvm.ComponentModel;
using CommunityToolkit.Mvvm.Input;

namespace Books.ViewModels
{
    [QueryProperty("Add", "Action")]
    [QueryProperty("BookToAdd", nameof(Book))]
    [QueryProperty("Author", nameof(Book))]
    public partial class AddBookViewModel : ObservableObject
    {
        [ObservableProperty]
        Book bookToAdd = new();
        public Func<Book, Task<Book>> Add { get; set; }

        [ObservableProperty]
        FileResult image;

        [RelayCommand]
        public async void PickImage()
        {
            PickOptions options = new()
            {
                PickerTitle = "Please select a png image",
                FileTypes = FilePickerFileType.Images
            };

            try
            {
                var result = await FilePicker.Default.PickAsync(options);
                if (result != null)
                {
                    Image = result;
                }
            }

            catch (Exception ex)
            {
                return;
            }

            return;
        }

        [RelayCommand]
        public async Task AddBook()
        {
            BookToAdd.AuthorId = BookToAdd.AuthorId;
            await Add(BookToAdd);

            if (Image != null)
            {
                using var stream = await Image.OpenReadAsync();
                var image = ImageSource.FromStream(() => stream);

                string filename = Path.Combine(FileSystem.AppDataDirectory,
                    "Images", "Books", $"{BookToAdd.Id}.png");
                using var fileStream = File.Create(filename);
                stream.Seek(0, SeekOrigin.Begin);
                stream.CopyTo(fileStream);
                stream.Seek(0, SeekOrigin.Begin);
            }

            await Shell.Current.GoToAsync("..");
            
        }

        
    }
}
