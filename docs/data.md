# 校验运行文件

`tools/prepare_data.py` 按 1.0 的 SHA-256 清单逐项核对文件，也可以导出不含存档、设置和回放的副本。需要 Python 3.8 或更高版本。

- **原游戏运行文件**　使用含 `MBAACC.exe` 的目录，保留原有子目录结构。
- **移植资源**　使用含 `actors50.bin` 的 `mbaacc` 目录或其 ZIP 备份。工具无法仅从 PC 安装目录生成这些资源。

如果两部分已合并，原游戏运行文件应位于 `mbaacc/gamedata/`。

## Windows

1. 解压 [1.0 源码包](https://github.com/Miyazaki-Asahi/mbaacc-psvita/archive/refs/tags/v1.0.zip)，将移植资源目录或 ZIP 拖到 [Prepare DATA.bat](../tools/Prepare%20DATA.bat) 上。
2. 选 `1` 校验，或选 `2` 导出副本。导出需要约 4 GB 可用空间。
3. 输入原游戏运行文件所在目录。如果已包含 `gamedata/`，直接按回车。
4. 导出时选择保存位置。将生成的 `MBAACC-1.0/data/mbaacc/` 按[安装说明](installation.md)复制到 PS Vita。

## 命令行

在仓库根目录执行。校验已合并的目录或备份时，任选一条命令。

```powershell
python tools/prepare_data.py "D:\Backup\data\mbaacc"
python tools/prepare_data.py "D:\Backup\mbaacc.zip"
```

文件分开存放时，用 `--gamedata` 指定原游戏目录。加上 `--output` 可导出到一个尚不存在的目录。

```powershell
python tools/prepare_data.py "D:\Backup\data\mbaacc" --gamedata "D:\Games\MBAACC" --output "D:\Ready"
```

校验通过后，`D:\Ready\data\mbaacc` 中应有 11,441 个文件，共 3,208,431,867 字节。文件缺失或版本不符时，工具会报告相对路径并停止导出，原目录保持不变。

[安装说明](installation.md) · [返回首页](../README.md)
