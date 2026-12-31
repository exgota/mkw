# Contributing

Contributions are welcome, including new function matches, translation unit completions, symbol naming, struct/type cleanup, and documentation improvements.

Read [PROVENANCE.md](PROVENANCE.md) and [LEGAL.md](LEGAL.md) before submitting code.

## Setup

Follow [BUILD.md](BUILD.md) to extract a legal PAL (`RMCP01`) disc image into `orig/RMCP01/`, run `python3 configure.py`, and build with `ninja`.

## Matching workflow

1. Pick an incomplete unit from `configure.py` or inspect functions in [objdiff](https://github.com/encounter/objdiff).
2. Check existing clean-room references before writing from scratch:
   - [Kinoko](https://github.com/vabold/Kinoko) (MIT) for game physics; functions are tagged by original address.
   - [doldecomp/ogws](https://github.com/doldecomp/ogws), [zeldaret/ss](https://github.com/zeldaret/ss), and [SMGCommunity/Petari](https://github.com/SMGCommunity/Petari) (CC0) for `rvl`, `nw4r`, `egg`, and runtime/MSL libraries.
3. Implement matching C/C++ in `src/` or `lib/`, updating `config/RMCP01/symbols.txt` (`main.dol`) or `config/RMCP01/module/symbols.txt` (`StaticR.rel`) as needed.
4. Once every function and data item in a translation unit matches, change its status from `NonMatching` to `Matching` in `configure.py` and rebuild.

### Matching rules

- Do not use inline assembly hacks to force a match, and do not embed original bytes.
- Prefer readable types, structs, and named fields over raw pointer arithmetic where it still compiles to identical assembly.
- Keep formatting consistent with `.clang-format` and `.editorconfig`.
- Credit [Kinoko](https://github.com/vabold/Kinoko) in the file header if adapting a substantial block closely.

## Verification

Before opening a pull request or merging a change, run:

```sh
python3 scripts/verify_build.py
```

A valid change must:

- Produce byte-identical `main.dol` and `StaticR.rel` matching `config/RMCP01/build.sha1`.
- Link every `Matching` unit from compiled source (verified against `ninja -t query` and `objdiff.json`).
- Not regress any previously matched function under strict relocation diffing (`functionRelocDiffs=all`).
- Not track any disc image, game binary, build artifact, or asset file (also enforced by CI in `.github/workflows/checks.yml`).

## AI-assisted contributions

AI-assisted matches are accepted under the same rules as human contributions: clean-room provenance only (see [PROVENANCE.md](PROVENANCE.md)), readable code, and full byte-for-byte verification.
