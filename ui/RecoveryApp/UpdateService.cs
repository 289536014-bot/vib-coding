namespace RecoveryApp;

public sealed class UpdateService
{
    // 预留：后续可对接版本 API / 签名校验 / 增量更新。
    public Task<bool> CheckForUpdateAsync(CancellationToken cancellationToken = default)
    {
        return Task.FromResult(false);
    }
}
