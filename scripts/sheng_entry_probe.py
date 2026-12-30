"""Wrap the first sheng display probe with a timed ARM64 entry point."""

import gzip
import hashlib
import struct
from pathlib import Path


ROOT = Path(__file__).resolve().parents[1] / "output" / "sheng-test"
SOURCE_SHA = "f63c452ad06cc58ac685b033ca22fec5a38bd32e3ce68ff7dd9703b6215ac4f5"


def build(raw: bytes) -> bytes:
    # Only the verified ramdisk-free, unsigned v4 test build is supported.
    if hashlib.sha256(raw).hexdigest() != SOURCE_SHA:
        raise ValueError("Expected the original sheng display probe")
    size = struct.unpack_from("<I", raw, 8)[0]
    payload = gzip.decompress(raw[4096:4096 + size])
    # Preserve Image header fields. Use only BootShim scratch registers.
    prefix = struct.pack("<II", 0x14000010, 0xD503201F) + payload[8:64]
    prefix += struct.pack(
        "<12I",
        0xD53BE002,  # mrs x2, cntfrq_el0
        0xD2800183,  # mov x3, #12
        0x9B037C42,  # mul x2, x2, x3
        0xD2C00085,  # mov x5, #1 << 34 (iteration limit)
        0xD53BE043,  # mrs x3, cntvct_el0
        0xD53BE044,  # loop: mrs x4, cntvct_el0
        0xCB030084,  # sub x4, x4, x3
        0xEB02009F,  # cmp x4, x2
        0x54000082,  # b.hs original
        0xF10004A5,  # subs x5, x5, #1
        0x54FFFF61,  # b.ne loop
        0xD503201F,  # nop; fall through to original BootShim
    )
    kernel = gzip.compress(prefix + payload, mtime=0)
    header = bytearray(raw[:4096])
    struct.pack_into("<I", header, 8, len(kernel))
    return bytes(header) + kernel + bytes(-len(kernel) % 4096)


if __name__ == "__main__":
    target = ROOT / "sheng-entry-12s.img"
    image = build((ROOT / "sheng-display-probe.img").read_bytes())
    target.write_bytes(image)
    if target.read_bytes() != image:
        raise OSError("Entry probe readback mismatch")
    print(target, hashlib.sha256(image).hexdigest())
