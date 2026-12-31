"""Derive the reconstructed MWCC copies from the pinned Wii compiler. BUILD.md says what each one is for."""

import hashlib
import sys
from pathlib import Path
from tempfile import NamedTemporaryFile

STOCK_SHA256 = "7ee33f30a49ae310a87ea6381e77d8f647b0d36a8a260991fdfac92138166ef8"

# Build 142 normally drops stores overwritten later. Always take its
# existing keep-store branch immediately after _is_store_overwritten.
KEEP_STORES = {0x1B4E0C: b"\xEB"}
# Fold an index into psq_l and psq_st from 0 to 0x7FFF instead of -0x800 to 0x7FF.
PAIRED_SINGLE_RANGE = {0x1A3CFC: b"\x7F", 0x25C465: bytes(3), 0x25C470: b"\x7F"}
# Copy structs with their own alignment, not the one raised by legacy_struct_alignment.
COPY_ALIGNMENT = {0xF4076: b"\x90" * 6, 0x122A75: b"\xEB", 0x1253FA: b"\xEB"}

VARIANTS = {
    "mwcc_keep_stores": (
        "e612c415e686633f30bfd1fabf3568b2d40a861e09b8fe90a2daa1017105fd75",
        (KEEP_STORES,),
    ),
    "mwcc_paired_single_range": ("b0015d9d5217178e9a0ff27289464a1f6d6aca5175bb0f336186be54c10ddb0d", (KEEP_STORES, PAIRED_SINGLE_RANGE)),
    "mwcc_copy_alignment": ("eb315e00cae3271d0220c354df49b5b13e812272e89d8979e54dd898f8d6c603", (KEEP_STORES, COPY_ALIGNMENT)),
}


def prepare(source: Path, destination: Path) -> None:
    if source.resolve() == destination.resolve():
        raise SystemExit("Refusing to overwrite the stock compiler")
    compiler = source / "mwcceppc.exe"
    data = bytearray(compiler.read_bytes())
    if hashlib.sha256(data).hexdigest() != STOCK_SHA256:
        raise SystemExit(f"Unsupported compiler at {compiler}. Use compiler bundle 20251118.")

    expected, patches = VARIANTS[destination.name]
    for patch in patches:
        for offset, content in patch.items():
            data[offset : offset + len(content)] = content
    if hashlib.sha256(data).hexdigest() != expected:
        raise SystemExit(f"Unexpected compiler output for {destination.name}")

    destination.mkdir(parents=True, exist_ok=True)
    for name, content in (("lmgr8c.dll", (source / "lmgr8c.dll").read_bytes()),
                          ("mwcceppc.exe", data)):
        with NamedTemporaryFile(dir=destination, delete=False) as output:
            output.write(content)
        path = Path(output.name)
        path.chmod((source / name).stat().st_mode & 0o777)
        path.replace(destination / name)


if __name__ == "__main__":
    prepare(Path(sys.argv[1]), Path(sys.argv[2]))
