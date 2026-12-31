#!/usr/bin/env python3
"""Check or stage an existing MBAACC Vita 1.0 DATA set without copying user files."""

import argparse
import hashlib
import os
from pathlib import Path
import shutil
import stat
import tempfile
import zipfile
from contextlib import ExitStack


MANIFESTS = {
    "data-1.0.sha256": "04e6ddab5b56caba1fa0d587f36e8a8e43ebb2b7f0b3f912fa7ddb1cae2ec629",
    "data-1.0-ext.sha256": "5b8c994662e1d0b45808c5f468a6919b238b08fa91a72ac45479f2981f742fb7",
}
TOTAL_BYTES = 3_208_431_867
MARKER = "actors50.bin"
NEWER_FILE = "mb96_124.bin"


def inventory():
    result = {}
    for name, digest in MANIFESTS.items():
        # Normalize CRLF from Windows checkouts before validating the allowlist.
        text = Path(__file__).with_name(name).read_text(encoding="ascii")
        if hashlib.sha256(text.encode("ascii")).hexdigest() != digest:
            raise ValueError(f"清单异常，请重新获取 {name}")
        for line in text.splitlines():
            expected, relative = line.split("  ", 1)
            result[relative] = expected
    return result


def check_kind(path, directory):
    info = path.lstat()
    if (stat.S_ISLNK(info.st_mode) or
            getattr(info, "st_file_attributes", 0) & stat.FILE_ATTRIBUTE_REPARSE_POINT):
        raise ValueError(f"请使用真实目录和文件，检测到链接或重解析点 {path}")
    if not (stat.S_ISDIR if directory else stat.S_ISREG)(info.st_mode):
        raise ValueError(f"文件类型错误 {path}")
    return info.st_size


def disk_entry(root, name, checked):
    path = root / name
    folder = path.parent
    while folder not in checked:
        check_kind(folder, True)
        checked.add(folder)
        if folder == root:
            break
        folder = folder.parent
    size = check_kind(path, False)
    return size, lambda: path.open("rb")


def find_entries(args, stack, paths):
    source = args.source.resolve(strict=True)
    archive = None
    roots = ("data/mbaacc/", "mbaacc/", "")
    if source.is_file():
        archive = stack.enter_context(zipfile.ZipFile(source))
        members = set(archive.namelist())
        if len(members) != len(archive.infolist()):
            raise ValueError("ZIP 含重名项目，请先核对备份。")
        matches = [r for r in roots if r + MARKER in members]
        if len(matches) != 1:
            raise ValueError("请提供一份完整的移植资源 ZIP，或先合并解压分包。")
        prefix = matches[0]
        newer = prefix + NEWER_FILE in members
    else:
        options = [source / r for r in roots if (source / r / MARKER).is_file()]
        if len(options) != 1:
            raise ValueError(f"请指定含 {MARKER} 的 mbaacc 目录，或其上一级 data 目录。")
        source = options[0]
        newer = (source / NEWER_FILE).exists()
    if newer:
        print(f"检测到额外资源 {NEWER_FILE}，1.0 将忽略此文件。")

    separate = args.gamedata.resolve(strict=True) if args.gamedata else None
    checked, missing, entries = set(), [], {}
    for name in paths:
        try:
            if separate and name.startswith("gamedata/"):
                entries[name] = disk_entry(separate, name[len("gamedata/"):], checked)
            elif archive:
                key = prefix + name
                member = archive.getinfo(key)
                entries[name] = (member.file_size, lambda k=key: archive.open(k))
            else:
                entries[name] = disk_entry(source, name, checked)
        except (KeyError, FileNotFoundError):
            missing.append(name)
    if missing:
        raise ValueError(f"缺少 {len(missing)} 个文件，例如 " + "、".join(missing[:5]))
    if sum(size for size, _ in entries.values()) != TOTAL_BYTES:
        print("文件总大小与 1.0 不一致，正在定位错误文件。")
    return entries


def verify(entries, paths, target):
    remaining = TOTAL_BYTES
    for i, (name, expected) in enumerate(paths.items(), 1):
        _, reader = entries[name]
        digest = hashlib.sha256()
        with ExitStack() as files:
            src = files.enter_context(reader())
            if target:
                dest = target / name
                dest.parent.mkdir(parents=True, exist_ok=True)
                out = files.enter_context(dest.open("xb"))
            while True:
                block = src.read(1024 * 1024)
                if not block:
                    break
                remaining -= len(block)
                if remaining < 0:
                    raise ValueError(f"数据超出预期大小 {name}")
                digest.update(block)
                if target:
                    out.write(block)
        if digest.hexdigest() != expected:
            raise ValueError(f"文件内容与 1.0 不符 {name}")
        if i % 1000 == 0:
            print(f"已核对 {i:,} / {len(paths):,}", flush=True)
    if remaining:
        raise ValueError("文件总大小有误。")


def run(args):
    paths = inventory()
    with ExitStack() as stack:
        output = args.output
        if output:
            if os.path.lexists(output):
                raise ValueError(f"目标已存在，未覆盖。请换一个新目录 {output}")
            if shutil.disk_usage(output.parent).free < TOTAL_BYTES:
                raise ValueError("目标磁盘空间不足，请至少预留 4 GB。")
        entries = find_entries(args, stack, paths)
        if output:
            with tempfile.TemporaryDirectory(dir=output.parent) as tmp:
                ready = Path(tmp) / "ready"
                verify(entries, paths, ready / "data/mbaacc")
                if os.path.lexists(output):
                    raise ValueError(f"目标已存在，未覆盖 {output}")
                ready.rename(output)
            print("已生成", output / "data/mbaacc")
        else:
            verify(entries, paths, None)
    print(f"1.0 所需的 {len(paths):,} 个文件已全部通过 SHA-256 核对。")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description="核对 MBAACC Vita 1.0 运行文件，默认只读。")
    parser.add_argument("source", type=Path, help="移植资源目录（含 actors50.bin）或 ZIP")
    parser.add_argument("--gamedata", type=Path, help="原版游戏目录（含 MBAACC.exe）")
    parser.add_argument("--output", type=Path, help="生成干净副本的新目录，需指定已有的上级目录")
    try:
        run(parser.parse_args())
    except (OSError, ValueError, RuntimeError, zipfile.BadZipFile, EOFError) as error:
        parser.exit(1, f"未通过核对。{error}\n")
