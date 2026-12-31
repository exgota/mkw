#!/usr/bin/env python3
"""Extract non-code data blobs from the user's own main.dol into C array initializers.

The output lands in the (gitignored) build directory, so no retail bytes are committed.

    extract_blobs.py DOL OUTDIR
"""

import struct
import sys
from pathlib import Path

# file name: (virtual address, size)
BLOBS = {
    "DvdErrorFont.inc": (0x802586A0, 0x181C8),  # RFNT font of the disc error screen
    "rvlAxDspSlave.inc": (0x8027F820, 0x2000),  # AX DSP microcode
}


def read(dol: bytes, address: int, size: int) -> bytes:
    # DOL header: 18 section file offsets, then 18 load addresses, then 18 sizes.
    header = struct.unpack_from(">54I", dol)
    for offset, start, length in zip(header[:18], header[18:36], header[36:]):
        if start <= address and address + size <= start + length:
            begin = offset + address - start
            data = dol[begin : begin + size]
            if len(data) == size:
                return data
    sys.exit(f"extract_blobs: 0x{address:08X}+0x{size:X} is not in the DOL")


def main() -> None:
    dol = Path(sys.argv[1]).read_bytes()
    out = Path(sys.argv[2])
    out.mkdir(parents=True, exist_ok=True)
    for name, (address, size) in BLOBS.items():
        data = read(dol, address, size)
        lines = (
            "".join(f"0x{byte:02X}," for byte in data[i : i + 16])
            for i in range(0, size, 16)
        )
        (out / name).write_text("\n".join(lines) + "\n", newline="\n")


if __name__ == "__main__":
    main()
