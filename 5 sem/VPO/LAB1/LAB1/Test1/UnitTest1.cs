using System;
using System.Threading.Tasks;
using Xunit;
using Xunit.Abstractions;

namespace Test1
{
    public class UnitTest1
    {
        [Fact]
        public void TestPrintGreeting()
        {
            var stringWriter = new StringWriter();

            var originalConsoleOut = Console.Out;

            try
            {
                Console.SetOut(stringWriter);

                Task1Functions task = new Task1Functions();
                task.PrintGreeting();

                var output = stringWriter.ToString();

                Assert.Contains("Hello, World!", output);
                Assert.Contains("Andhiagain!", output);
            }
            finally
            {
                Console.SetOut(originalConsoleOut);
            }
        }
        [Fact]
        public void TestGenerateExclamationString()
        {
            Task1Functions task = new Task1Functions();
            string result = task.GenerateExclamationString();

            Assert.All(result.ToCharArray(), c => Assert.Equal('!', c));

            Assert.InRange(result.Length, 5, 50);
        }
    }
}
