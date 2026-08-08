namespace Chertok.Domain.Entities
{
    public class Hero : Entity
    {
        public Hero()
        {
            
        }
        private List<Ability> _abilities = new();
        public Hero(string name, DateTime dateOfBirth)
        {
            Name = name;
            DateOfBirth = dateOfBirth;
        }
        public string Name { get; set; }
        public DateTime DateOfBirth { get; set;}
        public IReadOnlyList<Ability> abilities
        {
            get => _abilities.AsReadOnly();
        }
    }
}
