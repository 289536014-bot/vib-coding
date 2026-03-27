# Disk Recovery Solution (UI + Engine)

根据你的调整方案，项目改为 **分层架构**：

- **UI 界面层（前端）**：C# .NET WPF
  - 展示扫描阶段与恢复进度条
  - 列出恢复出的文件命中列表
  - 预留自动更新能力
- **恢复引擎层（后端）**：C++ DLL (`recovery_engine`)
  - 底层读盘（字节/LBA）
  - 分区识别（MBR）
  - 文件系统识别（NTFS/FAT32/ext4）
  - 特征头 carving（jpg/png/pdf/zip）

## 目录结构

```text
include/recovery_api.h      # DLL 导出 C ABI
src/                        # 引擎核心实现
ui/RecoveryApp/             # WPF 前端
```

## 构建后端 DLL（Linux/Windows 都可编译）

```bash
cmake -S . -B build
cmake --build build -j
```

构建后会生成：

- `recovery_engine`（动态库，Windows 下为 `.dll`）
- `disk_recovery_cli`（命令行联调工具）

## Windows 构建前端（WPF）

```powershell
cd ui/RecoveryApp
dotnet build
```

> WPF 仅在 Windows 桌面环境运行。

## C ABI（供 C# P/Invoke）

```c
int recover_files(const RecoveryOptions* options,
                  RecoveryProgressCallback progress_cb,
                  RecoveryFileCallback file_cb,
                  void* user_data);
```

## 说明

当前实现重点是“可落地的分层骨架 + 可调用 DLL 接口”。
下一步若你同意，我可以继续把下面三块做成生产级：

1. NTFS: MFT 记录解析、$DATA 非驻留数据跑簇链
2. FAT32: 已删除目录项 + FAT 链重建
3. ext4: inode/extent + journal 回放策略


## 快速自测（Smoke Test）

```bash
./tests/smoke_test.sh
```

该脚本会：

1. 重新构建后端
2. 生成 `tests/sample.img` 测试镜像（包含 MBR 签名和 JPG 文件头）
3. 运行 `disk_recovery_cli`
4. 断言输出中存在分区检测与 carving 命中结果
