# 构建 MBAACC Vita 1.0

只安装游戏可直接[下载 VPK](https://github.com/Miyazaki-Asahi/mbaacc-psvita/releases/download/v1.0/MBAACC.vpk)。自行编译时，`build.py` 从 `src/` 构建 `eboot.bin`，再与应用参数和 LiveArea 文件一起打包。

## 准备工作

- Python 3.8 或更高版本，仅使用标准库。构建工具会核对源码结构，请保留 Python 的断言检查。
- 本地 VitaSDK，包含 `arm-vita-eabi-gcc`、`vita-elf-create`、`vita-make-fself`、`vita-mksfoex` 和 PS Vita 系统桩库。参考编译器版本为 GCC 15.2.0。
- 匹配 [vita2d.h](third_party/vita2d.h) 的 PS Vita 静态库 `libvita2d.a`。默认从 `$VITASDK/arm-vita-eabi/lib/` 查找，也可使用下方命令指定。参考库的 SHA-256 为 `87c533b187ea5f750e3a09dfc5021e6916352cbcd7e27531c3431cf3eb60f753`。
- 自行准备的 LiveArea 目录或本地已有的 VPK。脚本仅读取以下五个文件。传入目录时，目录下的第一层须为 `sce_sys`。模板里的程序和应用参数均不会写入新包。

```text
sce_sys/
├── icon0.png
├── pic0.png
└── livearea/contents/
    ├── startup.png
    ├── bg0.png
    └── template.xml
```

## 在 Windows 上编译

在本文件所在的 `port` 目录打开 PowerShell。将示例路径换成自己的本地目录。

```powershell
$env:VITASDK = 'D:\VitaSDK'
python -B build.py --libvita2d 'D:\Libraries\libvita2d.a' --template 'D:\LiveArea' -j 3
```

如果静态库已经装入 VitaSDK，且使用已有的 VPK 提供图标，可改用以下命令。

```powershell
python -B build.py --template 'D:\Backup\MBAACC.vpk' -j 3
```

`-j` 控制并行编译任务数，内存不足时可设为 `1`。工具会在 `build/` 中生成中间文件。更换编译器后，请使用干净的工作目录构建，避免复用旧版工具链生成的对象文件。

## 检查结果

| 路径 | 内容 |
| --- | --- |
| `build/r123/split/eboot.bin` | 新编译的 PS Vita 程序 |
| `dist/R123-DATA/MBAACC.vpk` | 安装包，包含程序、应用参数和五个 LiveArea 文件 |
| `dist/R123-DATA/R123-DATA-SHA256.txt` | 本次安装包的 SHA-256 |

再次构建会替换上述输出，请把输入模板和需要保留的包放在输出目录外。工具链和 LiveArea 图像不同都可能改变最终校验值。

```powershell
Get-FileHash -Algorithm SHA256 .\dist\R123-DATA\MBAACC.vpk
Get-Content .\dist\R123-DATA\R123-DATA-SHA256.txt
```

第三方组件的许可见 [vita2d](third_party/LICENSE.vita2d) 和 [PL_MPEG](third_party/LICENSE.pl_mpeg)。另请参阅[项目说明](../NOTICE.md)和[安装指南](../docs/installation.md)。
