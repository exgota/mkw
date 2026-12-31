# Legal Notice and Project Scope

This file explains what this repository contains, what it excludes, and the scope of the project. It describes project policy and is not legal advice.

## Scope

This repository is an independent research and software preservation project. Contributors analyze the retail PAL *Mario Kart Wii* (`RMCP01`) executables and write new C and C++ source code that reproduces the original compiled binaries byte for byte.

The repository builds matching Wii executables only. It does not distribute a PC port, an emulator, or playable game files.

## Affiliation and trademarks

This project is not affiliated with, endorsed by, sponsored by, or approved by Nintendo. *Mario Kart Wii*, *Wii*, and related names and marks are trademarks of Nintendo and are used here only to identify the software being studied.

## What this repository does not contain

This repository does not store or distribute:

- Any *Mario Kart Wii* disc image or extracted retail executables (`main.dol`, `StaticR.rel`).
- Original game assets (courses, models, textures, audio, text, or archives).
- Proprietary Nintendo SDK files, headers, or Metrowerks CodeWarrior binaries.
- Leaked source code, leaked symbol maps, or internal Nintendo documents.

The list above describes the current files. The git history inherited from [doldecomp/mkw](https://github.com/doldecomp/mkw) is an exception: commits from April 2021 to October 2022 contain two files copied from the retail `StaticR.rel`, `dol_rel.bin` and `rel_abs.bin`. They hold its relocation tables, which are about 19% of that file. A third file, `rel_header.bin`, holds its 76-byte header and stayed until May 2025. None of them contain game code or assets. They are gone from the current files but remain in the history.

`.gitignore` excludes `orig/` and `build/`, and CI ([checks.yml](.github/workflows/checks.yml)) checks every push to block tracked disc images, executables, object files, and Wii asset formats while ensuring `orig/` contains only `orig/RMCP01/.gitkeep`.

To build or verify the repository, you must provide your own legally obtained PAL copy of *Mario Kart Wii*.
