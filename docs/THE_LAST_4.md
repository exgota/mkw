# The Last 4 Functions

Out of 26,184 functions in *Mario Kart Wii* (PAL, `RMCP01`), 26,180 match the retail binaries under `objdiff`'s default settings. `main.dol` is 100% matched and linked from source. Four functions in `StaticR.rel` (`2,140` bytes total, 0.036% of the game's code) remain open across two files.

| Function | PAL address | File | Size | Current match |
| --- | --- | --- | ---: | ---: |
| `System::KPadWiiController::KPadWiiController()` | `0x8051F088` | `src/system/KPadController.cpp` | 356 B | 90.8% |
| `System::KPadGCController::KPadGCController()` | `0x8051FFD0` | `src/system/KPadController.cpp` | 328 B | 79.4% |
| `System::KPadGhostController::KPadGhostController()` | `0x80520730` | `src/system/KPadController.cpp` | 500 B | 92.0% |
| `ElineMgr_construct` | `0x8052D46C` | `src/system/ElineController.cpp` | 956 B | 99.9% |

Every other function in both files already matches. Matching these four lets both units switch from `NonMatching` to `Matching` in `configure.py`, bringing `StaticR.rel` to 100% code built from source.

## 1. The three `KPad` controller constructors (`1,184` bytes)

- **Symbols:** `__ct__Q26System17KPadWiiControllerFv`, `__ct__Q26System16KPadGCControllerFv`, `__ct__Q26System19KPadGhostControllerFv`
- **Source:** `src/system/KPadController.cpp` (compiled with `cflags_staticr_item` in `configure.py`)

### What differs

In the retail binary, each constructor writes member fields during base construction and then overwrites them again during subclass setup or `reset(false)`. Our compiler deletes the earlier writes.

Even with `mwcc_keep_stores` (which skips the late dead-store elimination check at `0x1B4E0C` in build 142; see [BUILD.md](../BUILD.md)), earlier store removal still drops those stores in these three constructors. In `KPadGhostController`, register usage also shows the retail compiler removed one earlier store before register allocation while keeping others nearby. Across the rest of the binary, the same overwritten-store pair is kept in one function and dropped in the next, and within one function the first two pairs can stay while a third disappears.

### What we already ruled out

- Over 200 C++ rewrites of the constructors, base initializers, `reset` inlining, member order, and vector/subobject destructors.
- Testing the same source against every available CodeWarrior build we can run, including stock build 142 and scratch builds with the late pass toggled off.

If you have seen this store-elimination quirk in CodeWarrior PowerPC (especially around constructors inlining `reset` or subobject init) or know of a source construct or flag that stops the early store pass from firing, that likely solves all three at once.

## 2. `ElineMgr_construct` (`956` bytes)

- **Symbol:** `ElineMgr_construct`
- **Source:** `src/system/ElineController.cpp`

### What differs

All 239 instructions are present in the exact order of the retail binary. Only four register assignments are swapped.

### What we already ruled out

- Around 1,600 source variations covering loop structure, local variable declarations and ordering, inline vs out-of-line helpers, and the unknown parameter type and local types in the second `ElineController` constructor (its mangled parameter type is not preserved in the binary).

## Testing a match

If you want to try any of these four:

1. Follow [BUILD.md](../BUILD.md) to set up a PAL `RMCP01` build.
2. Open the repo in `objdiff` and select `StaticR/system/KPadController` or `StaticR/system/ElineController`.
3. Once every function in the unit reaches 100%, change its `NonMatching` entry in `configure.py` to `Matching` and run:

```sh
python3 scripts/verify_build.py
```

If `verify_build.py` passes with byte-identical `main.dol` and `StaticR.rel`, open an issue or pull request on [exgota/mkw](https://github.com/exgota/mkw).
