using CommunityToolkit.Mvvm.ComponentModel;
using CommunityToolkit.Mvvm.Input;
using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace Chertok.ViewModels
{
    [QueryProperty("Update", "Action")]
    [QueryProperty("HeroToUpdate", nameof(Hero))]
    public partial class UpdateHeroViewModel : ObservableObject
    {
        [ObservableProperty]
        Hero heroToUpdate = new();
        public Func<Hero, Task<Hero>> Update { get; set; }

        [ObservableProperty]
        FileResult image;

        [RelayCommand]
        public async void PickImage()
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
        public async Task UpdateHero()
        {
            if(string.IsNullOrEmpty(HeroToUpdate.Name))
            {
                return;
            }

            await Update(HeroToUpdate);

            if (Image != null)
            {
                using var stream = await Image.OpenReadAsync();
                var image = ImageSource.FromStream(() => stream);

                string filename = Path.Combine(FileSystem.AppDataDirectory, "Images", "Heroes", $"{HeroToUpdate.Id}.png");
                using var fileStream = File.Create(filename);
                stream.Seek(0, SeekOrigin.Begin);
                stream.CopyTo(fileStream);
                stream.Seek(0, SeekOrigin.Begin);
            }

            await Shell.Current.GoToAsync("..");
        }
    }
}
