namespace Chertok.Domain.Entities
{
    public class Ability : Entity
    {
        public Ability()
        {
            
        }
        public Ability(AbilityInfo abilityInfo, double? procentDevelopment=0, double? maxDevelopment=0)
        {
            AbilityInfo = abilityInfo;
            MaxDevelopment = maxDevelopment.Value;
            ProcentDevelopment = procentDevelopment.Value;
        }
        public double MaxDevelopment { get; set; }
        public double ProcentDevelopment { get; set; }
        public AbilityInfo AbilityInfo { get; set; }
        public int? HeroId { get; set; }
        public void AddToHero(int heroId)
        {
            if (heroId <= 0) return;
            HeroId = heroId;
        }
        public void RemoveFromHero()
        {
            HeroId = 0;
        }
        public void ChangeProcentDevelopment(double procentDevelopment)
        {
            if (procentDevelopment < 0 || procentDevelopment > 100) return;
            ProcentDevelopment = procentDevelopment;
        }
    }
}
