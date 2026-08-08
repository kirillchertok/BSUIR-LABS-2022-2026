namespace Test5
{
    public class UnitTest1
    {
        private readonly Task5Functions _task;
        public UnitTest1()
        {
            _task = new Task5Functions();
        }
        [Fact]
        public void Run_WrongFolderName()
        {
            string folderName = "qwe";
            string fileExtension = ".txt";

            using (var stringWriter = new StringWriter())
            {
                Console.SetOut(stringWriter);

                _task.Run(folderName, fileExtension);

                var output = stringWriter.ToString();

                Assert.Contains("Не найдена папка", output);
            }
        }

        [Fact]
        public void GetFiles_NoFiles()
        {
            string folderName = "testForLab1VPO2";
            string fileExtension = ".txt";

            string path = $"C:\\{folderName}";

            var res = _task.getFiles(path, fileExtension);

            Assert.Equal(0, res.Count);
        }

        [Fact]
        public void GetFiles_AnyFiles()
        {
            string folderName = "testForLab1VPO";
            string fileExtension = ".txt";

            string path = $"C:\\{folderName}";

            var res = _task.getFiles(path, fileExtension);

            Assert.NotNull(res);
        }
    }
}