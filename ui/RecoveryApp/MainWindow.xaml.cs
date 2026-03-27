using Microsoft.Win32;
using System.Windows;

namespace RecoveryApp;

public partial class MainWindow : Window
{
    private readonly MainViewModel _vm = new();

    public MainWindow()
    {
        InitializeComponent();
        DataContext = _vm;
    }

    private void OnBrowseClick(object sender, RoutedEventArgs e)
    {
        var dlg = new OpenFileDialog { Title = "Select disk image" };
        if (dlg.ShowDialog() == true)
        {
            _vm.ImagePath = dlg.FileName;
        }
    }

    private async void OnStartClick(object sender, RoutedEventArgs e)
    {
        await _vm.StartRecoveryAsync();
    }
}
