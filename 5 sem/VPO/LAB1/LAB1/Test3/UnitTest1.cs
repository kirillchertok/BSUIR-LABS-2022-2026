namespace Test3
{
    public class UnitTest1
    {
        private readonly Task3Functions _task;
        public UnitTest1()
        {
            _task = new Task3Functions();
        }

        [Fact]
        public void checkInt_ShouldReturnSuccess()
        {
            var input = "123";

            var output = _task.checkNumber(input);

            Assert.Equal(123, output);
        }

        [Fact]
        public void checkInt_ShouldReturnError()
        {
            var input = "invalid";

            var output = _task.checkNumber(input);

            Assert.Equal(-1, output);
        }

        [Fact]
        public void checkInputInt_ShouldReturnSuccess()
        {
            var textInput = "¬ведите ширину: ";
            var textError = "ќшибка в вводе ширины";

            string[] inputs = {"101"};
            var inputEnumerator = new StringEnumerator(inputs);

            using (var stringReader = new StringReader(inputEnumerator.GetNext()))
            {
                using (var stringWriter = new StringWriter())
                {
                    Console.SetOut(stringWriter);

                    Console.SetIn(stringReader);

                    int num = _task.checkInputNumber(textInput, textError);
                    Assert.Equal(101, num);
                }
            }
        }

        //[Fact]
        //public void checkInputInt_ShouldReturnError()
        //{
        //    var textInput = "¬ведите ширину: ";
        //    var textError = "ќшибка в вводе ширины";

        //    string[] inputs = { "invalid", "101" };
        //    var inputEnumerator = new StringEnumerator(inputs);

        //    using (var stringReader = new StringReader(inputEnumerator.GetNext()))
        //    {
        //        using (var stringWriter = new StringWriter())
        //        {
        //            Console.SetOut(stringWriter);

        //            Console.SetIn(stringReader);

        //            _task.checkInputInt(textInput, textError);

        //            var output = stringWriter.ToString();
        //            Assert.Contains("ќшибка в вводе ширины", output);
        //        }
        //    }
        //}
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