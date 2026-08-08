using System;
using System.IO;
using System.Net.Http;
using System.Threading.Tasks;
using Moq;
using Xunit;

namespace Test6
{
    public class UnitTest1
    {
        [Fact]
        public void GetFileNameFromUrl_ValidUrl_ReturnsCorrectFileName()
        {
            var fileDownloader = new Task6Functions(new HttpClient());
            var url = "https://example.com/testfile.pdf";

            var result = fileDownloader.GetFileNameFromUrl(url);

            Assert.Equal("testfile.pdf", result);
        }

        [Fact]
        public async Task SaveFileAsync_ValidInput_SavesFileSuccessfully()
        {
            var fileDownloader = new Task6Functions(new HttpClient());
            var folderPath = Path.Combine(Path.GetTempPath(), "TestFolder");
            var fileName = "testfile.txt";
            var fileBytes = new byte[] { 1, 2, 3, 4 };

            if (Directory.Exists(folderPath))
            {
                Directory.Delete(folderPath, true);
            }

            var filePath = await fileDownloader.SaveFileAsync(fileBytes, folderPath, fileName);

            Assert.True(File.Exists(filePath));

            Directory.Delete(folderPath, true);
        }

        [Fact]
        public void GetFileNameFromUrl_InvalidUrl_ThrowsArgumentException()
        {
            var fileDownloader = new Task6Functions(new HttpClient());
            var invalidUrl = "invalid_url";

            Assert.Throws<ArgumentException>(() => fileDownloader.GetFileNameFromUrl(invalidUrl));
        }
    }

}