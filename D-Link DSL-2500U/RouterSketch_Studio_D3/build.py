"""Build one RouterSketch D3 sketch. Requires Zig 0.13.0."""
import argparse
import hashlib
import os
from pathlib import Path
import shutil
import subprocess
import tempfile
from tools.pack import image_for

root = Path(__file__).resolve().parent
core = root / "core"
parser = argparse.ArgumentParser()
parser.add_argument("sketch", type=Path)
parser.add_argument("--zig", type=Path)
parser.add_argument("--output", type=Path)
args = parser.parse_args()
source = args.sketch.resolve()
tools = [args.zig, os.environ.get("ROUTERSKETCH_ZIG"), shutil.which("zig")]
zig = next((str(Path(t).resolve()) for t in tools if t and Path(t).is_file()), None)
if not zig:
    parser.error("Pass --zig PATH to Zig 0.13.0")
out = (args.output or root / "bin").resolve()
out.mkdir(parents=True, exist_ok=True)

def build(tmp, name, units):
    flags = ["--target=mips-unknown-elf", "-march=mips32", "-mabi=32", "-msoft-float", "-mno-abicalls",
             "-fno-pic", "-G0", "-Oz", "-ffreestanding", "-fno-builtin", "-fno-stack-protector",
             "-fno-unwind-tables", "-fno-asynchronous-unwind-tables", "-ffunction-sections",
             "-fdata-sections", "-Wall", "-Wextra", "-isystem", str(Path(zig).parent / "lib/include"),
             "-I", str(core), "-I", str(tmp)]
    objects = []
    for i, unit in enumerate(units):
        extra = []
        if unit.suffix in (".cpp", ".ino"):
            extra = ["-x", "c++", "-std=gnu++17", "-fno-rtti", "-fno-exceptions",
                     "-fno-use-cxa-atexit", "-fno-threadsafe-statics"]
            if unit.suffix == ".ino":
                extra += ["-include", "Arduino.h"]
        obj = tmp / f"{name}-{i}.o"
        subprocess.run([zig, "clang", *flags, *extra, "-c", str(unit), "-o", str(obj)], check=True)
        objects.append(str(obj))
    result = tmp / name
    subprocess.run([zig, "ld.lld", "-m", "elf32btsmip", "-T", str(core / "mips.ld"), "-static",
                    "--gc-sections", "-s", "-z", "max-page-size=4096", "--build-id=none",
                    "-e", "_start", "-o", str(result), *objects], check=True)
    return result.read_bytes()

def publish(path, data):
    path.write_bytes(data)
    print(f"{path.name}  {len(data)} B  SHA256 {hashlib.sha256(data).hexdigest()}")

with tempfile.TemporaryDirectory() as folder:
    tmp = Path(folder)
    elf = build(tmp, "sketch", [core / "start.S", core / "runtime.cpp", core / "lan_bcm6338.cpp", core / "Wire.cpp",
                                core / "memory.c", source])
    try:
        image = image_for(elf,source.stem)
    except ValueError as exc:
        parser.error(str(exc))
    publish(out / (source.stem+".rsk"), image)
