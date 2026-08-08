using Books.Persistence.Data;
using Books.Persistence.Repositories;
using Microsoft.EntityFrameworkCore;
using Microsoft.Extensions.DependencyInjection;


namespace Books.Persistence
{
    public static class DependencyInjection
    {
        //public static IServiceCollection AddPersistence(this IServiceCollection services)
        //{
        //    services.AddSingleton<IUnitOfWork, EfUnitOfWork>();
        //    return services;
        //}
        public static IServiceCollection AddPersistence(this IServiceCollection services, DbContextOptions options)
        {
            services
                .AddSingleton<IUnitOfWork, EfUnitOfWork>()
                .AddSingleton(new AppDbContext((DbContextOptions<AppDbContext>)options))
                ;
            return services;
        }
    }

}
