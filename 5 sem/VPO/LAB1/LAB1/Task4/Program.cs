public class Task4Functions 
{
    public string addRow(int r, int g, int b)
    {
        string hexColor = "#" +
            (r.ToString("X").Length == 1 ? ("0" + r.ToString("X")) : r.ToString("X"))
            +
            (g.ToString("X").Length == 1 ? ("0" + g.ToString("X")) : g.ToString("X"))
            +
            (b.ToString("X").Length == 1 ? ("0" + b.ToString("X")) : b.ToString("X"));
        return $"    <tr style=\"height: 0.01px;\"><th style=\"height: 0.1px;background-color: rgb({r},{g},{b}); width: 500px;\"></th></tr>\r\n";
    }
    public void Run()
    {
        string defaultStart = "<!DOCTYPE HTML>\r\n<html>\r\n <head>\r\n  <meta charset=\"utf-8\">\r\n  <title>Таблица цветов</title>\r\n </head>\r\n <body>\r\n  <table style=\"border: none; border-spacing: 0;\">\r\n   <tr>\r\n    <th>Цвет</th>\r\n </tr>\r\n";
        string defaultEnd = "  </table>\r\n </body>\r\n</html>";

        string result = defaultStart;

        int r = 255;
        int g = 255;
        int b = 255;

        while (r > 0 && g > 0 && b > 0)
        {
            result += addRow(r, g, b);
            r--;
            g--;
            b--;
        }

        result += defaultEnd;

		File.WriteAllText("result.html", result);

		Console.WriteLine(result);
    }
}
class Program
{
    static void Main(string[] args)
    {
        Task4Functions task3 = new Task4Functions();
        task3.Run();
    }
}


