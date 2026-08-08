using CommunityToolkit.Mvvm.ComponentModel;
using CommunityToolkit.Mvvm.Input;
using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace Chertok.ViewModels
{
    [QueryProperty("Add", "Action")]
    [QueryProperty("HeroToAdd", nameof(Hero))]
    [QueryProperty("Hero", nameof(Hero))]
    public partial class AddHeroViewModel : ObservableObject
    {
        [ObservableProperty]
        Hero heroToAdd = new();
        public Func<Hero, Task<Hero>> Add { get; set; }

        [ObservableProperty]
        FileResult image;

        [RelayCommand]
        public async void PickImage()
        {
            PickOptions options = new()
            {
                PickerTitle = "Please select a png/jpg image",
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
        public async Task AddHero()
        {
            await Add(HeroToAdd);

            if(Image != null)
            {
                using var stream = await Image.OpenReadAsync();
                var image = ImageSource.FromStream(() => stream);

                string filename = Path.Combine(FileSystem.AppDataDirectory, "Image", $"hero_{HeroToAdd.Id}_page.png");
                using var fileStream = File.Create(filename);
                stream.Seek(0, SeekOrigin.Begin);
                stream.CopyTo(fileStream);
                stream.Seek(0, SeekOrigin.Begin);
            }

            await Shell.Current.GoToAsync("..");
        }
    }
}
