# Mario Kart Wii

[![Checks][checks-badge]][checks]
![Version][version-badge]
[![Upstream][upstream-badge]][upstream]
[![License][license-badge]][license]

[checks]: https://github.com/exgota/mkw/actions/workflows/checks.yml
[checks-badge]: https://github.com/exgota/mkw/actions/workflows/checks.yml/badge.svg
[version-badge]: https://img.shields.io/badge/version-PAL%20(RMCP01)-2f81f7
[upstream]: https://github.com/doldecomp/mkw
[upstream-badge]: https://img.shields.io/badge/upstream-doldecomp%2Fmkw-57606a
[license]: LICENSE
[license-badge]: https://img.shields.io/badge/license-CC0--1.0-57606a

A matching C/C++ decompilation of *Mario Kart Wii* (`RMCP01`, PAL), forked from [doldecomp/mkw](https://github.com/doldecomp/mkw).

[Build guide](BUILD.md) · [Codebase guide](docs/README.md) · [Contributing](CONTRIBUTING.md) · [Provenance](PROVENANCE.md) · [Legal](LEGAL.md)

> [!IMPORTANT]
> This repository does **not** contain any game assets or a disassembly of the game. A legal copy of the game is required to build.
>
> It compiles back into binaries identical to the original Wii release and does not produce a PC port. See [LEGAL.md](LEGAL.md) and [PROVENANCE.md](PROVENANCE.md).

Development happens privately. This repository keeps the upstream history and publishes each release as a single snapshot.

## Supported Versions

The build verifies both executables against the original PAL release (`RMCP01`):

| Artifact | SHA-1 |
| --- | --- |
| `main.dol` | `ac7d72448630ade7655fc8bc5fd7a6543cb53a49` |
| `StaticR.rel` | `887bcc076781f5b005cc317a6e3cc8fd5f911300` |

## Progress

<img src="docs/progress-7ae8bf1107a708d7.svg" alt="Decompilation progress map">

<!-- progress:start -->
| | Built from source | Matched | Files done |
|---|---:|---:|---:|
| **Whole game** | 99.66% | 99.96% | 1,664 / 1,732 |
| `main.dol` | 100.00% | 100.00% | 993 / 1,010 |
| `StaticR.rel` | 99.45% | 99.94% | 671 / 722 |
| Game code | 99.45% | 99.94% | 683 / 685 |
| Wii SDK | 100.00% | 100.00% | 540 / 540 |
| EGG engine | 100.00% | 100.00% | 180 / 180 |
| NintendoWare | 100.00% | 100.00% | 261 / 261 |
<!-- progress:end -->

**Built from source** tracks translation units linked directly from C/C++ (`Matching`). **Matched** is the share of code whose compiled instructions match the original, measured by [objdiff](https://github.com/encounter/objdiff) with its default settings, the same measure [decomp.dev](https://decomp.dev) shows. The original compiler (CodeWarrior build 127) is not public, so the game code is built with a [documented reconstruction](BUILD.md) of it.

## Building

### Dependencies

- Python 3
- [Ninja](https://ninja-build.org) (`brew install ninja` on macOS, `pip install ninja` or your system package manager on Windows and Linux)
- On Apple silicon Macs, Rosetta 2 (`softwareupdate --install-rosetta`), because the macOS build of `wibo` is an Intel program
- A PAL (`RMCP01`) disc image (ISO, RVZ, WBFS, WIA, CISO, NFS, GCZ, or TGC)

`configure.py` downloads [decomp-toolkit](https://github.com/encounter/decomp-toolkit), the Metrowerks CodeWarrior compilers (`Wii/0x4201_127` and `GC/3.0a5.2`), [objdiff](https://github.com/encounter/objdiff), and [wibo](https://github.com/decompals/wibo) automatically. On macOS and Linux, `wibo` runs the compilers without Wine. On Windows, native tooling is recommended over WSL so `objdiff` receives file-change notifications.

### Build Steps

```sh
git clone https://github.com/exgota/mkw.git mkw
cd mkw
cp /path/to/RMCP01.iso orig/RMCP01/
python3 configure.py
ninja
```

The first build extracts the required binaries into `orig/RMCP01/` (the disc image can be deleted afterward) and checks the built `main.dol` and `StaticR.rel` against `config/RMCP01/build.sha1`. To verify hashes, link inputs, and strict matching coverage in one step, run `python3 scripts/verify_build.py`.

## Diffing and Contributing

After the initial build succeeds, open the repository in [objdiff](https://github.com/encounter/objdiff). It loads `objdiff.json` automatically and rebuilds changed files on save.

See [BUILD.md](BUILD.md) for matching instructions and reference libraries, [docs/README.md](docs/README.md) for the codebase map, and [CONTRIBUTING.md](CONTRIBUTING.md) for contribution rules. AI coding agents are used alongside human review; every match must satisfy the same clean-room rules in [PROVENANCE.md](PROVENANCE.md) and pass byte-for-byte verification.

## Project Structure

| Path | Contents |
| --- | --- |
| `src/` | Game code (`kart`, `race`, `item`, `field`, `enemy`, `ui`, `net`, `audio`, `system`, and more) |
| `include/` | Shared headers |
| `lib/` | Engine and system libraries (`rvl`, `nw4r`, `nw4hbm`, `egg`, `dwc`, `gamespy`, `rfl`, `MSL`, `MetroTRK`, `runtime`) |
| `config/RMCP01/` | Split boundaries, symbol maps, and target SHA-1 hashes |
| `docs/` | Codebase guide and progress treemap |
| `tools/` | Build configuration and `dtk` project scripts |
| `scripts/` | Standalone build verifier (`verify_build.py`) and progress map generator (`draw_progress.py`) |
| `workspace/` | Batch regression harness and work queue scripts |

## Credits

- [doldecomp/mkw](https://github.com/doldecomp/mkw) and its contributors for the upstream project, build setup, and foundational matches.
- [Kinoko](https://github.com/vabold/Kinoko) by vabold (MIT) for kart physics, collision, rails and checkpoints.
- [Pulsar](https://github.com/MelgMKW/Pulsar) by MelgMKW and [mkw-sp](https://github.com/mkw-sp/mkw-sp) by Pablo Stebler (MIT) for symbol names and class layouts.
- [mkw-structures](https://github.com/SeekyCt/mkw-structures) by Seeky and contributors for network packet names and layouts.
- Wii library decompilations (CC0): [doldecomp/ogws](https://github.com/doldecomp/ogws), [zeldaret/ss](https://github.com/zeldaret/ss), [SMGCommunity/Petari](https://github.com/SMGCommunity/Petari), [doldecomp/brawl](https://github.com/doldecomp/brawl), and [xbret/xenoblade](https://github.com/xbret/xenoblade).
- Community forks and pull requests merged into this tree: [MaxMcKelvey](https://github.com/MaxMcKelvey/mkw), [Ratamacue9112](https://github.com/Ratamacue9112/mkw), [EricOhebshalom](https://github.com/EricOhebshalom/mkw), [irisz64](https://github.com/irisz64/mkw), [rasanaruto-lgtm](https://github.com/rasanaruto-lgtm/mkw-contrib), and [rrailgun](https://github.com/rrailgun/mkw).

## License

Decompiled source code is released under [CC0 1.0](LICENSE), matching upstream, except the parts from third-party projects, which keep their own license: see [THIRD_PARTY_LICENSES.md](THIRD_PARTY_LICENSES.md). Scripts in `workspace/` and `scripts/` are licensed under [MIT](workspace/LICENSE). Nintendo owns *Mario Kart Wii*; no original game files are included in this repository.
