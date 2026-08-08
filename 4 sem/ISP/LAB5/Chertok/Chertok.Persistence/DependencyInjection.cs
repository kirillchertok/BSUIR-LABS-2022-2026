using Chertok.Persistence.Data;
using Chertok.Persistence.Repository;
using Microsoft.EntityFrameworkCore;
using Microsoft.Extensions.DependencyInjection;
using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace Chertok.Persistence
{
    public static class DependencyInjection
    {
        public static IServiceCollection AddPersistence(this IServiceCollection services)
        {
            services.AddSingleton<IUnitOfWork, EfUnitOfWork>();
            return services;
        }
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
