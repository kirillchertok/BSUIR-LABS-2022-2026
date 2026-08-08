using Microsoft.Extensions.Logging;
using _253502_Chertok_lab1.Services;
using System.ComponentModel.Design;
using Microsoft.Extensions.DependencyInjection;
using _253502_Chertok_lab1.views;
namespace _253502_Chertok_lab1
{
    public static class MauiProgram
    {
        public static MauiApp CreateMauiApp()
        {
            var builder = MauiApp.CreateBuilder();
            builder
                .UseMauiApp<App>()
                .ConfigureFonts(fonts =>
                {
                    fonts.AddFont("OpenSans-Regular.ttf", "OpenSansRegular");
                    fonts.AddFont("OpenSans-Semibold.ttf", "OpenSansSemibold");
                });
            builder.Services.AddTransient<IDbService, SQLiteService>();
            builder.Services.AddSingleton<SQLitePage>();

            builder.Services.AddTransient<IRateService, RateService>();
            builder.Services.AddSingleton<ApiPage>();

            //Uri uri = new Uri("https://www.nbrb.by/api/exrates/rates");
            //builder.Services.AddHttpClient<IHttpService, IRateService>(opt => opt.BaseAddress = new Uri("https://www.nbrb.by/api/exrates/rates"));
            //builder.Services.AddHttpClient<IRateService>(opt => opt.BaseAddress = uri);
            builder.Services.AddHttpClient<IRateService, RateService>();


#if DEBUG
            builder.Logging.AddDebug();
#endif
            
            return builder.Build();
        }
    }
}
