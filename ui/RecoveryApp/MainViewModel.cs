using System.Collections.ObjectModel;
using System.ComponentModel;
using System.Runtime.CompilerServices;
using System.Runtime.InteropServices;

namespace RecoveryApp;

public sealed class MainViewModel : INotifyPropertyChanged
{
    private string _imagePath = string.Empty;
    private string _stageText = "待命";
    private int _progressPercent;

    public string ImagePath
    {
        get => _imagePath;
        set { _imagePath = value; OnPropertyChanged(); }
    }

    public string StageText
    {
        get => _stageText;
        set { _stageText = value; OnPropertyChanged(); }
    }

    public int ProgressPercent
    {
        get => _progressPercent;
        set { _progressPercent = value; OnPropertyChanged(); }
    }

    public ObservableCollection<RecoveredFileItem> RecoveredFiles { get; } = new();

    public async Task StartRecoveryAsync()
    {
        RecoveredFiles.Clear();
        StageText = "初始化中...";
        ProgressPercent = 0;

        await Task.Run(() =>
        {
            var opt = new NativeMethods.RecoveryOptions
            {
                image_path = ImagePath,
                start_offset = 0,
                end_offset = 0,
            };

            var progress = new NativeMethods.ProgressCallback((percent, stage, _) =>
            {
                App.Current.Dispatcher.Invoke(() =>
                {
                    ProgressPercent = (int)percent;
                    StageText = Marshal.PtrToStringAnsi(stage) ?? string.Empty;
                });
            });

            var fileCb = new NativeMethods.FileCallback((type, offset, estimated, _) =>
            {
                App.Current.Dispatcher.Invoke(() =>
                {
                    RecoveredFiles.Add(new RecoveredFileItem
                    {
                        Type = Marshal.PtrToStringAnsi(type) ?? "unknown",
                        Offset = offset,
                        EstimatedSize = estimated,
                    });
                });
            });

            var rc = NativeMethods.recover_files(ref opt, progress, fileCb, IntPtr.Zero);
            if (rc != 0)
            {
                App.Current.Dispatcher.Invoke(() => StageText = $"恢复失败, code={rc}");
            }
        });
    }

    public event PropertyChangedEventHandler? PropertyChanged;
    private void OnPropertyChanged([CallerMemberName] string? name = null) =>
        PropertyChanged?.Invoke(this, new PropertyChangedEventArgs(name));
}

public sealed class RecoveredFileItem
{
    public string Type { get; set; } = string.Empty;
    public ulong Offset { get; set; }
    public ulong EstimatedSize { get; set; }
}
