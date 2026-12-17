# Building Your Own Pokémon Region on GBA: A 2026 Roadmap from One Park Map to a Full Hack

**Use rh-hideout's pokeemerald-expansion, a C decompilation-based base, and build it with WSL2 and the distro's arm-none-eabi-gcc. Edit maps with Porymap 6.x, write scripts in Poryscript, build tilesets with Porytiles, test in mGBA, and ship a BPS patch.** Heart & Soul v2 and Emerald Seaglass both use this base, and so does Seaglass's author's newer hack, Pokémon Lazarus, which is set in a brand-new region.\[1\]\[2\]\[3\] Start with a single park map wired in as the new-game start location. Keep the Emerald engine and replace its content one layer at a time.

## TL;DR

- **How the two hacks were made:** Heart & Soul v1 was built on Modern Emerald, a fork of pret's pokeemerald decomp. v2.0 was rebuilt on pokeemerald-expansion 1.15.1 and its source is public. Seaglass is a closed-source pokeemerald-expansion hack. Its battle engine, following Pokémon and DexNav come from community code, and its GBC look comes mostly from purchased or community tile and sprite art.
- **Recommended route:** pokeemerald-expansion (latest: 1.18.0, released 30 Nov 2026), built on Windows under WSL2 with the Ubuntu `gcc-arm-none-eabi` package. Use Porymap 6.3.1, Poryscript 3.6.1, Porytiles and mGBA 0.10.5, with GDB for debugging. Avoid binary hacking (AdvanceMap/HexManiac Advance) and Gen 4 decomps for a from-scratch region.
- **First milestone (one weekend):** clone, `make`, then create a "Park" map in Porymap using existing tilesets. Add an NPC with a Poryscript script and a grass patch with encounters in `wild_encounters.json`, and point `WarpToTruck()` in `src/new_game.c` at your map. Then grow it into a full region one system at a time: tiles, story, trainers, Pokémon and music. Keep upstream merges on a separate git remote.

---

## Key Findings

### 1. How Emerald Seaglass and Heart & Soul were made

**Pokémon Heart & Soul (HnS) by Lil Dill (lildill01)**

| Aspect | v1.x (2024–2025) | v2.x (2026) |
|---|---|---|
| Base | "Modern Emerald" by resetes12, itself a fork of pret's pokeemerald decomp\[4\] | Rebuilt on rh-hideout's pokeemerald-expansion; the docs state "Based off RHH's pokeemerald-expansion version 1.15.1"\[4\]\[5\] |
| Build | Follow pret's INSTALL guide, then `make modern`; the README warns "devkitARM version 65 or older is required" | Standard expansion build\[4\] |
| Map editor | README: "not yet compatible with Porymap 6. Use Porymap 5 instead." | Porymap 6-era project layout (expansion)\[4\] |
| Distribution | `.ups` patch on Emerald (U) | `.ups` patch; v2.0.6 is current (dated 16 Sep 2026 on fan-run download sites)\[6\]\[7\]\[8\]\[9\] |
| Repo | PokemonHnS-Development/pokemonHnS | PokemonHnS-Development/pokehns-expansion\[4\]\[10\] |

- **Who made it:** the developer's note says v1.0 was "primarily (95%) a solo-effort that consumed almost all of my free time for the last year," by someone who is "not a professional programmer". During playtesting the team grew "from 1 to 6".\[4\]\[11\]
- **Community code and assets it builds on:**
  - Engine: pret's pokeemerald, Modern Emerald and pokeemerald-expansion.\[4\]
  - Tilesets: Crystal Advance (Kertra), Ekat99, TheDeadHeroAlistair and the Johto Redrawn team.\[4\]
  - Map references: Crystal Advance and Fire Gold.\[4\]
  - Trainer and encounter design: based on Crystal Legacy.\[4\]
  - Surfing overworld sprites: slawter666 and wally-217.\[4\]
- **Modern Emerald features it inherited:**
  - HM use without teaching the move.\[4\]
  - Toggleable Physical/Special split and Fairy type.\[4\]\[12\]
  - Day/night encounters.\[4\]
  - The options and challenge menus.
- **Custom HnS work (Johto content and features):**
  - The full Johto story plus a Kanto postgame.\[4\]\[12\]
  - Kurt turning berries into Poké Balls, which replaces Apricorns.\[4\]
  - Overworld "background Pokémon".\[4\]
  - In v2.0: the full PokéGear Radio, PokéGear rematches, all 92 HGSS TMs, Voltorb Flip and Mom's savings.\[13\]
  - Expansion supplied Gen 9 abilities and items.\[13\]
- **Why v2.0 moved to expansion:** the PokéCommunity thread says "The original vision has now been fulfilled, thanks to the move to pokeemerald-expansion". The rebuild broke save compatibility with pre-2.0 saves.\[12\]\[13\]
- **Lesson for you:** a non-professional built a complete region-scale hack in about a year on a decomp base, and the expansion migration was a major rebuild.\[7\] **Start on expansion from day one.**
- **Small conflict to be aware of:** the v2 repo says 2.0.1 "will be the last 'official' release", but releases 2.0.2–2.0.6 followed. The project now asks the community to continue via forks.\[10\]\[12\]

**Pokémon Emerald Seaglass by Nemo622 (v3.0, Sept 2024)**\[14\]

- **Base:** pokeemerald-expansion.
  - The v3.0 documentation lists "Changes from pokeemerald-expansion to update battle engine, such as Fairy type, Physical/Special split".\[15\]\[16\]\[17\]
  - One of its known bugs links directly to rh-hideout/pokeemerald-expansion issue #5147, about follower palettes.\[17\]
  - Third-party tools note that the ROM "still reports BPEE", i.e. Emerald's game code, which is the default for an expansion build.\[3\]
  - The expansion version is not published.
- **Source:** not public, as far as can be verified. It ships only as an IPS patch with a PDF via Ko-fi.\[18\] Nemo622 has made no explicit statement about the source, so treat this as likely rather than confirmed.
- **Tools:** no primary source names the editors Nemo622 used. Porymap is the default for any expansion map work, but this is an inference.
- **Community code (credited in the docs):**
  - DexNav: ghoulslash's feature branch.\[15\]\[17\]
  - Pinball minigame: ShantyTown and Mudskip.\[17\]
  - In-battle type icons: psf and RavePossum.\[17\]
  - Start-menu clock: Pawkkie.\[17\]
  - Opening the Pokédex from the party menu: RavePossum.\[17\]
  - Battle-background toggle: Mudskip.\[17\]
- **Following Pokémon:** no feature branch is credited, and the bug report points at expansion's built-in follower system (inferred).
- **Art:** "Complete visual overhaul, thanks to Zaebucca's tiles!", with some buildings by Arex (both sell tiles on itch.io). Battle sprites come from Egg, Nuukiie, ESY, SageDeoxys, Substitube and others, plus GSC sprite sheets.\[17\]\[19\]\[20\] Nemo622 mostly edited and assembled the art.
- **Apparently custom, since no credit is given:**
  - The Scuba Safari diving minigame.\[17\]
  - The Rustboro Wishing Well.\[17\]\[19\]
  - The HM revamp and soft level caps.\[17\]
  - A Mossdeep legendary quest line.\[17\]
- **What Nemo622 did next:** Pokémon Lazarus, "a ROM Hack of Pokémon Emerald taking place in the brand-new Ilios Region… all in the classic GBC style", distributed as a BPS patch.\[1\]\[21\]\[22\] Its credits list many expansion-ecosystem feature branches:
  - Day/night (merrp, Greenphx9).\[23\]
  - Name box (Tustin2121).\[23\]
  - Overworld encounters (HashtagMarky).\[23\]
  - Quests (PokémonSanFran).\[23\]
  - Outfits and shop UI (mudskip).\[23\]
  - Mining and fishing minigames.\[23\]

  **This is exactly your target path:** a reskinned Emerald hack first, then a new region on the same stack.

**What this means:** neither hack wrote its engine. Both took a decomp-based base, pulled in community feature branches, licensed or borrowed tile art, and spent their custom effort on maps, scripts, story and a few signature systems. That is the realistic model for you, too.

### 2. Choosing an approach

| Option | Status (late 2026) | Verdict for a new region |
|---|---|---|
| **pokeemerald-expansion (rh-hideout)** | Very active; 1.18.0 released 30 Nov 2026; Gen 9 battle engine, configs per generation, followers, DexNav, debug menu, test suite; since 1.16.0 the docs also cover building FRLG\[24\]\[25\] | **Recommended.** Largest ecosystem; Porymap, Porytiles and Poryscript all target it\[26\] |
| pret pokeemerald (vanilla) | Mature, matching decomp\[27\] | Fine for learning, but you'll end up re-implementing what expansion gives you; migrating later is painful (see HnS) |
| pret pokefirered | Mature decomp | Only if you specifically want the FRLG engine/look; smaller feature ecosystem than expansion |
| Gen 4 decomps (pret pokeplatinum, pokeheartgold) | Both still work-in-progress; pokeplatinum builds rev 0 and rev 1 US ROMs (Oct 2026); pokeheartgold upstream is roughly a third of functions in C\[28\]\[29\] | **Not yet viable** for a new region: no Porymap-equivalent toolchain, 3D map formats, far fewer tutorials. Watch, don't build |
| Binary hacking (AdvanceMap, HexManiac Advance) | HMA still maintained; its releases page flags 0.5.6.1 as more stable than 0.6.x; a community HMA "CE" fork exists\[30\]\[31\] | Quick for tweaks to existing games; poor for a large original project: no source control of logic, no compiler, no diffs, fragile free-space management |

**Why expansion wins for a developer:**
- Everything is text and code. Maps and layouts are JSON, scripts are `.inc`/`.pory`, encounters are JSON, trainers are a parsable `.party` file, and the engine is C.
- That gives you git, code review, grep, CI and real refactoring.
- The battle engine and modern mechanics are already done and covered by tests (`make check`).
- Upstream fixes keep coming. Expansion shipped 1.14 through 1.18 in about a year.\[25\]

---

## Details

### 3. Setting up on Windows (WSL2)

**Toolchain choice in 2026:**
- The expansion INSTALL docs say Windows builds "can be built using WSL2".\[32\] The upcoming-branch INSTALL benchmarks the options: WSL2 is fastest, "WSL1, 7 times slower than WSL2 · Msys2, 20 times slower · Cygwin, 30 times slower", with "**NOTE**: Only WSL systems are recommended."\[32\]\[33\]
- The documented packages are Ubuntu's `gcc-arm-none-eabi`, `binutils-arm-none-eabi` and `libnewlib-arm-none-eabi`.\[34\] devkitARM is optional: it is still supported through `dkp-pacman -S gba-dev`, or point `TOOLCHAIN=` at any arm-none-eabi install.\[32\]\[35\]\[36\]
- For pokeemerald-expansion, use the distro packages. That avoids devkitPro version drift; the HnS v1 note that "devkitARM 65 or older is required" is an example of the kind of breakage this avoids.\[4\]

**Step by step (based on `docs/install/windows/WSL.md`):**

1. In an admin PowerShell:
   ```
   wsl --install -d Ubuntu --enable-wsl1
   ```
   Reboot, then run the following to move Ubuntu to WSL2:\[34\]
   ```
   wsl --set-version Ubuntu 2
   ```
2. In Ubuntu:
   ```bash
   sudo apt update && sudo apt upgrade
   sudo apt install build-essential binutils-arm-none-eabi gcc-arm-none-eabi libnewlib-arm-none-eabi git libpng-dev python3
   ```
3. **Keep the repo on the Linux filesystem (`~/`), not `/mnt/c`.** The docs say accessing Windows files from WSL2 "is very slow". Windows tools reach the repo through the "Ubuntu" network location in Explorer (`\\wsl$\Ubuntu\home\<you>\...`).\[34\] Optionally add a Defender exclusion.\[36\]\[37\]
4. Clone and build:
   ```bash
   cd ~
   git clone https://github.com/rh-hideout/pokeemerald-expansion my-region
   cd my-region
   make -j$(nproc)
   ```
   The output is `pokeemerald.gba`.\[37\] The linker prints memory usage; the docs' sample shows ROM at 77.70% of 32 MB.\[32\] Watch EWRAM/IWRAM as you add features.
5. **Build targets to know:**
   - `make` (dev build, debug features on).
   - `make release`, added in 1.14.0: "normal make will have all the debug stuff enabled and so releases should be done with make release".\[38\]
   - `make check` (the test runner).\[39\]
   - `make clean`.

**Editors and tools (current versions):**

| Tool | Version | Role |
|---|---|---|
| Porymap (huderlem) | 6.3.1 (12 Apr 2026) | Map, layout, event, connection, encounter, tileset and region-map editor. Run the Windows build and open the `\\wsl$` project path. 6.x introduced breaking changes: `MAP_NUM(MAP_X)` macros and heal locations moved to `heal_locations.json`, so pre-2025 tutorials use outdated syntax\[40\]\[41\] |
| Poryscript (huderlem) | 3.6.1 (31 May 2026) | High-level script language that compiles to the game's `.inc` scripts; 3.5.0 added inline `moves()` movement; use the VS Code extension and poryscript-pls language server for autocomplete and text-length warnings\[42\]\[43\] |
| Porytiles (grunt-lucas) | Rolling releases (Homebrew works on WSL) | Compiles layered RGBA PNGs into Porymap-ready tilesets (`tiles.png`, `palettes/`, `metatiles.bin`, `metatile_attributes.bin`) and assigns palettes automatically; ships `porytiles` (new compiler) and `porytiles-legacy`\[26\] |
| Tilemap Studio, Aseprite/LibreSprite, GIMP | n/a | UI tilemaps and indexed-palette pixel art |
| mGBA | 0.10.5 (stable; 0.11 still in development) | Primary test emulator, with memory, tile, map and palette viewers plus a GDB stub (default port 2345)\[44\]\[45\] |
| VS Code + WSL extension | n/a | C, JSON and Poryscript editing inside WSL |

**Debugging loop:**
- Load `pokeemerald.elf`, not the `.gba`, in mGBA to get symbols in its debugger. Alternatively, start mGBA's GDB server and attach `gdb-multiarch` or `arm-none-eabi-gdb` from WSL with `target remote <windows-host-ip>:2345` and `file pokeemerald.elf`.
- For quick checks, the expansion debug menu (present in non-release builds) lets you warp, set flags and vars, and give Pokémon. It is the fastest way to test a single map.

### 4. Beginner walkthrough: your first park map

**Goal:** a new "Sunleaf Park" map. The player starts there and finds an NPC, a sign, a grass patch with encounters, and an exit warp into a small house.

**Step 1: Create a branch and open Porymap**
```bash
git checkout -b park-map
```
Open the project folder in Porymap. Check *Options → Project Settings* and enable Poryscript for new maps if you plan to use it (see Step 6).

**Step 2: Create the map, map group and layout**
- Map group: right-click in the map list. Porymap 6 can edit group names directly; create a group such as `gMapGroup_MyRegion`. Group order matters for constants, so append new groups rather than reordering.
- Run *File → New Map* (or right-click the group):
  - Name: `SunleafPark`.
  - Layout: new layout, 20×20 metatiles.
  - Primary tileset: `gTileset_General`. Secondary tileset: `gTileset_Petalburg` (or any outdoor secondary).
  - Map type and weather: `MAP_TYPE_TOWN`, `WEATHER_SUNNY`.
  - Region map section: pick an existing one for now; you'll add your own later.
  - Music: `MUS_PETALBURG` for now.
- Porymap writes `data/maps/SunleafPark/map.json`, a scripts file, and entries in `data/maps/map_groups.json` and `data/layouts/layouts.json`. Commit these: they *are* your level data.

**Step 3: Paint and set collision**
- On the *Map* tab, paint metatiles. Grass, paths, trees and a pond are all in General/Petalburg.
- On the *Collision* tab, mark trees, fences and water as impassable (collision 1). Leave walkable ground at collision 0 with the default ground elevation (3).
- Collision and elevation live per map square in the layout. **Behavior lives per metatile in the tileset.** Tall grass works because that metatile has `MB_TALL_GRASS`; water has a surfable behavior; doors have warp behaviors. Porymap 6 warns when a warp sits on an incompatible behavior.\[46\]

**Step 4: Warps and connections**
- **Warps** are door/stair events that link a warp ID on map A to a warp ID on map B, both ways.
  - Create a small interior map (e.g. `SunleafPark_House`, primary `gTileset_Building`).
  - Place a warp event on the house's door metatile in the park, targeting `MAP_SUNLEAF_PARK_HOUSE` warp 0.
  - Place the matching warp on the interior's exit mat, pointing back.
- **Connections** stitch outdoor maps edge-to-edge (north/south/east/west, with an offset) and give seamless scrolling. Add them later when you have a Route 1. With "Mirror to Connecting Maps" enabled, Porymap writes the reverse connection automatically.\[47\]

**Step 5: NPCs and object events**
- On the *Events* tab, add an **Object** event:
  - Sprite: `OBJ_EVENT_GFX_WOMAN_2`.
  - Movement: `MOVEMENT_TYPE_WANDER_AROUND` with a 1-tile range.
  - Script: `SunleafPark_EventScript_Gardener`.
- Add a **BG event** of type sign at the park entrance, with script `SunleafPark_EventScript_Sign`.
- Trainers are object events with a trainer type and sight range, plus a script that calls `trainerbattle_single`.

**Step 6: Script with Poryscript**
- Integrate Poryscript following its README:
  - Put the `poryscript` binary and its `command_config.json` / `font_config.json` under `tools/poryscript/`.
  - Add the README's Makefile rule that compiles `data/maps/%/scripts.pory` into `scripts.inc` and registers the generated files.
- Then write `data/maps/SunleafPark/scripts.pory`:
  ```
  mapscripts SunleafPark_MapScripts {}

  script SunleafPark_EventScript_Sign {
      msgbox("SUNLEAF PARK\nPlease keep the flowers tidy!", MSGBOX_SIGN)
  }

  script SunleafPark_EventScript_Gardener {
      lock
      faceplayer
      if (flag(FLAG_SUNLEAF_GOT_BERRY)) {
          msgbox("The Oran trees love this sunshine.")
      } else {
          msgbox("You look new here!\nTake this, it's from my garden.")
          giveitem(ITEM_ORAN_BERRY)
          setflag(FLAG_SUNLEAF_GOT_BERRY)
      }
      release
  }
  ```
- Define `FLAG_SUNLEAF_GOT_BERRY` in `include/constants/flags.h` by renaming one of the unused flags; don't append past the save-block limit.
- Poryscript auto-wraps text to the textbox width. The language server flags overlong lines.\[42\]\[48\]

**Step 7: Wild encounters**
- Paint tall-grass metatiles. They already carry `MB_TALL_GRASS`.
- On Porymap's *Wild Pokémon* tab, add a land encounter group for `MAP_SUNLEAF_PARK`: set the encounter rate and the 12 slots (species and level ranges).
- Porymap writes the group to `src/data/wild_encounters.json`, which the build converts to C. You can also edit the JSON directly; the slot percentages follow the vanilla land table.
- Expansion supports time-of-day encounter tables if you enable day/night later.

**Step 8: Start the game on your map**
- In `src/new_game.c`, `NewGameInitData()` calls `WarpToTruck()`, which does:\[49\]
  ```c
  SetWarpDestination(MAP_GROUP(MAP_INSIDE_OF_TRUCK), MAP_NUM(MAP_INSIDE_OF_TRUCK), WARP_ID_NONE, -1, -1);
  ```
- Change the destination to `MAP_GROUP(MAP_SUNLEAF_PARK), MAP_NUM(MAP_SUNLEAF_PARK), WARP_ID_NONE, 10, 12`. Passing -1/-1 drops the player at the map's default position instead.\[50\]
- Then remove the truck cutscene. In `CB2_NewGame` (`src/overworld.c`), the field callback is set to the truck sequence; replace it with the normal fade-in callback, or delete the truck-specific scripts.\[50\]\[51\]
- Keep Birch's intro for now and replace it in a later phase.

**Step 9: Get a playable test build fast**
```bash
make -j$(nproc) && cp pokeemerald.gba /mnt/c/Users/<you>/Desktop/park.gba
```
- Open the ROM in mGBA. Start a new game and you should spawn in the park.
- Use the debug menu to give yourself a Pokémon, walk into the grass, and talk to the gardener.
- Commit once it works. **Milestone 1 done.**

**Step 10: Custom tiles with Porytiles (milestone 2)**
- **Constraints that shape all your art:**
  - Tiles are 8×8 px, 4bpp. Each tile uses one 16-colour palette, and index 0 is transparent, so you get 15 visible colours per tile.
  - A metatile is 16×16 px: 2×2 tiles on each of two layers (bottom/top). Expansion and Porytiles also support a triple-layer mode.\[52\]
  - In Emerald, a primary tileset owns 6 background palettes and a secondary owns 7. A map uses exactly one primary and one secondary.
  - Primary tilesets carry shared terrain (grass, paths, trees, water). Secondary tilesets carry town- or area-specific art (park fountain, gazebo).
- **Workflow:**
  1. Create a Porytiles source folder with `bottom.png`, `middle.png` and `top.png`. Each is 128 px wide, with 16×16 metatiles laid out left-to-right; transparent pixels are magenta (255,0,255).\[53\]
  2. Add `attributes.csv` to assign behaviors (e.g. metatile 6 → `MB_TALL_GRASS`), plus an `anim/` folder for animated water or flowers.\[54\]\[55\]
  3. In Porymap, use *File → New Tileset* to create, e.g., `gTileset_SunleafPark` as a secondary.\[53\]
  4. Compile with Porytiles into `data/tilesets/secondary/sunleaf_park`. Secondary compiles are paired with their primary so Porytiles can reuse its tiles and palettes. Wire the compile step into your Makefile so art is rebuilt on `make`.\[26\]\[53\]
  5. If palette packing fails ("Failed to pack palettes…"), the maintainer's advice is to "trim the tileset down until it compiles" and find the offending high-colour tiles. You can also lock palettes manually.\[56\]
- **Practical rule:** design each area around about 3–4 shared ramps (greens, browns, water, roofs). That stays inside 13 BG palettes per map.

### 5. From one map to a "completely new world"

**Phase A: Region skeleton (weeks 1–4)**
- Design on paper or in a spreadsheet first: towns, routes, the badge order, and the level curve per area. HnS shows the value of a planned curve: its biggest improvement over GSC was "Level curve is greatly improved".\[4\]
- In Porymap, create one map group per town/area and empty maps with connections and warps. Make everything walkable before anything is pretty.
- Use the Region Map editor and `region_map_sections.json` for your region map and location names. In Porymap 6 this is a generated-constants workflow.\[41\]
- Use heal locations (`heal_locations.json`) for Pokémon Centers and whiteout points.\[41\]

**Phase B: Replace the intro and starting town**
- Rewrite Birch's speech (`src/main_menu.c` and its text): new professor sprite, new dialogue, player naming.
- Choose your hometown in `WarpToTruck()`. Change the initial flags and vars in `NewGameInitData()` (money, items, starter-selection flow).\[57\]
- Delete or orphan Hoenn maps gradually. Many systems reference specific Hoenn maps (Battle Frontier, Contest, Secret Bases, Match Call), so disable features through expansion's config headers in `include/config/` and remove the maps only once nothing references them. Build after every deletion.

**Phase C: Art pipeline**
- Tilesets: Porytiles from layered PNGs.
- Buy or licence a coherent tile pack instead of mixing styles. Seaglass and Lazarus use Zaebucca, Arex and Anima_nel packs from itch.io;\[21\]\[22\] HnS used Crystal Advance and Johto Redrawn.\[4\]\[17\]\[23\]
- Overworld sprites: indexed PNGs added through the object-event graphics tables.
- Battle sprites: 64×64, one 16-colour palette, plus a shiny palette.
- Keep a `graphics/` licence ledger. Every hack studied here has a long credits list, and that is a community expectation.\[15\]

**Phase D: Content systems (all in expansion's data files)**
- **Trainers:** `src/data/trainers.party`, a Showdown-like text format with per-mon moves, items, abilities, IVs/EVs and Tera types.
- **Items:** item constants plus `src/data/items.h` and icons.
- **Pokémon and fakemon:** species data lives in `src/data/pokemon/species_info/…`; learnsets, evolutions, cries, graphics and Pokédex entries are separate tables. Follow the expansion docs' "add a new species" guide. Disable unused generations with the species configs to save ROM space.
- **Mechanics:** pick generational behavior in `include/config/battle.h`, `pokemon.h`, `overworld.h` and related headers rather than editing engine code.

**Phase E: Music**
- Expansion ships pret's `mid2agb` (in `tools/`).\[58\]
  1. Clean up a MIDI in a MIDI editor (loop markers, instrument program numbers).
  2. Drop it into `sound/songs/midi/`.\[59\]
  3. Register it in `songs.mk` with its voicegroup (`-G`) and volume (`-V`), add it to `sound/song_table.inc`, and add a `MUS_` constant.\[59\]
  4. Set it as a map's music in Porymap.
- If you need instruments Emerald lacks, add samples and a custom voicegroup in `sound/voicegroups/`.\[58\]\[60\]
- A widely used PokéCommunity guide recommends building one "master voicegroup" reused across all your songs rather than one per song.\[60\]
- Battle music needs the correct priority to play.\[59\]

**Phase F: Version control and upstream sync**
- Fork, or push your clone to your own repo. Then:
  ```bash
  git remote add RHH https://github.com/rh-hideout/pokeemerald-expansion
  git pull RHH expansion/1.18.0   # or the latest tag
  ```
  This is the exact update command in every expansion release note.\[25\]\[61\]
- **Policy:**
  - Track **release tags**, not `upcoming`.
  - Merge each minor version on a branch and run `make check` plus a playtest.
  - Read the release's "REFACTORS" section; some come with migration scripts (marked 📜).\[25\]
  - A community "Expansion LTS" fork exists that freezes the 1.15 line, if you want fewer merges.\[62\]
- Keep your changes merge-friendly:
  - Change configs before code.
  - Add new files rather than editing vanilla ones where possible.
  - Keep Hoenn deletions in dedicated commits.
  - Use git LFS only if your art binaries get large. Tilesets compiled by Porytiles are reproducible, so consider committing sources plus outputs.

### 6. Distribution and legal basics

- **Ship a patch, never a ROM.** Every hack studied here distributes only a diff against a clean Emerald (U) ROM:
  - HnS and Seaglass v1–v3 used UPS/IPS.\[4\]\[6\]\[18\]
  - Lazarus and the HnS Legends fork use BPS.\[1\]\[63\]
  - Players apply it with Rom Patcher JS or Floating IPS (Flips).\[6\]\[63\]
- Prefer **BPS**: it has checksums and handles moved data well. Build with `make release`, then create a BPS from the clean ROM to your output with Flips.
- Publish the expected base hash. HnS's docs specify SHA-1 `F3AE088181BF583E55DAF962A92BB46F4F1D07B7` for Pokémon Emerald (U).\[8\]
- **Why no ROMs:** a pre-patched ROM contains Nintendo's copyrighted code and assets. A patch contains your diff, although your text still uses trademarked names.\[64\]
- **Enforcement history:**
  - On 13 August 2016, a week after its 6 August launch, the Pokémon Uranium team pulled its downloads, stating: "After receiving more than 1,500,000 downloads of our game, we have been notified of multiple takedown notices from lawyers representing Nintendo of America."
  - Pokémon Prism's creator, Koolboyman, announced a cease-and-desist on 21 December 2016, ahead of the planned 25 December release; Kotaku reported "Nintendo hit them with a cease and desist four days before release."
  - Game Jolt reported on 1 September 2016 that it had "received a DMCA takedown request from Nintendo of America targeting 562 games."
  - In late August 2018, PokéCommunity announced that "the Pokémon Essentials wikia and all downloads for it have been taken down due to a copyright claim by Nintendo of America."
  - The LoveROMs/LoveRETRO case ended in a November 2018 consent judgment (D. Ariz.) that awarded Nintendo "$12,230,000" against the site owners.
  - Low profile and no money are your best protection.
- **Community norms:**
  - Credit the full chain. The HnS licence text asks forks to "retain the full chain of credits" and to credit RHH with the expansion version number.\[5\]
  - Don't sell the hack. HnS states "our devs do NOT accept donations"; Seaglass and Lazarus use Ko-fi, and that remains a grey area best avoided.\[4\]\[65\]
  - Don't promote ROM sites.
  - Release on PokéCommunity, GitHub or itch.io with clear patching instructions.
  - Recommend mGBA to players; HnS warns the outdated MyBoy "WILL NOT WORK".\[4\]\[6\]

### 7. Best learning resources and communities

- **Official docs:**
  - The pokeemerald-expansion repo: `INSTALL.md`, `docs/` (an mdBook) and the wiki.
  - The Porymap manual, including its "Breaking Changes" page, which is mandatory reading before following any tutorial.\[41\]
  - The Poryscript README and CHANGELOG.
  - The Porytiles wiki ("Compiling A Primary/Secondary Tileset", "Metatile Attributes", "Palette Primers").\[54\]
- **pret:** the pokeemerald wiki tutorials and the pret Discord.
- **RHH (ROM Hacking Hideout) Discord**, linked from the expansion README: the main place for expansion help and feature branches.
- **Team Aqua's Hideout:** a decomp-focused community and tutorial hub (Seaglass thanks both RHH and TAH).\[17\]
- **PokéCommunity:** the "Simple Modifications Directory", the "How To Add, Edit, And Understand Music in Pokeemerald" guide, the HnS release thread, and the Binary Hack R&D section if you ever touch HMA.
- **YouTube:** filter for videos from **mid-2025 onward** (after Porymap 6 / `MAP_NUM(MAP_*)`). Older decomp videos teach outdated paths and macros.
- **Open-source hacks to study:**
  - **Heart & Soul v2** (pokehns-expansion): a full region on expansion 1.15.1, with day/night, PokéGear and radio systems.\[5\]\[13\]
  - **Modern Emerald** (resetes12): an options and challenge-menu architecture.\[4\]
  - **PokeScape** (Demonheadge): a heavily custom, non-Pokémon-themed region and fakemon on expansion.\[66\]
  - Expansion-based forks like pokecrossroads, for seeing how others structure upstream merges.\[67\]

---

## Recommendations: the roadmap

| Phase | Deliverable | Done when |
|---|---|---|
| 0. Setup (day 1) | WSL2 + Ubuntu toolchain, clone expansion 1.18.0, `make`, mGBA, Porymap 6.3.1, git repo | Vanilla ROM boots |
| 1. Park (weekend) | SunleafPark map + house interior, NPC, sign, grass encounters, start-on-park | New game spawns in park; encounters work |
| 2. Your art (weeks 1–3) | Porytiles pipeline in Makefile; custom secondary tileset for the park | Park uses your tiles; tiles rebuild from PNG on `make` |
| 3. Hometown + Route 1 + town 2 | Connections, heal location, Poké Mart, first trainers in `trainers.party` | 30-minute playable slice |
| 4. New intro | Professor, starter selection, hometown flags; truck/Birch removed | No Hoenn text before Route 1 |
| 5. Systems | Configs chosen (battle gen, followers, day/night, EXP share), first custom music via mid2agb | Configs frozen, documented in repo |
| 6. Region build-out | All maps blocked out, then gym by gym; fakemon if desired | Beatable start to finish |
| 7. Release hygiene | `make release`, BPS patch, base SHA-1, credits file, changelog | Patch applies on clean Emerald (U) and plays in mGBA |
| Ongoing | Merge each expansion release tag on a branch + `make check` + playtest | Never more than one minor version behind |

**Key decisions to make early:**
1. **Pick the art style before mapping widely.** Re-tiling 50 maps is the most expensive rework there is. Seaglass and Lazarus show that a cohesive purchased pack beats mixed assets.
2. **Disable unused Hoenn features through configs first and delete maps later.** Deleting early breaks references.
3. **Don't fork Heart & Soul as your base** unless you want Johto. Its 1.x line is tied to devkitARM ≤65 and Porymap 5.\[4\] v2 is on an older expansion (1.15.1) and would need to catch up through 1.16–1.18. Start clean from current expansion and borrow systems from it instead.

## Caveats

- **Seaglass sourcing:** there is no public source repo and no creator interview. Base and feature attributions come from Nemo622's v3.0 documentation, read through a third-party mirror because the original is a Ko-fi download.\[15\]\[18\] Which tools were used, and whether systems like the Wishing Well are custom, is inferred from the absence of credits.
- **Version and date details:** HnS v2 details (expansion 1.15.1, 2.0.6 on 16 Sep 2026) partly come from fan-run download pages and a downstream fork's README. Lazarus release dates come only from secondary sites.
- **Release cadence:** expansion releases often (1.18.0 contains several refactors). File paths such as `trainers.party` or config header names can move between minor versions, so verify against the tag you pull.
- **mGBA:** 0.11 has been "upcoming" for a long time. Some sites list newer builds, but treat only 0.10.5 as stable unless mgba.io says otherwise.\[45\]
- **Gen 4 decomps:** an LLM-driven fork of pokeheartgold claims completion, but it is not affiliated with pret, and pret has distanced itself from it.\[68\]\[69\] Don't base a project on it.
- **Legal:** this is general information, not legal advice. Patch-only distribution reduces your exposure but does not make a hack "legal". Any fan project can receive a takedown.

## Sources

1. [Pokémon Lazarus v2.0 - Nemo622's Ko-fi Shop](https://ko-fi.com/s/4baddcdbdc)
2. [Pokemon Lazarus v2.0](https://pokemonlazarus.net/)
3. [Add the Pokémon Emerald Seaglass companion by angry-dad · Pull Request #6 · khumam/gba-duo-companions · GitHub](https://github.com/khumam/gba-duo-companions/pull/6)
4. [GitHub - PokemonHnS-Development/pokemonHnS · GitHub](https://github.com/PokemonHnS-Development/pokemonHnS)
5. [GitHub - aabrole/HeartSoulRecomp: Native Android port of Pokemon Heart & Soul with widescreen and dual-screen support · GitHub](https://github.com/aabrole/HeartSoulRecomp)
6. [Release Heart & Soul Release 2.0.0 · PokemonHnS-Development/pokehns-expansion · GitHub](https://github.com/PokemonHnS-Development/pokehns-expansion/releases/tag/Release-v2.0.0)
7. [Pokemon Heart & Soul v2.0.5 Download & Patching Guide](https://pokemonheartsoul.com/download/)
8. [Downloads - Pokemon Heart & Soul](https://pokemonhns-development.github.io/pokehns-expansion-documentation/download.html)
9. [Pokemon Heart & Soul (GBA) Download \[UPDATED\] - PokéHarbor](https://www.pokeharbor.com/2025/09/pokemon-heart-soul/)
10. [GitHub - PokemonHnS-Development/pokehns-expansion · GitHub](https://github.com/PokemonHnS-Development/pokehns-expansion)
11. [Pokémon Heart and Soul](https://www.hackdex.app/hack/pokemon-heart-and-soul)
12. [Emerald hack - Heart & Soul (Completed Johto GBA Decomp hack, v2.0.2 out now!)](https://www.pokecommunity.com/threads/heart-soul-completed-johto-gba-decomp-hack-v2-0-2-out-now.538287/)
13. [Features - Pokemon Heart & Soul](https://pokemonhns-development.github.io/pokehns-expansion-documentation/features.html)
14. [Pokemon Emerald Seaglass v3.0 (GBA) Download - PokéHarbor](https://www.pokeharbor.com/2024/08/pokemon-emerald-seaglass/)
15. [Pokémon Emerald Seaglass 3.0: features, soft caps and run notes · Nuzlocke Atlas](https://nuzlockeatlas.com/emerald-seaglass/)
16. [Pokemon Emerald Seaglass (v3.0) GBA Rom Hack - GBACodes](https://gbacodes.com/pokemon-emerald-seaglass/)
17. <https://www.pokeporto.com/wp-content/uploads/2024/09/Pokemon-Emerald-Seaglass-Documentation-v3.0.pdf>
18. [Pokémon Emerald Seaglass 3.0 - Patch + Documentation - Nemo622's Ko-fi Shop](https://ko-fi.com/s/4a1535f351)
19. [Pokémon Emerald Seaglass Guide](https://www.scribd.com/document/781851448/Pokemon-Emerald-Seaglass-Documentation-v2-0)
20. [Pokemon-Emerald-Seaglass-Documentation-v3.0.pdf](https://kdata1.com/2025/03/Pokemon-Emerald-Seaglass-Documentation-v3.0.pdf)
21. [Pokemon Lazarus Full Credits & Contributors](https://pokemonlazarus.net/full-credits/)
22. [Pokémon Lazarus Documentation](https://www.pokeharbor.com/wp-content/uploads/2025/03/Pokemon-Lazarus-Documentation-1.pdf)
23. [Pokemon Lazarus v2.0 Documentation](https://www.emulatorhacks.com/2026/01/pokemon-lazarus-documentation.html)
24. [rh-hideout/pokeemerald-expansion expansion/1.16.0 on GitHub](https://newreleases.io/project/github/rh-hideout/pokeemerald-expansion/release/expansion/1.16.0)
25. [Releases · rh-hideout/pokeemerald-expansion](https://github.com/rh-hideout/pokeemerald-expansion/releases)
26. [GitHub - grunt-lucas/porytiles: Overworld tileset compiler for Pokémon Generation III decompilation projects · GitHub](https://github.com/grunt-lucas/porytiles)
27. [pret · GitHub](https://github.com/pret)
28. [GitHub - PKMN2K/pokeheartgold-slop: Decompilation of Pokemon HeartGold/SoulSilver driven by LLM agents. Forked from pret/pokeheartgold on 2026-04-10. · GitHub](https://github.com/PKMN2K/pokeheartgold-slop)
29. [Pokemon Platinum Decomp: Rev 0 and Rev 1 Both Build From Source](https://www.indiekings.com/2026/10/pokemon-platinum-decomp-rev-0-and-rev-1.html)
30. [Releases · haven1433/HexManiacAdvance · GitHub](https://github.com/haven1433/HexManiacAdvance/releases)
31. [GitHub - jmynes/HexManiacAdvance-CE: A tool for editing tables, text, scripts, images, and other data in Pokemon GBA games · GitHub](https://github.com/jmynes/HexManiacAdvance-CE)
32. [pokeemerald-expansion/INSTALL.md at master · rh-hideout/pokeemerald-expansion · GitHub](https://github.com/rh-hideout/pokeemerald-expansion/blob/master/INSTALL.md)
33. [pokeemerald-expansion/INSTALL.md at upcoming · rh-hideout/pokeemerald-expansion · GitHub](https://github.com/rh-hideout/pokeemerald-expansion/blob/upcoming/INSTALL.md)
34. [pokeemerald-expansion/docs/install/windows/WSL.md at master · tdadvocate/pokeemerald-expansion · GitHub](https://github.com/tdadvocate/pokeemerald-expansion/blob/master/docs/install/windows/WSL.md)
35. [pokeemerald-expansion/docs/install/windows/WSL.md at upcoming · grunt-lucas/pokeemerald-expansion · GitHub](https://github.com/grunt-lucas/pokeemerald-expansion/blob/upcoming/docs/install/windows/WSL.md)
36. [Installation - pokeemerald-expansion](https://leo60228.github.io/pokeemerald/INSTALL.html)
37. [pokeemerald-expansion/INSTALL.md at master · Snoozy-os/pokeemerald-expansion · GitHub](https://github.com/Snoozy-os/pokeemerald-expansion/blob/master/INSTALL.md)
38. [Release Expansion 1.14.0 · rh-hideout/pokeemerald-expansion · GitHub](https://github.com/rh-hideout/pokeemerald-expansion/releases/tag/expansion/1.14.0)
39. [Getting Started](https://deepwiki.com/rh-hideout/pokeemerald-expansion/1.1-getting-started)
40. [porymap/CHANGELOG.md at master · huderlem/porymap · GitHub](https://github.com/huderlem/porymap/blob/master/CHANGELOG.md)
41. [Breaking Changes — porymap documentation](https://huderlem.github.io/porymap/manual/breaking-changes.html)
42. [Releases · SBird1337/poryscript-language · GitHub](https://github.com/SBird1337/poryscript-language/releases)
43. [Releases · huderlem/poryscript · GitHub](https://github.com/huderlem/poryscript/releases)
44. [mgba/src/debugger/debugger.c at master · mgba-emu/mgba · GitHub](https://github.com/mgba-emu/mgba/blob/master/src/debugger/debugger.c)
45. [Best GBA Emulator 2026: Delta 2.0 vs mGBA vs RetroArch](https://tech-insider.org/best-gba-emulator-mgba-retroarch-delta-pizza-boy-vba-m-2026/)
46. [Releases · huderlem/porymap · GitHub](https://github.com/huderlem/porymap/releases)
47. [Release 6.0.0 · huderlem/porymap · GitHub](https://github.com/huderlem/porymap/releases/tag/6.0.0)
48. [poryscript command - github.com/huderlem/poryscript - Go Packages](https://pkg.go.dev/github.com/huderlem/poryscript)
49. [pokeemerald/src/new\_game.c at master · pret/pokeemerald · GitHub](https://github.com/pret/pokeemerald/blob/master/src/new_game.c)
50. [\[pokeruby - pokeemerald\] - Índice de pequeñas modificaciones](https://whackahack.com/foro/threads/indice-de-pequenas-modificaciones.59538/)
51. [\[pokeruby - pokeemerald\] - Cambiando mapa inicial y eliminando la escena del camión](https://whackahack.com/foro/threads/cambiando-mapa-inicial-y-eliminando-la-escena-del-camion.56980/)
52. [models package - github.com/grunt-lucas/porytiles/pkg/models - Go Packages](https://pkg.go.dev/github.com/grunt-lucas/porytiles/pkg/models)
53. [Compiling A Secondary Tileset - grunt-lucas/porytiles GitHub Wiki](https://github-wiki-see.page/m/grunt-lucas/porytiles/wiki/Compiling-A-Secondary-Tileset)
54. [compile package - github.com/grunt-lucas/porytiles/cmd/porytiles/compile - Go Packages](https://pkg.go.dev/github.com/grunt-lucas/porytiles/cmd/porytiles/compile)
55. [Compiling A Primary Tileset - grunt-lucas/porytiles GitHub Wiki](https://github-wiki-see.page/m/grunt-lucas/porytiles/wiki/Compiling-A-Primary-Tileset)
56. [Packing Diagnostics: Post-failure diagnostics — bottleneck identification, tile difficulty ranking, suggestions engine · Issue #299 · grunt-lucas/porytiles · GitHub](https://github.com/grunt-lucas/porytiles/issues/299)
57. [GitHub - ecopsychologer/pokeclassic-modded: PokeClassic is a rom hack built by danenders inspired by Pokemon Yellow, using the Pokemon Emerald Engine. Modded by ecopsychologer. · GitHub](https://github.com/ecopsychologer/pokeclassic-modded)
58. [\[Pokeemerald\] - How To Add, Edit, And Understand Music in Pokeemerald](https://www.pokecommunity.com/threads/how-to-add-edit-and-understand-music-in-pokeemerald.444317/page-3#post-10657288)
59. [\[Audio✓\] - Help with adding music - The PokéCommunity Forums](https://www.pokecommunity.com/showthread.php?t=422598)
60. [\[Pokeemerald\] - How To Add, Edit, And Understand Music in Pokeemerald - Page 2](https://www.pokecommunity.com/threads/how-to-add-edit-and-understand-music-in-pokeemerald.444317/page-2)
61. [good emerald](https://github.com/Jaizu/good-emerald)
62. [GitHub - Capo777-lab/expansion-lts: A longterm service branch for rh-hideout's pokeemerald-expansion repository. · GitHub](https://github.com/Capo777-lab/expansion-lts)
63. [GitHub - HuyMai0509/HnS-Legends: Pokémon Heart & Soul with Legends Arceus / Z-A style battles right on the overworld. GBA ROM hack (BPS patch for Emerald). By HUY MAI. · GitHub](https://github.com/HuyMai0509/HnS-Legends)
64. [How to Patch Pokémon ROM Hacks: 12 Steps \[2026\]](https://tech-insider.org/how-to-patch-play-pokemon-rom-hacks-2026/)
65. [Nemo622's Shop is Open!](https://ko-fi.com/nemo622/shop)
66. [PokeScape/INSTALL.md at master · Demonheadge/PokeScape · GitHub](https://github.com/Demonheadge/PokeScape/blob/master/INSTALL.md)
67. [pokecrossroads/INSTALL.md at master · eonlynx/pokecrossroads · GitHub](https://github.com/eonlynx/pokecrossroads/blob/master/INSTALL.md)
68. [GitHub - arvindfroi/pokeheartgold-slop: \*\*Unofficial; not affiliated with pret.\*\* Decompilation of Pokemon HeartGold/SoulSilver driven by LLM agents. Forked from pret/pokeheartgold on 2026-04-10. · GitHub](https://github.com/arvindfroi/pokeheartgold-slop)
69. [pokeheartgold: The AI Decomp Fork pret Publicly Disowned](https://www.indiekings.com/2026/10/pokeheartgold-ai-decomp-fork-pret.html)
