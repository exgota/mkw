# Codebase Guide

*Mario Kart Wii* (`RMCP01`, PAL) splits its executable code across two Wii binaries:

- **`main.dol`** (`sys/main.dol`): boot and host initialization, Nintendo system libraries, the EGG engine, NintendoWare middleware, networking libraries, and the C/C++ runtime.
- **`StaticR.rel`** (`files/rel/StaticR.rel`): the dynamically linked relocatable module holding the game itself (karts, race loop, items, courses, objects, AI, menus, audio, and online rooms).

See [glossary.md](../glossary.md) for Wii DOL/REL sections, segments, and small data area (`r13`) conventions.

## Source layout

### Game code (`src/`)

| Directory | Responsibility |
| --- | --- |
| `src/host_system/` | Bootstrapping, heap setup, `StaticR.rel` loading, and core `main.dol` game shell |
| `src/system/` | Save data (`RKSYS`), race configuration, controllers (`KPad`), ghost I/O, and course archives |
| `src/kart/` | Kart physics, movement, drift/boost state, suspension, collisions, and camera hooks |
| `src/race/` | Race loop, lap/checkpoint progression, timers, and rankings |
| `src/item/` | Item boxes, roulette, projectiles, bananas, shells, and item behaviors |
| `src/field/` | Track geometry, KCL collision, course maps, cannons, and triggers |
| `src/geo/`, `src/geo2/`, `src/mapobj/` | Interactive course objects (pipes, Goombas, fireworks, item boxes, hazards) |
| `src/enemy/` | CPU racers, pathing, rubber-banding, and demo AI |
| `src/ui/` | Menu pages, sections, layouts, race HUD, fonts, and BMG text |
| `src/net/` | Online packets, matchmaking, friend rooms, and Wi-Fi race synchronization |
| `src/sound/`, `src/audio/` | Sound archive playback, kart engines, music, and race ambience |
| `src/camera/`, `src/driver/`, `src/model/`, `src/util/` | Cameras, character drivers, model wrappers, and math/matrix helpers |
| `src/battle/`, `src/effect/`, `src/scene/`, `src/math/` | Battle balloons and coins, particle effects, scene classes, and geometry helpers |
| `src/Runtime.PPCEABI.H/` | `StaticR.rel` copy of the runtime's global destructor chain |

### Libraries (`lib/`)

| Directory | Library |
| --- | --- |
| `lib/rvl/`, `lib/rvl_sdk/`, `lib/rvl_petari/` | Revolution (Wii) SDK (`os`, `gx`, `dvd`, `nand`, `vi`, `ax`, `axfx`, `pad`, `wpad`, `bte`, `wud`, `nwc24`, `vf`, etc.) |
| `lib/nw4r/`, `lib/nw4r_ogws/`, `lib/nw4r_ss/` | NintendoWare for Revolution (`ut`, `math`, `g3d`, `lyt`, `snd`, `db`) |
| `lib/nw4hbm/` | Home Button Menu library |
| `lib/egg/` | Nintendo's EGG engine (`core`, `math`, `gfx`, `audio`, `util`) |
| `lib/dwc/`, `lib/gamespy/` | Nintendo Wi-Fi Connection and GameSpy networking |
| `lib/rfl/` | Revolution Face Library (Mii rendering) |
| `lib/MSL/`, `lib/MSL_xeno/` | Metrowerks Standard Library |
| `lib/runtime/`, `lib/Runtime.PPCEABI.H/` | PowerPC EABI C/C++ runtime |
| `lib/MetroTRK/` | Metrowerks target-resident debugger |

Some library trees are organized alongside reference subtrees (`nw4r_ogws`, `nw4r_ss`, `rvl_petari`, `rvl_sdk`) to keep include paths and compiler flags aligned with their upstream CC0 decompilation sources.

## Build configuration and toolchain

All translation units, compiler flags, and matching states live in [configure.py](../configure.py).

- **Split and symbol metadata**: `config/RMCP01/splits.txt` and `config/RMCP01/symbols.txt` describe `main.dol`; `config/RMCP01/module/splits.txt` and `config/RMCP01/module/symbols.txt` describe `StaticR.rel`.
- **Compilers**: Metrowerks CodeWarrior for PowerPC, primarily `Wii/0x4201_127` (objects use a copy with one more patched byte, see [BUILD.md](../BUILD.md); linking uses it unchanged) and `GC/3.0a5.2` for portions of the SDK.
- **Core flags**: `-nodefaults -align powerpc -enc SJIS -gccinc -proc gekko -enum int -O4,p -inline auto -fp hardware -Cpp_exceptions off -RTTI off -nostdinc -DREVOKART -func_align 4`, with per-library overrides in `configure.py` (for example `-ipa file` or struct-alignment flags where required).
- **Progress accounting**: `configure.py` defines four categories (`game`, `sdk`, `nw4r`, `egg`) in addition to binary-level totals (`main.dol` and `StaticR.rel`). Strict matching reports use `objdiff-cli report generate -c functionRelocDiffs=all`.
