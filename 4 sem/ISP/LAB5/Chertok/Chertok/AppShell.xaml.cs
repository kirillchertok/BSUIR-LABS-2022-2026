using Chertok.Pages;

namespace Chertok
{
    public partial class AppShell : Shell
    {
        public AppShell()
        {
            InitializeComponent();

            Routing.RegisterRoute(nameof(HeroDetailPage), typeof(HeroDetailPage));
            Routing.RegisterRoute(nameof(UpdateAbilityPage), typeof(UpdateAbilityPage));
            Routing.RegisterRoute(nameof(AddHeroPage), typeof(AddHeroPage));
            Routing.RegisterRoute(nameof(AddAbilityPage), typeof(AddAbilityPage));
            Routing.RegisterRoute(nameof(UpdateHeroPage), typeof(UpdateHeroPage));
        }
    }
}
