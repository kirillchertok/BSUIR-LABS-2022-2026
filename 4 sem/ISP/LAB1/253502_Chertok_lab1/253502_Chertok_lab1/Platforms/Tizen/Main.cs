using Microsoft.Maui;
using Microsoft.Maui.Hosting;
using System;

namespace _253502_Chertok_lab1
{
    internal class Program : MauiApplication
    {
        protected override MauiApp CreateMauiApp() => MauiProgram.CreateMauiApp();

        static void Main(string[] args)
        {
            var app = new Program();
            app.Run(args);
        }
    }
}
