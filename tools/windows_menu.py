"""Interactive helper for Prepare DATA.bat. All paths are treated as data."""
import argparse
from pathlib import Path
import sys
import zipfile

from prepare_data import run


def read_path(prompt):
    value = input(prompt).strip().strip('"').strip("'")
    return Path(value).expanduser() if value else None


def main():
    print("MBAACC Vita 1.0  ·  运行文件校验工具")
    print("1  只检查备份\n2  导出无存档副本（约需 4 GB）\n0  退出")
    choice = input("选择操作，默认只检查 > ").strip() or "1"
    if choice == "0":
        return
    if choice not in ("1", "2"):
        raise ValueError("请选择 1、2 或 0。")
    source = Path(sys.argv[1]) if sys.argv[1:2] and sys.argv[1] else read_path(
        "移植资源目录（含 actors50.bin）或 ZIP > ")
    if not source:
        raise ValueError("未选择备份。")
    print("备份路径", source)
    extra = read_path("原版游戏目录（含 MBAACC.exe，已有 gamedata 则按回车） > ")
    output = None
    if choice == "2":
        parent = read_path("保存到哪个文件夹？将在其中新建 MBAACC-1.0 > ")
        if not parent or not parent.is_dir():
            raise ValueError("请指定已有的上级文件夹。")
        output = parent / "MBAACC-1.0"
        print("输出目录", output)
    run(argparse.Namespace(source=source, gamedata=extra, output=output))


if __name__ == "__main__":
    try:
        main()
    except (KeyboardInterrupt, EOFError):
        sys.exit("已取消。")
    except (OSError, ValueError, RuntimeError, zipfile.BadZipFile) as error:
        sys.exit(f"未完成。{error}")
