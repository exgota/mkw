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

`main.dol` is 100% matched and linked from source. `StaticR.rel` is 99.94% matched, with [4 functions left](docs/THE_LAST_4.md). Both executables rebuild byte for byte using a [reconstructed CodeWarrior build 127](BUILD.md). AI coding agents wrote much of the code alongside human review; every match passes the same byte-for-byte check.

This repository contains no game assets, binaries, or PC port. You need a legally obtained PAL disc image to build.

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

## Building

Requires Python 3, [Ninja](https://ninja-build.org), a PAL (`RMCP01`) disc image, and Rosetta 2 on Apple silicon Macs. See [BUILD.md](BUILD.md) for `objdiff`, compiler details, and verification (`scripts/verify_build.py`).

```sh
git clone https://github.com/exgota/mkw.git
cd mkw
cp /path/to/RMCP01.iso orig/RMCP01/
python3 configure.py
ninja
```

- `main.dol` `sha1: ac7d72448630ade7655fc8bc5fd7a6543cb53a49`
- `StaticR.rel` `sha1: 887bcc076781f5b005cc317a6e3cc8fd5f911300`

## Docs & Credits

[Build guide](BUILD.md) · [Codebase guide](docs/README.md) · [The last 4 functions](docs/THE_LAST_4.md) · [Contributing](CONTRIBUTING.md) · [Provenance](PROVENANCE.md) · [Legal](LEGAL.md)

Built on [doldecomp/mkw](https://github.com/doldecomp/mkw), [Kinoko](https://github.com/vabold/Kinoko), [Pulsar](https://github.com/MelgMKW/Pulsar), [mkw-sp](https://github.com/mkw-sp/mkw-sp), [mkw-structures](https://github.com/SeekyCt/mkw-structures), Wii library decomps ([ogws](https://github.com/doldecomp/ogws), [ss](https://github.com/zeldaret/ss), [Petari](https://github.com/SMGCommunity/Petari), [brawl](https://github.com/doldecomp/brawl), [xenoblade](https://github.com/xbret/xenoblade)), and community forks ([MaxMcKelvey](https://github.com/MaxMcKelvey/mkw), [Ratamacue9112](https://github.com/Ratamacue9112/mkw), [EricOhebshalom](https://github.com/EricOhebshalom/mkw), [irisz64](https://github.com/irisz64/mkw), [rasanaruto-lgtm](https://github.com/rasanaruto-lgtm/mkw-contrib), [rrailgun](https://github.com/rrailgun/mkw)). Decompiled source is [CC0 1.0](LICENSE) (third-party notices in [THIRD_PARTY_LICENSES.md](THIRD_PARTY_LICENSES.md)); scripts are [MIT](workspace/LICENSE).
