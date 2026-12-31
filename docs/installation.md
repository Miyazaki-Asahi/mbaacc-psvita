# 安装 MBAACC Vita 1.0

1. [下载 VPK](https://github.com/Miyazaki-Asahi/mbaacc-psvita/releases/download/v1.0/MBAACC.vpk)。
2. 自行整理原版游戏运行文件，放入 1.0 移植资源的 `mbaacc/gamedata/` 目录。
3. 将整个 `mbaacc` 文件夹复制到 `ux0:data/`，约占 3.21 GB。
4. 用 VitaShell 安装 `MBAACC.vpk`。

## 目录结构

```text
ux0:data/mbaacc/
├── actors50.bin
├── assets117/
├── ext/
└── gamedata/
    ├── MBAACC.exe
    ├── Information/
    └── dat/
```

1.0 对应的 `MBAACC.exe` 大小为 1,400,832 字节。若无法启动，请先[检查文件版本](data.md)。覆盖安装前请备份存档。

[按键说明](controls.md) · [返回首页](../README.md)
