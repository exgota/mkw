#!/usr/bin/env python3
# SPDX-License-Identifier: MIT
"""Standalone verifier for RMCP01 byte-for-byte matching and strict source coverage.

Usage:
    python3 scripts/verify_build.py
    python3 scripts/verify_build.py --no-build
    python3 scripts/verify_build.py --report-out build/RMCP01/strict_report.json
"""
import argparse
import hashlib
import json
from pathlib import Path
import subprocess
import sys

ROOT = Path(__file__).resolve().parent.parent
BUILD = Path("build/RMCP01")
EXPECTED = {
    "main.dol": ("build/RMCP01/main.dol", "ac7d72448630ade7655fc8bc5fd7a6543cb53a49"),
    "StaticR.rel": ("build/RMCP01/StaticR/StaticR.rel", "887bcc076781f5b005cc317a6e3cc8fd5f911300"),
}
LINKS = {"main": BUILD / "main.elf", "StaticR": BUILD / "StaticR/StaticR.plf"}
CATEGORIES = [
    ("game", "Game code"),
    ("sdk", "Wii SDK"),
    ("egg", "EGG engine"),
    ("nw4r", "NintendoWare"),
]


def fail(message):
    raise SystemExit(f"ERROR: {message}")


def run(*command):
    return subprocess.check_output(command, cwd=ROOT, text=True)


def sha1_file(path):
    return hashlib.sha1(path.read_bytes()).hexdigest()


def check_hashes():
    for label, (rel_path, expected) in EXPECTED.items():
        target = ROOT / rel_path
        if not target.is_file():
            fail(f"Missing build output: {rel_path}")
        actual = sha1_file(target)
        if actual != expected:
            fail(f"{label} SHA-1 mismatch: expected {expected}, got {actual}")
        print(f"OK  {label}: {actual}")


def check_links(report):
    units = json.loads((ROOT / "objdiff.json").read_text())["units"]
    reported = {unit["name"] for unit in report["units"]}
    if reported != {unit["name"] for unit in units}:
        fail("Incomplete objdiff report")
    remaining = 0
    for module, link_target in LINKS.items():
        lines = run("ninja", "-t", "query", str(link_target)).splitlines()
        inputs = {line.strip() for line in lines if line.endswith(".o")}
        compiled = 0
        original = 0
        for unit in units:
            if not unit["name"].startswith(module + "/"):
                continue
            is_complete = bool(unit["metadata"].get("complete"))
            obj_path = unit.get("base_path" if is_complete else "target_path")
            if obj_path not in inputs:
                fail(f"Link inputs disagree with objdiff for {unit['name']} ({obj_path})")
            inputs.remove(obj_path)
            if is_complete:
                compiled += 1
            else:
                original += 1
        if inputs:
            fail(f"Unaccounted link inputs in {module}: {sorted(inputs)[:3]}")
        print(f"OK  {module}: {compiled} compiled objects, {original} original objects")
        remaining += original
    return remaining


def num(measures, key):
    return int(measures.get(key, 0) or 0)


def print_summary(report):
    cats = {cat["id"]: cat["measures"] for cat in report["categories"]}
    rows = [
        ("Whole game", report["measures"]),
        ("main.dol", cats["dol"]),
        ("StaticR.rel", cats["modules"]),
    ] + [(label, cats[key]) for key, label in CATEGORIES if key in cats]
    print()
    print(f"{'Scope':<15} {'Linked code':>12} {'Strict code':>12} {'Linked data':>12} {'Units done':>14}")
    print("-" * 69)
    for label, m in rows:
        total_code = num(m, "total_code") or 1
        total_data = num(m, "total_data") or 1
        linked_code = num(m, "complete_code") / total_code
        matched_code = num(m, "matched_code") / total_code
        linked_data = num(m, "complete_data") / total_data
        units = f"{num(m, 'complete_units'):,} / {num(m, 'total_units'):,}"
        print(f"{label:<15} {linked_code:>11.2%} {matched_code:>11.2%} {linked_data:>11.2%} {units:>14}")


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--no-build", action="store_true", help="skip configure.py and ninja; verify existing build")
    parser.add_argument("--require-source", action="store_true", help="fail if any original object is still linked")
    parser.add_argument("--report-out", type=Path, help="write strict objdiff JSON report to this path")
    args = parser.parse_args()

    if not args.no_build:
        subprocess.run([sys.executable, "configure.py"], cwd=ROOT, check=True)
        subprocess.run(["ninja", "progress"], cwd=ROOT, check=True)

    check_hashes()

    objdiff_cli = ROOT / "build/tools/objdiff-cli"
    if not objdiff_cli.is_file():
        fail(f"Missing {objdiff_cli.relative_to(ROOT)}; run a build first")

    raw = run(str(objdiff_cli), "report", "generate", "-c", "functionRelocDiffs=all", "-o", "-")
    if args.report_out:
        args.report_out.parent.mkdir(parents=True, exist_ok=True)
        args.report_out.write_text(raw)

    report = json.loads(raw)
    remaining = check_links(report)
    print_summary(report)

    if args.require_source and remaining > 0:
        fail(f"{remaining} original objects are still linked")


if __name__ == "__main__":
    main()
