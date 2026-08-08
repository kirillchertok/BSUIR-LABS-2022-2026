using System;
using System.Collections.Generic;
using System.Globalization;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace Chertok.ValueConverters
{
    public class IdToImageSourceConverter : IValueConverter
    {
        public object Convert(object value, Type targetType, object parameter, CultureInfo culture)
        {
            int id = (int)value;

            return ImageSource.FromFile($"hero_{id}_photo.jpg");

            //string path = Path.Combine(FileSystem.AppDataDirectory, "Images");
            //string fname = $"hero_{id}_photo.jpg";
            //string imagePath = Path.Combine(path, fname);
            //Console.WriteLine(imagePath);

            //if (Path.Exists(imagePath))
            //{
            //    return ImageSource.FromFile($"hero_{id}_photo.jpg");
            //}

            //return ImageSource.FromFile("dotnet_bot.png");
        }

        public object ConvertBack(object value, Type targetType, object parameter, CultureInfo culture)
        {
            throw new NotImplementedException();
        }
    }
}
