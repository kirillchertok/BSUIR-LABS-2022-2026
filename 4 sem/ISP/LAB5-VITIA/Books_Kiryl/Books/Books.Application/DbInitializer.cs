using Microsoft.Extensions.DependencyInjection;

namespace Books.Application
{
    public static class DbInitializer
    {
        public static async Task Initialize(IServiceProvider services)
        {
            var unitOfWork = services.GetRequiredService<IUnitOfWork>();

            await unitOfWork.DeleteDataBaseAsync();
            await unitOfWork.CreateDataBaseAsync();

       
            IReadOnlyList<Author> authors =
                [
                    new() { FirstName = "DbAuthor1", LastName = "DbLastName1", Age = 41, DateOfBirth = new DateTime(2000,10,10) },
                    new() { FirstName = "DbAuthor2", LastName = "DbLastName2", Age = 20, DateOfBirth = new DateTime(1956, 10, 10) },
                ];
            authors[0].Id = 1;

            foreach (var author in authors)
                await unitOfWork.AuthorRepository.AddAsync(author);

            await unitOfWork.SaveAllAsync();

            for (int i = 0; i < 2; i++)
            {
                await unitOfWork.BookRepository.AddAsync(
                    new()
                {
                    Rating = 4,
                    Title = "qrrwqrqr",
                    Description = "description",
                    DatePublished = new DateTime(2000, 10, 10),
                    Author = authors[0]
                });
            }

            await unitOfWork.SaveAllAsync();
        }
    }
}
