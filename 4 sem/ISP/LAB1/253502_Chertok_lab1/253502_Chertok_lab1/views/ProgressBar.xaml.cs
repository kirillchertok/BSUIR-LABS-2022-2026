namespace _253502_Chertok_lab1.views;

public partial class ProgressBar : ContentPage
{
    static CancellationTokenSource cancellationTokenSource = new CancellationTokenSource();
    public ProgressBar()
	{
		InitializeComponent();
	}

    private async void Button_Start_Clicked(object sender, EventArgs e)
    {
        if (!cancellationTokenSource.IsCancellationRequested)
        {
            cancellationTokenSource.Cancel();
        }

        cancellationTokenSource = new CancellationTokenSource();
        this.WelcomeLabel.Text = "Computing";

        await Task.Run(() => { CalculateIntegral(cancellationTokenSource.Token); });
    }

    private void Button_Cancel_Clicked(object sender, EventArgs e)
    {
        if(this.WelcomeLabel.Text != "Computing")
        {
            return;
        }
        cancellationTokenSource.Cancel();

        this.Dispatcher.DispatchAsync(() =>
        {
            this.PercentLabel.Text = "0%";
            this.WelcomeLabel.Text = "Operation Canceled";
            this.ProgressBarName.Progress = 0;
        });
    }
    private void CalculateIntegral(CancellationToken token)
    {
        double integral = 0;
        int delay = 0;
        for (double i = 0; i <= 1; i += 0.00001)
        {
            integral += Math.Sin(i) * 0.00001;
            if (token.IsCancellationRequested)
            {
                return;
            }
            this.Dispatcher.DispatchAsync(() =>
            {
                this.ProgressBarName.Progress = i;
                this.PercentLabel.Text = Math.Round(i * 100).ToString() + "%";
            });
            for (int j = 0; j < 1000; j++)
            {
                delay = 2 * 2;
            }
        }
        this.Dispatcher.DispatchAsync(() =>
        {
            this.WelcomeLabel.Text = integral.ToString();
        });
        return;
    }
}