"""Build the 1.0 DATA launcher with a local VitaSDK and LiveArea template."""
import argparse
from concurrent.futures import ThreadPoolExecutor
from hashlib import sha256
import os
from pathlib import Path
import subprocess
import sys
from zipfile import ZipFile, ZipInfo, ZIP_STORED, ZIP_DEFLATED, BadZipFile

from tools.entry58 import stage
from tools.hot54 import compile_hot54, wrap54

BUILD = Path("build")
SPLIT = BUILD / "r123/split"
DIST = Path("dist/R123-DATA")
RUNTIME = """boot2 hle hle_file hle_heap hle_crt hle_crt2 hle_png obj_ctor
    r2d d3d9_host pal_vita mb_font platform_vita vita_pad title_video dispatch_all
    pe_load shim gfx_vita se_audio d3dx_math roster_preview vita_stage cg_stream
    react48 peer63""".split()
GENERATED = [f"funcs_{i}" for i in range(10)]
STUBS = """Audio Gxm CommonDialog Iofilemgr Ctrl Display KernelThreadMgr
    Processmgr Sysmodule Power Net NetCtl Touch Sysmem""".split()
DEFINES = ["-D__vita__", "-DMB_VITA=1", "-Isrc"]
LIVE = ["sce_sys/icon0.png", "sce_sys/pic0.png"] + [
    "sce_sys/livearea/contents/" + name for name in ("startup.png", "bg0.png", "template.xml")
]


def run(*args):
    subprocess.run([str(x) for x in args], check=True)


def compile_one(cc, name):
    print("Compiling", name, flush=True)
    src = Path("src") / (name + ".c")
    flags = ["-O3" if name in ("title_video", "d3dx_math") else "-O2"]
    if name in GENERATED:
        src = stage(src, BUILD)
        flags = ["-O1", "-fno-inline-functions-called-once"]
        if name in ("funcs_0", "funcs_2", "funcs_4"):
            flags = ["-O2", "-fno-strict-aliasing", "-fno-inline-functions-called-once",
                     "-fno-tree-vectorize"]
    if name in ("d3dx_math", "vita_pad"):
        flags.append("-mfpu=vfpv3-d16")
    if name in ("cg_stream", "vita_stage", "react48", "d3dx_math", "vita_pad"):
        flags.append("-fno-tree-vectorize")
    if name == "react48":
        flags.append("-fno-tree-slp-vectorize")
    if name in ("hle_file", "dispatch_all"):
        flags.append("-DMB_SE=1")
    if name in ("boot2", "gfx_vita", "d3d9_host"):
        flags.extend(["-DMB_GXM=1", "-Ithird_party"])
    run(cc, *flags, *DEFINES, "-w", "-c", src, "-o", BUILD / (name + ".o"))


def link(tools, lib):
    cc = tools["arm-vita-eabi-gcc"]
    run(cc, "-O2", "-Wall", "-Werror", *DEFINES, "-c", "src/assets117.c",
        "-o", SPLIT / "assets117.o")
    units = [BUILD / (name + ".o") for name in RUNTIME + GENERATED]
    units.extend(compile_hot54(cc, BUILD, run, hud) for hud in (False, True))
    wraps = ["-Wl,--wrap=" + name for name in ("fopen", "sceIoOpen", "sceIoGetstat", "sceIoDopen")]
    libs = [lib] + ["-lSce" + n + "_stub" for n in STUBS] + ["-lm", "-lc"]
    elf, velf = SPLIT / "MBAACC.elf", SPLIT / "MBAACC.velf"
    pad = SPLIT / "sce_tail.c"
    # Reserve space for Vita export metadata. A toolchain change can shift the layout.
    for room in (4608, 5632, 6656, 7680, 4096, 2048):
        pad.write_text(f"const unsigned char mb_export_room[{room}]={{1}};\n", "ascii")
        run(cc, "-Wl,-q", *wrap54(), *wraps, "-Wl,-Map=" + str(SPLIT / "split.map"),
            "-o", elf, pad, SPLIT / "assets117.o", *units, *libs)
        try:
            run(tools["vita-elf-create"], elf, velf)
            break
        except subprocess.CalledProcessError:
            if room == 2048:
                raise
    run(tools["vita-make-fself"], "-c", velf, SPLIT / "eboot.bin")
    run(tools["vita-mksfoex"], "-s", "TITLE_ID=MBAA00003", "-s", "APP_VER=02.23",
        "MELTY BLOOD", BUILD / "param.sfo")


def livearea(template):
    if template.is_dir():
        art = {key: (template / key).read_bytes() for key in LIVE}
    else:
        with ZipFile(template) as archive:
            if any(archive.namelist().count(key) != 1 for key in LIVE):
                raise ValueError("Missing or duplicate LiveArea file in template")
            art = {key: archive.read(key) for key in LIVE}
    for key, data in art.items():
        if not data or (key.endswith(".png") and not data.startswith(b"\x89PNG\r\n\x1a\n")):
            raise ValueError("Invalid LiveArea file " + key)
    return art


def pack(art):
    contents = {"sce_sys/param.sfo": (BUILD / "param.sfo").read_bytes(),
                "eboot.bin": (SPLIT / "eboot.bin").read_bytes(), **art}
    if not contents["eboot.bin"].startswith(b"SCE\0"):
        raise ValueError("Invalid SELF")
    if not all(s in contents["sce_sys/param.sfo"] for s in (b"\0PSF", b"MBAA00003", b"02.23", b"MELTY BLOOD")):
        raise ValueError("Invalid SFO")
    DIST.mkdir(parents=True, exist_ok=True)
    target = DIST / "MBAACC.vpk"
    draft = target.with_suffix(".vpk.part")
    with ZipFile(draft, "w", allowZip64=False) as archive:
        for key, data in contents.items():
            item = ZipInfo(key)
            item.create_system = 3
            item.external_attr = 0o100664 << 16
            codec = ZIP_DEFLATED if key.endswith((".xml", ".sfo")) else ZIP_STORED
            archive.writestr(item, data, compress_type=codec, compresslevel=9)
    with ZipFile(draft) as archive:
        if (archive.namelist() != list(contents) or archive.getinfo("eboot.bin").compress_type != ZIP_STORED
                or any(archive.read(k) != v for k, v in contents.items())):
            raise ValueError("VPK verification failed")
    draft.replace(target)
    digest = sha256(target.read_bytes()).hexdigest()
    (DIST / "R123-DATA-SHA256.txt").write_text(digest + "  MBAACC.vpk\n", "ascii")
    print(digest, target)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--template", type=Path, required=True, help="Local VPK or directory containing sce_sys/")
    parser.add_argument("--libvita2d", type=Path, help="External libvita2d.a (defaults to VitaSDK)")
    parser.add_argument("-j", "--jobs", type=int, default=3, help="Concurrent compilations (default 3)")
    args = parser.parse_args()
    if not __debug__ or args.jobs < 1:
        parser.error("Use normal Python without -O, and at least one job")
    if not os.environ.get("VITASDK"):
        parser.error("Set VITASDK to your local SDK directory")
    sdk = Path(os.environ["VITASDK"]).resolve()
    lib = (args.libvita2d or sdk / "arm-vita-eabi/lib/libvita2d.a").resolve()
    template = args.template.resolve()
    os.chdir(Path(__file__).resolve().parent)
    if template == (DIST / "MBAACC.vpk").resolve():
        parser.error("Keep the input template separate from the output VPK")
    tools = {name: sdk / "bin" / (name + (".exe" if os.name == "nt" else ""))
             for name in ("arm-vita-eabi-gcc", "vita-elf-create", "vita-make-fself", "vita-mksfoex")}
    for path in [*tools.values(), lib]:
        if not path.is_file():
            parser.error(f"Missing dependency {path}")
    art = livearea(template)
    os.environ["VITASDK"] = str(sdk)
    os.environ["PATH"] = str(sdk / "bin") + os.pathsep + os.environ["PATH"]
    SPLIT.mkdir(parents=True, exist_ok=True)
    tmp = BUILD / "tmp"
    tmp.mkdir(exist_ok=True)
    os.environ["TEMP"] = os.environ["TMP"] = str(tmp.resolve())
    work = [GENERATED[n] for n in (4, 0, 2, 1, 3, 6, 5, 7, 8, 9)] + RUNTIME
    with ThreadPoolExecutor(max_workers=args.jobs) as pool:
        list(pool.map(lambda n: compile_one(tools["arm-vita-eabi-gcc"], n), work))
    link(tools, lib)
    pack(art)


if __name__ == "__main__":
    try:
        main()
    except (OSError, ValueError, BadZipFile, subprocess.CalledProcessError) as error:
        sys.exit(str(error))
