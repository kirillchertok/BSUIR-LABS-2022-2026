using CommunityToolkit.Maui;
using Microsoft.Extensions.Logging;
using Books.Application;
using Books.Persistence;
using Books.Pages;
using Books.ViewModels;
using System.Reflection;
using Microsoft.Extensions.Configuration;
using Books.Persistence.Data;
using Microsoft.EntityFrameworkCore;

namespace Books
{
    public static class MauiProgram
    {
        public static MauiApp CreateMauiApp()
        {
            string settingsStream = "Books.appsettings.json";
            var builder = MauiApp.CreateBuilder();

            var a = Assembly.GetExecutingAssembly();
            using var stream = a.GetManifestResourceStream(settingsStream);
            builder.Configuration.AddJsonStream(stream);

            var connStr = builder.Configuration.GetConnectionString("SqliteConnection");
            string dataDirectory = FileSystem.Current.AppDataDirectory + "/";
            connStr = string.Format(connStr, dataDirectory);


            var options = new DbContextOptionsBuilder<AppDbContext>()
                .UseSqlite(connStr).Options;


            builder
                .UseMauiApp<App>()
                .UseMauiCommunityToolkit()
                .ConfigureFonts(fonts =>
                {
                    fonts.AddFont("OpenSans-Regular.ttf", "OpenSansRegular");
                    fonts.AddFont("OpenSans-Semibold.ttf", "OpenSansSemibold");
                });

#if DEBUG
    		builder.Logging.AddDebug();
            builder.Services
                .AddApplication()
                .AddPersistence(options)
                .RegisterPages()
                .RegisterViewModels()
                .CreateImageFolders();
#endif
            DbInitializer.Initialize(builder.Services.BuildServiceProvider()).Wait();
            return builder.Build();
        }

        static IServiceCollection RegisterPages(this IServiceCollection services)
        {
            services
                .AddTransient<AuthorPage>()
                .AddTransient<BookDetailPage>()
                .AddTransient<UpdateBookPage>()
                .AddTransient<AddAuthorPage>()
                .AddTransient<AddBookPage>()
                .AddTransient<UpdateeAuthorPage>();
            return services;
        }
        static IServiceCollection RegisterViewModels(this IServiceCollection services)
        {
            services
                .AddTransient<BookDetailViewModel>()
                .AddTransient<AuthorViewModel>()
                .AddTransient<UpdateBookViewModel>()
                .AddTransient<AddAuthorViewModel>()
                .AddTransient<AddBookViewModel>()
                .AddTransient<UpdateAuthorViewModel>();
            return services;
        }
        public static IServiceCollection CreateImageFolders(this IServiceCollection services)
        {
            string imagesDir = Path.Combine(FileSystem.AppDataDirectory, "Images");
            string bookImagesDir = Path.Combine(FileSystem.AppDataDirectory, "Images", "Books");
            Directory.CreateDirectory(imagesDir);
            Directory.CreateDirectory(bookImagesDir);
            return services;
        }

    }
}
