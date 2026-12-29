"""Wrap a linked Studio sketch. Used by the standalone builder and Arduino IDE."""
from pathlib import Path
import struct
import sys
import zlib

def image_for(elf, stem):
    name = stem.encode("ascii")
    if not 1 <= len(name) <= 31 or any(c < 32 or c > 126 for c in name):
        raise ValueError("Sketch name must have 1..31 printable ASCII characters")
    image = struct.pack(">8sII32s", b"RSK-D3\0\1", len(elf), zlib.crc32(elf), name) + elf
    if len(image) > 32768:
        raise ValueError("Sketch exceeds the D3 limit of 32 KiB")
    return image

if __name__ == "__main__":
    elf, dest, name = sys.argv[1:]
    Path(dest).write_bytes(image_for(Path(elf).read_bytes(), Path(name).stem))
