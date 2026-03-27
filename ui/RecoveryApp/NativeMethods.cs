using System.Runtime.InteropServices;

namespace RecoveryApp;

internal static class NativeMethods
{
    [UnmanagedFunctionPointer(CallingConvention.Cdecl)]
    internal delegate void ProgressCallback(uint percent, IntPtr stage, IntPtr userData);

    [UnmanagedFunctionPointer(CallingConvention.Cdecl)]
    internal delegate void FileCallback(IntPtr fileType, ulong offset, ulong estimatedSize, IntPtr userData);

    [StructLayout(LayoutKind.Sequential, CharSet = CharSet.Ansi)]
    internal struct RecoveryOptions
    {
        [MarshalAs(UnmanagedType.LPStr)]
        public string image_path;
        public ulong start_offset;
        public ulong end_offset;
    }

    [DllImport("recovery_engine", CallingConvention = CallingConvention.Cdecl)]
    internal static extern int recover_files(ref RecoveryOptions options,
        ProgressCallback progressCb,
        FileCallback fileCb,
        IntPtr userData);
}
