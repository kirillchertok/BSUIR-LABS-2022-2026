using Books.Pages;

namespace Books
{
    public partial class AppShell : Shell
    {
        public AppShell()
        {
            InitializeComponent();

            Routing.RegisterRoute(nameof(BookDetailPage), typeof(BookDetailPage));
            Routing.RegisterRoute(nameof(UpdateBookPage), typeof(UpdateBookPage));
            Routing.RegisterRoute(nameof(AddAuthorPage), typeof(AddAuthorPage));
            Routing.RegisterRoute(nameof(AddBookPage), typeof(AddBookPage));
            Routing.RegisterRoute(nameof(UpdateeAuthorPage), typeof(UpdateeAuthorPage));
        }
    }
}
