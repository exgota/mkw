# Provenance

This document records where the code and metadata in this repository come from, what sources are allowed, and what is excluded. Every decompiled translation unit is checked byte for byte against the retail PAL `RMCP01` binaries (`main.dol` and `StaticR.rel`) built with Metrowerks CodeWarrior compilers (`Wii/0x4201_127` and `GC/3.0a5.2`).

The game code was most likely built with CodeWarrior build 127, and no public copy of that build is known. The libraries in it may come from other builds. The compiler called `Wii/0x4201_127` here is the public build 142 with a five-byte community patch that makes it behave like build 127. Every object of that compiler is built with a local copy that has one more changed byte. [BUILD.md](BUILD.md) says what the byte does and why.

## Allowed sources

- Analysis of the retail PAL *Mario Kart Wii* (`RMCP01`) executables from a legally obtained disc: disassembly, control-flow and data-table analysis, strings, and runtime observation.
- Upstream [doldecomp/mkw](https://github.com/doldecomp/mkw) (CC0 1.0) and merged public community forks and pull requests:
  - [MaxMcKelvey/mkw](https://github.com/MaxMcKelvey/mkw)
  - [Ratamacue9112/mkw](https://github.com/Ratamacue9112/mkw)
  - [EricOhebshalom/mkw](https://github.com/EricOhebshalom/mkw)
  - [irisz64/mkw](https://github.com/irisz64/mkw)
  - [rasanaruto-lgtm/mkw-contrib](https://github.com/rasanaruto-lgtm/mkw-contrib)
  - [rrailgun/mkw](https://github.com/rrailgun/mkw)
- Public clean-room Wii library decompilations (all CC0 1.0):
  - [doldecomp/ogws](https://github.com/doldecomp/ogws) (NintendoWare, EGG, RVL SDK)
  - [zeldaret/ss](https://github.com/zeldaret/ss) (NintendoWare, EGG, runtime/MSL)
  - [SMGCommunity/Petari](https://github.com/SMGCommunity/Petari) (RVL SDK, runtime/MSL)
  - [doldecomp/brawl](https://github.com/doldecomp/brawl) (RVL SDK)
  - [xbret/xenoblade](https://github.com/xbret/xenoblade) (runtime/MSL, MetroTRK)
- Published source code of libraries that the game links:
  - [bluedroid](https://android.googlesource.com/platform/external/bluetooth/bluedroid) by Broadcom Corporation, with changes by muff1n1634 (Apache 2.0; Bluetooth stack in `lib/rvl/bte/`)
  - [fdlibm](https://www.netlib.org/fdlibm/) by Sun Microsystems (permissive Sun notice; math functions in `lib/MSL_xeno/`)
  - GameSpy SDK by GameSpy Industries and IGN Entertainment (BSD 3-Clause; `lib/gamespy/`)
- Publicly licensed community reverse-engineering references (MIT):
  - [Kinoko](https://github.com/vabold/Kinoko) by vabold (physics, collision, rails and checkpoints)
  - [Pulsar](https://github.com/MelgMKW/Pulsar) by MelgMKW and [mkw-sp](https://github.com/mkw-sp/mkw-sp) by Pablo Stebler (symbol names and class layouts)
  - Function names in the `Class_method` form mostly come from Pulsar's published symbol map, matched by address and size and adapted to this repository's style. Names that would clash end in the function's address.
  - [OpenPayload](https://github.com/CLF78/OpenPayload) by CLF78 (names in `src/net/NetManager.hpp`)
  - [Kamek](https://github.com/Treeki/Kamek) by Ash Wolf and contributors (member function holder types)
- [mkw-structures](https://github.com/SeekyCt/mkw-structures) by Seeky and contributors, free to use with credit (names and field layouts for network packets)
- Debugging information shipped inside retail games (such as symbol maps or assertion strings left in retail binaries).

Comments also cite these sources for hardware registers, file formats, names and macros. Most of the citations came with ogws and ss:

- Documentation: [YAGCD](https://www.gc-forever.com/yagcd/), [WiiBrew](https://wiibrew.org/), the [Custom Mario Kart Wiiki](https://wiki.tockdom.com/) and published patents.
- Other projects: [Dolphin](https://github.com/dolphin-emu/dolphin), [BrawlCrate](https://github.com/soopercool101/BrawlCrate), [libogc](https://github.com/devkitPro/libogc), [WiiCore](https://github.com/riidefi/WiiCore) and [DarkRTA/rb3](https://github.com/DarkRTA/rb3). Being cited here does not make them allowed sources for code.

When code is adapted from an MIT-licensed reference such as Kinoko, name the source in a comment at the top of the file. The license texts are in [THIRD_PARTY_LICENSES.md](THIRD_PARTY_LICENSES.md).

## Prohibited sources

Contributions must not contain or copy code, headers, comments, symbol names, or data from:

- Leaked Nintendo source code or proprietary Revolution/GameCube SDK distributions.
- Leaked linker maps, DWARF/PDB debug files, or symbol databases derived from leaks.
- Unreleased or internal Nintendo builds.
- Original game binaries, disc images, or copyrighted game assets.

## AI-assisted decompilation

AI coding agents are used in this repository alongside human review to write and match C/C++ functions from retail disassembly and the allowed sources listed above.

AI-generated code is held to the same rules as human-written code:

- Every match must compile with the CodeWarrior toolchain described above and pass byte-for-byte verification (`ninja` and strict `objdiff-cli` checks) with no regressions to previously matched functions.
- Inline assembly hacks and raw embedded binary blobs are not accepted to force a match.
- Code must not reproduce leaked SDK headers or proprietary source.

## Release snapshots

Each release puts the development work since the last one into a single commit. That commit names the publisher, not every contributor or tool. The source credits and license notices above apply to every snapshot.

## Licensing

- Decompiled C/C++ source and configuration files are released under [CC0 1.0](LICENSE), matching upstream `doldecomp/mkw`, except the parts from third-party projects. Those stay under their own license: see [THIRD_PARTY_LICENSES.md](THIRD_PARTY_LICENSES.md).
- Tooling and scripts in `scripts/` and `workspace/` are licensed under [MIT](workspace/LICENSE).
