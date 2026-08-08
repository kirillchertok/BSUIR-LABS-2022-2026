namespace _253502_Chertok_lab1;
using _253502_Chertok_lab1.Services;
using _253502_Chertok_lab1.Entities;
using Android.Util;

public partial class SQLitePage : ContentPage
{
    IDbService db;
    public SQLitePage(IDbService db)
	{
        this.db = db;
		InitializeComponent();
	}
    List<int> Ids = new List<int>();
    public void OnSelectedIndexChanged(object sender, EventArgs e)
    {
        resultBox.ItemsSource = db.GetWorks(Ids[(this.Picker.SelectedIndex)]).Select(o => o.Name).ToArray();
    }
    public void OnLoadPage(object sender, EventArgs e)
    {
        db.Init();

        List<Brigada> brigados = db.GetAllBrigades().ToList();
        List<string> Names = new List<string>();

        for (int i = 0; i < brigados.Count; i++)
        {
            Names.Add(brigados[i].Name);
            Ids.Add(brigados[i].Id);
        }

        this.Picker.ItemsSource = Names;
        this.Picker.ItemsSource = this.Picker.GetItemsAsArray();

        this.Picker.SelectedIndex = 0;
        OnSelectedIndexChanged(sender, e);
    }
}