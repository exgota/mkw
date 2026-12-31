#!/usr/bin/env python3
# SPDX-License-Identifier: MIT
"""Verify the local RMCP01 build and measure which objects actually link."""
import argparse
import fcntl
import hashlib
import json
import os
from pathlib import Path
import struct
import subprocess
import sys

ROOT = Path(__file__).resolve().parent
REPOSITORY = ROOT / "mkw"
STATE = ROOT / ".local"
BUILD = Path("build/RMCP01")
BASELINE = STATE / "baseline.json"
BASELINE_SHA256 = "308c85bfb80935c9de60f004ca1cfc5f4defca5581a68378b71300c1a93cbec9"
FILES = {
    "sys/main.dol": ("main.dol", "ac7d72448630ade7655fc8bc5fd7a6543cb53a49"),
    "files/rel/StaticR.rel": ("StaticR/StaticR.rel", "887bcc076781f5b005cc317a6e3cc8fd5f911300"),
}
# The only accepted change of total_code: zero filler between the functions of lib/rfl,
# which objdiff counted as code while that library had no source files.
FILLER_MODULE, FILLER_START, FILLER_END = "main", 0x800BBB80, 0x800CC050
# 117 reviewed entries in the text section of StaticR. Each is the unreachable `blr` that the compiler
# leaves after a tail call. The splitting tool had listed it as a function of its own.
RETURN_MODULE, BLR = "StaticR", bytes.fromhex("4e800020")
REVIEWED_RETURNS = frozenset((
    0x05465C, 0x0548AC, 0x054C04, 0x054C3C, 0x070080, 0x08E1B0, 0x08E1C8, 0x08E1E0, 0x08E204,
    0x08E21C, 0x08F150, 0x09E37C, 0x152748, 0x1555E0, 0x15586C, 0x16D718, 0x16D73C, 0x17CFF0,
    0x17D018, 0x17D038, 0x17D250, 0x17D3CC, 0x18553C, 0x187C70, 0x18F064, 0x192D80, 0x192EB4,
    0x1962EC, 0x19812C, 0x19B764, 0x19B7A4, 0x1E2098, 0x1E20B8, 0x1E20D8, 0x1E9B04, 0x1EA068,
    0x1EB924, 0x1EBA78, 0x1EC9F0, 0x1EDF00, 0x1F039C, 0x1F0FDC, 0x1F4DB4, 0x1F878C, 0x1F87F4,
    0x1FC4B0, 0x20526C, 0x2056E0, 0x210148, 0x21702C, 0x217168, 0x219708, 0x21B600, 0x2282AC,
    0x2283B8, 0x2295B4, 0x2295E4, 0x22B52C, 0x233118, 0x2779CC, 0x27C6A4, 0x27D46C, 0x2C3B6C,
    0x352EE4, 0x352F0C, 0x352FCC, 0x352FF4, 0x3532A8, 0x353570, 0x3550F0, 0x3551C8, 0x3551FC,
    0x355B80, 0x358624, 0x358684, 0x358704, 0x358C80, 0x3612E0, 0x3649D8, 0x367050, 0x37C1E8,
    # These follow a jump through the count register (`bctr`).
    0x0787A0, 0x08DCC8, 0x091298, 0x09167C, 0x0980B0, 0x09F148, 0x0B7D50, 0x0C25D8, 0x0C264C,
    0x0C2D7C, 0x0C2DA0, 0x0DED80, 0x0E1D7C, 0x1702A4, 0x17D064, 0x17D090, 0x17D0BC, 0x17D0E8,
    0x17D114, 0x17D140, 0x17D490, 0x19A840, 0x1E6710, 0x1F8DF4, 0x1FDDD0, 0x2043B4, 0x204418,
    0x206400, 0x206B8C, 0x20DF78, 0x21E870, 0x23D348, 0x3206C8, 0x354338, 0x356AE0, 0x3692E0,
))
LINKS = {"main": "main.elf", "StaticR": "StaticR/StaticR.plf"}


def require(condition, message):
    if not condition:
        raise SystemExit(message)


def run(*command):
    return subprocess.check_output(command, cwd=REPOSITORY, text=True)


def function_locations(report, *, linked=False):
    # A renamed function or a new unit boundary is not a new match.
    return {
        (unit["metadata"]["module_name"], int(function["metadata"]["virtual_address"]),
         int(function["size"]))
        for unit in report["units"]
        for function in unit.get("functions", [])
        if (unit["metadata"].get("complete") if linked else function.get("fuzzy_match_percent") == 100)
    }


def original_bytes(address, size):
    data = (REPOSITORY / "orig/RMCP01/sys/main.dol").read_bytes()
    header = struct.unpack(">54I", data[:216])
    for offset, start, length in zip(header[:18], header[18:36], header[36:]):
        if start <= address and address + size <= start + length:
            return data[offset + address - start:offset + address - start + size]
    raise SystemExit(f"{address:#x} is not in main.dol")


def is_return(address):
    """Whether the original StaticR has a `blr` at this address of its text section."""
    data = (REPOSITORY / "orig/RMCP01/files/rel/StaticR.rel").read_bytes()
    sections = struct.unpack_from(">I", data, 0x10)[0]
    text = struct.unpack_from(">I", data, sections + 8)[0] & ~1
    return data[text + address:text + address + 4] == BLR


def rejoined_returns(lost, before, after):
    """Find the reviewed returns that `after` lists as the end of the function directly before them."""
    def functions(report):
        return {
            int(function["metadata"]["virtual_address"]): int(function["size"])
            for unit in report["units"] if unit["metadata"]["module_name"] == RETURN_MODULE
            for function in unit.get("functions", [])
        }
    old, new = functions(before), functions(after)
    previous = {start + size: start for start, size in old.items() if size > 4}
    return {
        (module, address, size) for module, address, size in lost
        if module == RETURN_MODULE and size == 4 and address in REVIEWED_RETURNS
        and address in previous and address not in new
        and new.get(previous[address]) == old[previous[address]] + 4
        and is_return(address)
    }


def dropped_filler(before, after):
    """Count the filler bytes that `after` no longer lists as code. Every byte must be zero in the original."""
    def filler(report):
        return {
            (int(function["metadata"]["virtual_address"]), int(function["size"]))
            for unit in report["units"] if unit["metadata"]["module_name"] == FILLER_MODULE
            for function in unit.get("functions", [])
            if function["name"].startswith("pad_")
            and FILLER_START <= int(function["metadata"]["virtual_address"]) < FILLER_END
        }
    dropped = filler(before) - filler(after)
    for address, size in dropped:
        require(not any(original_bytes(address, size)), f"Dropped code at {address:#x} is not filler")
    return sum(size for _, size in dropped)


def check_links(report):
    units = json.loads((REPOSITORY / "objdiff.json").read_text())["units"]
    reported = {unit["name"] for unit in report["units"]}
    require(reported == {unit["name"] for unit in units}, "Incomplete objdiff report")
    original_count = 0
    for module, link in LINKS.items():
        lines = run("ninja", "-t", "query", BUILD / link).splitlines()
        inputs = {line.strip() for line in lines if line.endswith(".o")}
        source_count = 0
        fallback_count = 0
        for unit in units:
            if not unit["name"].startswith(module + "/"):
                continue
            source = bool(unit["metadata"].get("complete"))
            path = unit.get("base_path" if source else "target_path")
            require(path in inputs, f"Link disagrees with objdiff for {unit['name']}")
            inputs.remove(path)
            if source:
                source_count += 1
            else:
                fallback_count += 1
        require(not inputs, f"Unaccounted link inputs in {module}: {sorted(inputs)[:3]}")
        print(f"{module}: {source_count} compiled objects, {fallback_count} original objects")
        original_count += fallback_count
    return original_count


def compare(before, after, label):
    old, new = before["measures"], after["measures"]
    previous = function_locations(before)
    current = function_locations(after)
    require(len(current) == new["matched_functions"], "Inconsistent function count")
    lost = previous - current
    added = current - previous
    print(f"All relocations: {len(current)}/{new['total_functions']} functions "
          f"(+{len(added)}, -{len(lost)} vs {label})")
    rejoined = rejoined_returns(lost, before, after)
    lost -= rejoined
    if rejoined:
        print(f"Rejoined with the function before: {len(rejoined)} reviewed return instructions")
    if lost:
        for module, address, size in sorted(lost)[:10]:
            print(f"Lost match in {module} at {address:#x} ({size} bytes)")
        raise SystemExit("Previously matched functions regressed")
    linked = function_locations(after, linked=True)
    require(sum(size for _, _, size in linked) == int(new["complete_code"]),
            "Linked function sizes disagree with source coverage")
    reverted = function_locations(before, linked=True) - linked
    require(not reverted, f"{len(reverted)} previously linked functions lost source coverage")
    filler = dropped_filler(before, after)
    if filler:
        print(f"No longer counted as code: {filler} bytes of zero filler")
    for key, expected in (("total_code", int(old["total_code"]) - filler), ("total_data", int(old["total_data"]))):
        require(int(new[key]) == expected, f"{key} changed, review coverage before accepting")
    for key in ("matched_code", "matched_data", "complete_code", "complete_data"):
        require(int(new[key]) >= int(old[key]), f"Regression in {key}")
    return sum(int(new[key]) - int(old[key]) for key in ("complete_code", "complete_data"))


def verify(options):
    baseline = BASELINE.read_bytes()
    require(hashlib.sha256(baseline).hexdigest() == BASELINE_SHA256, "Baseline changed")
    originals = {}
    for name, (output, digest) in FILES.items():
        path = Path("orig/RMCP01") / name
        data = (REPOSITORY / path).read_bytes()
        require(hashlib.sha1(data).hexdigest() == digest, f"Unexpected input: {name}")
        require(not run("git", "ls-files", "--", path), f"Tracked input: {name}")
        originals[output] = data

    os.environ["RAYON_NUM_THREADS"] = "3"
    with (STATE / "verify.log").open("w") as log:
        for command in ([sys.executable, "configure.py"], ["ninja", "-j3", "progress"]):
            subprocess.run(command, cwd=REPOSITORY, stdout=log, stderr=subprocess.STDOUT, check=True)
    for output, data in originals.items():
        require((REPOSITORY / BUILD / output).read_bytes() == data, f"Mismatch: {output}")
        print(f"{output} matches the original byte for byte")

    standard = json.loads((REPOSITORY / BUILD / "report.json").read_text())["measures"]
    print(f"Default objdiff: {standard['matched_functions']}/{standard['total_functions']} functions")
    raw = run("build/tools/objdiff-cli", "report", "generate",
              "-c", "functionRelocDiffs=all", "-o", "-")
    report = json.loads(raw)
    remaining = check_links(report)
    gain = compare(json.loads(baseline), report, "8b9b5ee")
    if options.against:
        gain = compare(json.loads(options.against.read_text()), report, options.against.name)
    measures = report["measures"]
    print(f"Linked from source: {measures['complete_code_percent']:.2f}% code, "
          f"{measures['complete_data_percent']:.2f}% data (+{gain} bytes)")
    temporary = STATE / "current.tmp"
    temporary.write_text(raw)
    temporary.replace(STATE / "current.json")
    if options.require_gain:
        require(gain > 0, "No increase in linked source bytes")
    if options.require_source:
        require(remaining == 0, f"Source-only check failed: {remaining} original objects still linked")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--require-source", action="store_true",
                        help="also reject any original object on the link lines")
    parser.add_argument("--against", type=Path, help="also check against a saved strict report")
    parser.add_argument("--require-gain", action="store_true",
                        help="require more linked source bytes than the comparison report")
    arguments = parser.parse_args()
    with (STATE / "verify.lock").open("a") as lock:
        fcntl.flock(lock, fcntl.LOCK_EX)
        try:
            verify(arguments)
        except subprocess.CalledProcessError as error:
            raise SystemExit(f"{error} (build output in {STATE / 'verify.log'})")
