using CommunityToolkit.Mvvm.ComponentModel;
using CommunityToolkit.Mvvm.Input;

namespace Books.ViewModels
{
    [QueryProperty("Update", "Action")]
    [QueryProperty("BookToUpdate", nameof(Book))]
    [QueryProperty("Author", nameof(Author))]
    public partial class UpdateBookViewModel : ObservableObject
    {
        [ObservableProperty]
        Book bookToUpdate = new(); 

        [ObservableProperty]
        Author auhtor = new();
        public Func<Book, Task<Book>> Update { get; set; }

        [ObservableProperty]
        FileResult image;

        [RelayCommand]
        public async Task PickImage()
        {
            var customFileType = new FilePickerFileType(
                new Dictionary<DevicePlatform, IEnumerable<string>>
                {
                    { DevicePlatform.Android, new[] { ".png", ".jpg" } },
                    { DevicePlatform.WinUI, new[] { ".png", ".jpg" } },
                });

            PickOptions options = new()
            {
                PickerTitle = "Please select a png image",
                FileTypes = customFileType,
            };

            try
            {
                var result = await FilePicker.Default.PickAsync(options);

                if (result is not null)
                {
                    if (result.FileName.EndsWith("jpg", StringComparison.OrdinalIgnoreCase) ||
                        result.FileName.EndsWith("png", StringComparison.OrdinalIgnoreCase))
                    {
                        Image = result;
                    }
                }
            }
            catch (Exception)
            {
                return;
            }

            return;
        }

        [RelayCommand]
        public async Task UpdateBook()
        {
            if (string.IsNullOrEmpty(BookToUpdate.Title) ||
                BookToUpdate.Rating < 1)
            {
                return;
            }

            BookToUpdate.AuthorId = BookToUpdate.AuthorId;
            await Update(BookToUpdate);

            if (Image != null)
            {
                using var stream = await Image.OpenReadAsync();
                var image = ImageSource.FromStream(() => stream);

                string filename = Path.Combine(FileSystem.AppDataDirectory,
                    "Images", "Books", $"{BookToUpdate.Id}.png");

                using var fileStream = File.Create(filename);
                stream.Seek(0, SeekOrigin.Begin);
                stream.CopyTo(fileStream);
                stream.Seek(0, SeekOrigin.Begin);
            }

           
         
            await Shell.Current.GoToAsync("..");
        }

       
    }
}
