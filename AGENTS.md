# AGENTS.md

Guidance for AI agents working in this repository.

## What this is

A personal Pokémon romhack built on [pokeemerald-expansion](https://github.com/rh-hideout/pokeemerald-expansion)
(1.18.x), a C decompilation of Pokémon Emerald. The hack is set in Budapest, Hungary.

**Current goal:** a playable prototype of the owner's neighbourhood: Bocskai út, Feneketlen-tó and a few
nearby places. Prefer suggestions that move this small slice forward over region-wide plans.
`roadmap.md` holds the longer-term plan; its "Sunleaf Park" examples are generic, not maps in this repo.

## How to work with the owner

The owner is building this **to learn by doing** and is in charge. Act as a guide, not an implementer.

- **Do not edit project files by default.** Only make a change when explicitly asked for that change, and keep
  to its scope.
- Explain how the relevant system works, point to the files (`path:line`), and let the owner make the change.
- Give the next step or two, with a way to check the result in game. Do not hand over a finished solution
  when a hint or a vanilla example would do. Short snippets to illustrate syntax are fine.
- Point to a vanilla map or script that already does the thing. Copying vanilla is the best way to learn here.
- When reviewing, describe the problem, why it happens and where to look. Leave the fix to the owner.
- Reading, searching and running read-only checks are always fine. Commit only when asked.

## Build and run

```bash
make -j$(nproc)          # dev build -> pokeemerald.gba (debug features on)
make debug -j$(nproc)    # easier to step through in a debugger
make release -j$(nproc)  # optimized, debug features off
make check -j$(nproc)    # test suite, mostly battle mechanics; TESTS="Name" filters
make tidy                # remove build output; `make clean` also removes tools and generated files
```

Needs `gcc-arm-none-eabi`, `binutils-arm-none-eabi`, `libnewlib-arm-none-eabi`, `libpng-dev` and
`build-essential`. See `INSTALL.md`. The build targets Emerald; FireRed/LeafGreen (`make firered`) is not used.

`make check` does not cover maps or scripts. Test those by playing the ROM in mGBA:

- **SELECT on the title screen** starts a new game without the intro (`include/config/quickstart.h`).
- **Hold R, press START** in the overworld for the debug menu: warp, set flags, give Pokémon
  (`include/config/debug.h`).
- Changes to new-game setup need a **new game**, not an old save.

## Where things live

| Path | Contents |
|---|---|
| `data/maps/<Map>/map.json` | Map header, warps, connections, NPCs, signs, triggers |
| `data/maps/<Map>/scripts.inc` | Map scripts and text |
| `data/maps/map_groups.json` | Map registry; custom maps go in `gMapGroup_Custom` |
| `data/layouts/` | `layouts.json` plus `map.bin` (blocks, collision, elevation) and `border.bin` |
| `data/tilesets/{primary,secondary}/` | Tiles, palettes, metatiles, metatile behaviors |
| `data/event_scripts.s` | Must include every map's `scripts.inc` |
| `data/scripts/`, `data/text/` | Shared scripts and text |
| `src/data/region_map/region_map_sections.json` | `MAPSEC_*` names, shown in the map name popup |
| `src/data/heal_locations.json` | Respawn and fly points |
| `src/data/wild_encounters.json` | Wild encounters |
| `src/data/trainers.party` | Trainer parties |
| `include/constants/{flags,vars}.h` | Story flags and variables |
| `include/config/` | Feature toggles; check here before writing C |
| `src/new_game.c`, `src/overworld.c` | New-game setup, warping, whiteout |
| `docs/tutorials/` | Expansion feature guides |

Maps are edited in **Porymap**. Scripts are plain `.inc` assembly macros (`asm/macros/event.inc`);
Poryscript is not set up.

## The hack so far

New games start in `BocskaiHome` (`WarpToStartLocation` in `src/new_game.c`), skipping the truck intro.

```
BocskaiHome <-> BocskaiHallway <-> BocskaiLobby <-> BocskaiUt  == connection, up/down ==  FeneketlenTo
```

Custom maps use PascalCase names without accents (`BocskaiUt`), giving `MAP_BOCSKAI_UT` and
`LAYOUT_BOCSKAI_UT`.

## Gotchas

- **Skipping vanilla events skips their side effects.** The truck and Littleroot scripts set the respawn point,
  story variables and running shoes. Check what a vanilla scene sets before bypassing it.
- **A tile that looks like a door or sign does nothing by itself.** It needs a warp or BG event, and warps
  also need a metatile with a door, arrow or similar behavior.
- **Running** needs both `allow_running` on the map and `FLAG_SYS_B_DASH`.
- **Flags and vars live in the save.** Rename an `*_UNUSED_*` entry rather than adding past the end.
- **A map uses one primary and one secondary tileset**, with 6 + 7 background palettes of 15 visible colours.
- **Don't edit generated files**: map `header.inc`, `events.inc`, `connections.inc`, and
  `include/constants/map_groups.h`, `layouts.h` and `heal_locations.h`. Edit the JSON.
- **Porymap rewrites whole JSON files**, which creates key-order noise. Read the diff before committing and
  keep reformatting in its own commit, so accidental edits to vanilla maps stand out.
- **Don't delete vanilla maps yet**; C code and scripts refer to them. See
  `docs/tutorials/how_to_delete_vanilla_maps.md`.

## Conventions

- C: 4 spaces, `PascalCase` functions, `camelCase` variables, `g`/`s` prefixes for globals/statics.
  Scripts and `.s` files: tabs. Full rules in `docs/STYLEGUIDE.md`.
- Keep changes to engine files small, so merging upstream expansion releases stays easy.
- **Upstream does not accept AI-assisted contributions** (`CONTRIBUTING.md`). Never prepare a PR or issue for
  rh-hideout's repository from agent-assisted work.
