using CommunityToolkit.Maui;
using Microsoft.Extensions.Logging;
using Chertok.Persistence;
using Chertok.Application;
using Chertok.Pages;
using Chertok.ViewModels;
using Microsoft.EntityFrameworkCore;
using Microsoft.Extensions.Configuration;
using System.Reflection;
using Chertok.Persistence.Data;

namespace Chertok
{
    public static class MauiProgram
    {
        static IServiceCollection RegisterPages(this IServiceCollection services)
        {
            services
                .AddTransient<HeroPage>()
                .AddTransient<AddHeroPage>()
                .AddTransient<AddAbilityPage>()
                .AddTransient<UpdateHeroPage>()
                .AddTransient<UpdateAbilityPage>()
                .AddTransient<HeroDetailPage>();

            return services;
        }
        static IServiceCollection RegisterViewModels(this IServiceCollection services)
        {
            services
                .AddTransient<HeroViewmodel>()
                .AddTransient<AddHeroViewModel>()
                .AddTransient<AddAbilityViewModel>()
                .AddTransient<UpdateHeroViewModel>()
                .AddTransient<UpdateAbilityViewModel>()
                .AddTransient<HeroDetailViewModel>();
            return services;
        }
        public static MauiApp CreateMauiApp()
        {
            var builder = MauiApp.CreateBuilder();

            string settingsStream = "Chertok.appsettings.json";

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

            builder.Services
                .AddApplication()
                .AddPersistence(options)
                .RegisterPages()
                .RegisterViewModels();

#if DEBUG
            builder.Logging.AddDebug();
#endif
            DbInitializer.Initialize(builder.Services.BuildServiceProvider()).Wait();
            return builder.Build();
        }
    }
}
