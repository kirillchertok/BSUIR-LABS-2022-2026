namespace Test4
{
    public class UnitTest1
    {
        private readonly Task4Functions _task;
        public UnitTest1()
        {
            _task = new Task4Functions();
        }
        [Fact]
        public void addRow_ReturnFirstRow()
        {
            var str = _task.addRow(255, 255, 255);

            Assert.Equal($"    <tr style=\"height: 5px;\"><th style=\"background-color: rgb({255},{255},{255}); width: 500px;\"></th><th>#FFFFFF</th></tr>\r\n", str);
        }

        [Fact]
        public void addRow_ReturnLastRow()
        {
            var str = _task.addRow(0, 0, 0);

            Assert.Equal($"    <tr style=\"height: 5px;\"><th style=\"background-color: rgb({0},{0},{0}); width: 500px;\"></th><th>#000000</th></tr>\r\n", str);
        }
    }
}