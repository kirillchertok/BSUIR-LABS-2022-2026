using System.Collections.Specialized;

namespace Test2
{
    public class UnitTest1
    {
        private readonly Task2Functions _task2Functions;

        public UnitTest1()
        {
            _task2Functions = new Task2Functions();
        }

        [Fact]
        public void IsNumberContains_ShouldReturnTrue_WhenNumberIsInString()
        {
            string input = "Hello123";

            bool result = _task2Functions.IsNumberContains(input);

            Assert.True(result);
        }

        [Fact]
        public void IsNumberContains_ShouldReturnFalse_WhenNoNumberInString()
        {
            string input = "Hello";

            bool result = _task2Functions.IsNumberContains(input);

            Assert.False(result);
        }

        [Fact]
        public void PrintPersonsAndStatistics_ShouldPrintCorrectStatistics()
        {
            var persons = new List<Person>
            {
                new Person("Doe", "John", 25),
                new Person("Smith", "Jane", 30),
                new Person("Brown", "James", 20)
            };

            using (var stringWriter = new StringWriter())
            {
                Console.SetOut(stringWriter);

                _task2Functions.PrintPersonsAndStatistics(persons);

                var output = stringWriter.ToString();

                Assert.Contains("Самый маленький возраст - 20", output);
                Assert.Contains("Самый большой возраст - 30", output);
                Assert.Contains("Средний возраст - 25", output);
            }
        }

        [Fact]
        public void AddDefaultPersons_ShouldAddDefaultPersons()
        {
            var persons = new List<Person>();

            _task2Functions.AddDefaultPersons(persons);

            Assert.Equal(4, persons.Count);
            Assert.Contains(persons, p => p.SurName == "Chertok" && p.Name == "Kirill" && p.Age == 19);
        }
    }
    public class StringEnumerator
    {
        private readonly string[] _inputs;
        private int _currentIndex;

        public StringEnumerator(string[] inputs)
        {
            _inputs = inputs;
            _currentIndex = 0;
        }

        public string GetNext()
        {
            if (_currentIndex < _inputs.Length)
            {
                return _inputs[_currentIndex++];
            }
            return "";
        }
    }
}