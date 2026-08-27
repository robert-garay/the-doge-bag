# The Doge Bag — Design Document

| Field | Value |
|---|---|
| **Title** | The Doge Bag: a GBA-native cartoon-biography platformer |
| **Author** | TBD |
| **Date** | 2026-08-26 |
| **Status** | Accepted (rev 3 + owner answers 2026-08-26) |
| **Repo** | [`robert-garay/the-doge-bag`](https://github.com/robert-garay/the-doge-bag) (empty except `README.md`) |
| **Target** | Real Game Boy Advance ROM (`.gba`) |
| **Daily driver** | mGBA on macOS |
| **Ship device** | Miyoo Mini Plus, Onion OS, default GBA core |
| **Not this product** | Automagica (`/Users/robertgaray/orca/automagica`) is a native C11+SDL2 Onion app with a cloud LLM. Do not copy it. No `XAI_API_KEY`, no Railway, no on-device AI. |

This document is the implementable spec. An engineer who has never seen the originating chat should be able to scaffold the repo, boot a `.gba`, and ship the vertical slice from it.

**v1 on-screen names are parody** (“The Pal”, “T-Sla”, “The Pad”, “The Red Tape”). Real company names stay in this spec as historical mapping only. See Legal.

---

## Overview

The Doge Bag is a 240×160, 60 fps side-scrolling platformer about a cartoon **Elon** who runs, jumps, and collects Doge coins through a career map of real public events: a garage tutorial, then four required worlds (The Pal, T-Sla, The Pad, The Red Tape) adapted from PayPal, Tesla, SpaceX, and DOGE (government efficiency). The closest licensed cousins are *Wario Land 4* (GBA: greedy collection, one gimmick per passage, boss as the gimmick's exam, treasure completionism, cartoon-villain energy) and *Super Mario Bros.* / *Super Mario World* (verb-first teaching, no walls of text, secret exits, world map as a toy, power-up as a verb change). It is a **real `.gba` ROM**, not an Onion SDL2 app. It runs offline on any GBA emulator; the owner's daily loop is mGBA on macOS, then copy-to-SD for the Miyoo Mini Plus.

The game is a **parody / unofficial fan cartoon-biography**. It is not a documentary, not an endorsement, and not a deepfake of private people. Public-figure satire is fair; cruelty and trademarked logos as HUD chrome are not. Original chiptune only.

---

## Background & Motivation

### Current state

The GitHub repo is empty except `README.md`. There is no engine, no ROM, no art. The sibling product Automagica solved a different problem (LLM-evolving RPG on Cortex-A7 with Wi-Fi). Copying that architecture would produce the wrong binary for the wrong CPU.

### Why a real GBA ROM

The owner asked for `.gba` so the game runs on GBA emulators, especially the Miyoo Mini Plus with Onion OS. That constraint is the product:

- The GBA is a solved, boring-reliable target on Onion: verified system, `Roms/GBA/`, `.gba` extension.
- Integer 2× (480×320, letterboxed on 640×480) is a **Tweaks / RetroArch setting**, not guaranteed as the factory default — some Onion GBA scalers stretch 240×160 to 640×480 (fat 4:3). Design HUD for both.
- A native Onion SDL2 app (Automagica's path) would use the Mini Plus's 640×480 panel and Cortex-A7, but would **not** be a GBA game, would not run in mGBA, and would not run on other GBA emulators or flash carts.
- The GBA's limits (128 sprites, ~960 OBJ pixels/scanline, 32 KB IWRAM, 96 KB VRAM, no FPU) are the same limits *Wario Land 4*, *Mario vs. Donkey Kong*, and *Klonoa: Empire of Dreams* shipped under. That is the craft school.

### Pain this design is solving

| Pain | Why it matters |
|---|---|
| Empty repo, no toolchain | First PRs must produce a `.gba` that boots on mGBA **and** Onion, or the project is vapor. |
| Scope of "Elon's whole life" | A 32 MB ROM and a year of art still cannot documentary every company. Worlds are gimmick-passages, not Wikipedia. |
| Homebrew that only works on desktop mGBA | Onion's default GBA core and save autodetection have known homebrew traps (save-type strings, BIOS, SRAM init). Design for the device first. |
| "Juicy platformer" with no numbers | Feel is a spec. Untuned gravity on a 240×160 screen feels like ice or glue. |
| Likeness / trademark | Shipping a living-person caricature plus Tesla/SpaceX/PayPal/Doge marks without a legal frame is how fan games die. |

---

## Goals & Non-Goals

### Goals (v1 = vertical slice, then content)

1. Boot a `.gba` on mGBA (macOS) and on Miyoo Mini Plus / Onion OS (default GBA core) with no special patches.
2. Play **hub + Zip2 garage `0-1` + World 1 stage 1-1 + 1-Boss**. End of 1-1 has a **boss door** that is **unlocked in the slice ROM** and **locked until 1-4 in the full game** (see Unlock graph).
3. Elon run / jump / stomp at **60 fps**, 1-frame input, Feel Spec values (below) as the starting tune.
4. Collect Doge coins that **sing** (pitch-up streak + juice). Optional **4 seals per stage** (jewel analog). Seals do **not** gate the next stage.
5. Save to SRAM (32 KB): world unlocks, Doge totals, seals, ranks, options. Survives Onion Game Switcher + `.srm`.
6. World map hub (Elon's desk / career corkboard) as a toy, not a menu. Polaroids use **parody names**.
7. Original chiptune. No Nintendo samples, no licensed pop, no Kabosu photograph.

### Non-goals (v1)

- Native Onion SDL2 / C11 client, cloud AI, `XAI_API_KEY`, Railway, Wi-Fi.
- On-device LLM, image gen, or any network call.
- Godot / Unity / gbajs as the runtime.
- Full 6–8 world campaign before the slice is fun.
- Rumble, RTC, wireless adapter, e-Reader.
- Documentary accuracy, real logos, real private faces, "pedo guy" or any cruel personal attack.
- Mode 7 overworld, 3D, affine **backgrounds** as the default renderer (affine **OBJ** is the juice path; Mode 1 affine BG is a post-slice budget, not v1).
- Wario-style body transformations (“Flat Elon” etc.). World gimmicks are items/verbs, not morphs.
- Ladders / climb.
- Doge as an on-screen follower (coin only in v1).
- Selling the ROM (itch paid) without counsel. Default distribution: free GitHub Release.

### Hard runtime bans

| Banned | Reason |
|---|---|
| `float` / `double` in gameplay | GBA has no FPU; software float is too slow. Use `bn::fixed` (20.12). Host-side `constexpr` ratios only. |
| Heap in the per-frame gameplay loop | Butano heap is EWRAM and slow. `bn::vector<T, N>` / static pools. |
| Exceptions | Butano STL has none. |
| Nintendo audio / Mario samples | Copyright. Compose original. |
| Official Tesla / SpaceX / PayPal / X / US government logos **or those wordmarks on polaroids / HUD / filenames** | Trademark. Parody names + original tiles. |
| Kabosu / official Dogecoin wordmark as the coin sprite | Photo copyright + marks. Original Shiba-inspired coin. |
| Automagica architecture | Wrong product. |

---

## Key Decisions

**K1. Real `.gba` ROM, not a native Onion app.**  
The brief is explicit. Honor it. The Miyoo is a *playback device*, not the engine. Trade-off analysis is in Alternatives.

**K2. Engine: Butano (C++23 since 18.0.0), pinned as a git submodule at 21.8.0 (3 Aug 2026), built with devkitARM on macOS.**  
Rationale in Engine Choice. Do not write a custom engine. Do not use libtonc as the game framework (Butano already sits on Tonclib). Wonderful Toolchain: skip for v1 (Butano getting-started still points macOS owners at a Linux VM or devkitARM; WT wiki now lists macOS 26 Apple Silicon as an advanced path — still not the daily driver).

**K3. Genre: *Wario Land 4* hybrid — side-scrolling platformer + light in-stage exploration, one gimmick per world, boss as the gimmick's exam.**  
Not a pure speedrun Mario. Not a top-down RPG. Not a Metroidvania. **No body-morph transformations.** Gimmicks are world-local verbs (R grab/throw, L world-tool).

**K4. Four required worlds + Zip2 as tutorial `0-1` + secret Bird App + xAI closet postgame (always ships).**  
Worlds: The Pal, T-Sla, The Pad, The Red Tape. Garage is a tutorial stage, not a fifth world. Bird App is secret. **xAI closet always ships** even if the ROM exceeds the ~8 MB *Wario Land 4* target (hard cap remains 16 MB). A sixth *full* world does not ship in v1. **Resolved O2, 2026-08-26.**

**K5. Lives economy: infinite continues, no game-over gate, S/A/B/C rank per stage from time + Doge + seals.**  
Classic 3-lives Mario punishes handheld sessions. Wario Land 4 already dropped lives for hearts + restart-stage.

**K6. Physics: `bn::fixed` (Butano default **20.12**, 12 fractional bits, 1/4096 px).**  
Not 8.8. Stick to one representation in player, camera, enemies, pickups.

**K7. Save type: SRAM 32 KB, with the GBATEK ID string `SRAM_Vnnn` embedded word-aligned in the ROM.**  
Two **256-byte** ping-pong slots at SRAM offsets **0 and 256** (`sizeof(SaveFile) == 256`, `alignof == 4`). Acceptance: mGBA **and** Onion gpSP create a 32 KB `.srm`. If gpSP ignores literal `nnn`, switch the string to `SRAM_V113` and re-test. `tools/check_sram_string.py` greps the **built `.gba`**, not the `.cpp`.

**K8. Video: default **Mode 0 + affine OBJ**. Affine *backgrounds* need Mode 1 or 2 — not v1.**  
Mode 0 = four regular (text) BGs, **zero affine BGs**. Affine **sprites** (32 OAM matrices) work in Mode 0 and are what squash/stretch Elon and a rotating boss sprite actually need. A Mode 1 hangar (BG0+BG1 regular, BG2 affine, no BG3) is a **post-slice** budget: steal the HUD layer or parallax, never the play layer. Bitmap modes 3–5 cut OBJ **tile** VRAM to 16 KB (indices 512–1023); OAM is still **128** sprites — the “64 sprites” line is a myth.

**K9. Audio: Maxmod DirectSound music (`.it`/`.xm`) at **16 kHz mono**; SFX as 8-bit PCM WAV **at the mix rate** (16 kHz), ≤1 s; DMG off in v1.**  
Stereo is `BN_CFG_AUDIO_STEREO`; Butano docs: mono reduces CPU. gpSP crackle → drop to `BN_AUDIO_MIXING_RATE_13_KHZ` before cutting sprites. Not “DS” as in Nintendo DS.

**K10. Level pipeline: Tiled `.tmx` → owned `tools/tmx2bn.py` → Butano regular-bg BMP/JSON + `_col.bin` + `_ent.bin`.**  
Contract is in Level format. Do not depend on Kekun/butano-tiled. butano-ldtk is a future option, not v1.

**K11. Tone: affectionate roast, PG-13, public-figure caricature, composite NPCs.**  
Not a hagiography. Not a hit piece. No chainsaw-as-win-condition staging. **Resolved O1, 2026-08-26 — locked.**

**K12. Frame rate: 60 fps hard (GBA is 59.7275 Hz; treat as 60). If a scene cannot hold 60, cut particles, then off-screen coins, not the player.**

**K13. Elon is the playable character. Hair is the silhouette read. Doge is the coin only in v1** (closes O4). Never the protagonist. No follower sprite.

**K14. No official endorsement. v1 polaroids, stage titles, collectibles, and map filenames use parody names.**  
Real names live in this document as the historical map. Title-screen disclaimer names the real entities so the parody is pointed, not confusing as to source. Distribution: **GitHub Releases, free.** No paid itch without counsel. **Resolved O8, 2026-08-26.**

**K15. Input (frozen for the slice).**

| Button | Action |
|---|---|
| D-pad | Move. Horizontal wins on diagonal. |
| **A** pressed | Jump (coyote / buffer). |
| **A** held | Variable jump (see Feel Spec). Not grab. |
| **A** released while rising | Cut jump velocity. |
| **B** held | Run. |
| Down+A (air, `vy > 0`) | Stomp. |
| **R** pressed | Grab / throw payment orb (World 1 gimmick). |
| **L** pressed/held | World tool (T-Sla ignite, The Pad hop-burn, The Red Tape cut). Unused in Zip2 / 1-1. |
| Start | Pause (write SRAM). |
| Select | Debug overlay in debug builds; nothing in release. |

Can jump while holding an orb. Can grab in air. Drop orb on hurt (O6: world-local). Throw is R again, facing direction, one ricochet.

---

## Hardware & Toolchain

Sources: Nintendo AGB Programming Manual v1.1; Tonc hardware chapter ([gbadev.net/tonc/hardware.html](https://gbadev.net/tonc/hardware.html)); GBATEK memory map; GBATEK LCD OBJ; Onion 4.3 emulator docs.

### GBA numbers (do not invent others)

| Resource | Value |
|---|---|
| CPU | ARM7TDMI, **16.78 MHz** (2^24 Hz), ARM 32-bit / Thumb 16-bit |
| LCD | **240×160**, 15-bit RGB (`xbbbbbgggggrrrrr`), **59.7275 Hz** (280896 cycles/frame) |
| IWRAM | **32 KB**, 32-bit bus, 1/1/1 cycles — stack + hot code. Butano already occupies much of it; log `bn::memory::used_static_iwram()` at boot. |
| EWRAM | **256 KB**, 16-bit bus, 3/3/6 cycles — heap, scene objects, collision (`BN_DATA_EWRAM`) |
| VRAM | **96 KB** @ `0x06000000`. Mode 0: 64 KB BG + 32 KB OBJ |
| PALRAM | **1 KB**: 256 BG colors + 256 OBJ colors, or 16×16-color banks each |
| OAM | **1 KB**: **128** OBJ, **32** affine matrices — **all video modes** |
| OBJ sizes | 8×8 … 64×64 (square / wide / tall table, Tonc) |
| Scanline OBJ budget | **1210** cycles/line default (`304*4-6`), **954** if HBlank-free (`240*4-6`); normal OBJ `n` cycles per width-n; affine `10+2n` |
| ROM | max **32 MB**, 16-bit bus, 5/5/8 wait. Typical commercial: 4 / 8 / 16 / 32 MB. *Wario Land 4* No-Intro = **8,388,608**. GBATEK: *F-Zero* and *Super Mario Advance* shipped as **4 MB** carts. |
| Save | SRAM **32 KB** typical (region max 64 KB @ `0x0E000000`, 8-bit bus); Flash 64/128 KB; EEPROM 512 B / 8 KB. **No save-type byte in the header** — emulators scan for `SRAM_Vnnn` / `EEPROM_Vnnn` / `FLASH_Vnnn` ([GBATEK Cart Backup IDs](http://problemkaputt.de/gbatek-gba-cart-backup-ids.htm)). Literal `nnn` is what GBATEK tells non-SDK tools to use. |
| Sound | 2× DirectSound DMA + 4 GB (DMG) channels |
| Input | D-pad, A, B, L, R, Start, Select |

**Default renderer: Mode 0.** BG0–BG3 regular. Affine OBJ allowed. No affine BG.

**Do not use Modes 3–5 for gameplay.** They cut OBJ tile VRAM to 16 KB. OAM remains 128.

### Miyoo Mini Plus + Onion OS

| Item | Fact | Implication |
|---|---|---|
| Panel | 3.5" **640×480** IPS, 4:3 (SSD202D dual Cortex-A7, 128 MB) | GBA 240×160 is 3:2. Integer **2× = 480×320**. Letterbox: 80 px left+right, 80 px top+bottom **when integer scale + keep aspect is on**. |
| Scaler | Onion GBA often **stretches** to 640×480 (non-integer, fat 4:3). Integer scale is a Tweaks / RetroArch / GLO **setting**, not every install's default. | HUD in a **224×144** safe rect (8 px inset). Playtest both stretch and integer. Document: Tweaks or RetroArch video → integer scale, keep aspect. |
| Onion GBA (docs 4.3) | Verified. Cores: **lr-gpsp, lr-mgba (default in 4.3)**, lr-meteor, lr-mednafen-gba, lr-vba_next. Folder `Roms/GBA/`. Ext `.gba .bin .zip .7z`. | Ship uncompressed `.gba`. |
| Default core drift | Onion 4.3 docs: mGBA default. Onion PR [#1721](https://github.com/OnionUI/Onion/pull/1721) (merged 22 Dec 2024) made **gpSP** default in later `main`, with mGBA→gpSP save migration. | Test **both**. SRAM + `SRAM_Vnnn` is the intersection. |
| BIOS | `BIOS/gba_bios.bin` **required for gpSP**, optional for mGBA ([Onion GBA page](https://onionui.github.io/docs/emulators/gba)). Common dump MD5 `a860e8c0b6d573d191e4ec7db1b1e4f6`. **Do not ship BIOS.** | README: “place your own dump.” |
| Saves | Community/Onion layout: `.srm` in `Saves/CurrentProfile/saves/[CORENAME]/`, named like the ROM. **Path spelling unverified on a real SD — confirm on the owner's card before treating as gospel.** `.sav` does **not** work in gpSP (#1721 comments). Cores: `mGBA`, `gpSP`. | In-game save writes the 256-byte slot immediately. |
| Game Switcher | [#1815](https://github.com/OnionUI/Onion/issues/1815): Switcher historically `killall -9 retroarch` before `.srm` flush. **Fixed** later (PR #1819 / `6213086`: SIGTERM + 5 s, then SIGKILL). | Checkpoint writes stay (older 4.3 + belt-and-suspenders). Testers on 4.3: quit via RetroArch **Quit**. |
| RTC / rumble | Mini Plus RTC is revision-dependent; Onion fakes RTC by adding hours on boot. GBA rumble is cartridge GPIO. | Do not require RTC or rumble. |
| Timing | gpSP is less accurate than mGBA. | `bn::core::update` only. No custom HBlank renderer in v1. |

**Boring-reliable ROM rules (Onion):**

1. Mode 0, regular BGs, affine OBJ only, SRAM, `SRAM_Vnnn` in the image.
2. No EEPROM. No FLASH1M. No RTC GPIO.
3. First boot: `bn::sram::clear(512)` of the two save slots, then write an empty valid slot. Magic `0x444F4745` (`DOGE`).
4. Do not require BIOS for correctness. Do not crash if BIOS is present.
5. Hold 60 fps on gpSP: **frameskip 0**, Select+L meter ≥ 59, no audio crackle. If crackle, 13 kHz mix before dropping sprites.

### Desktop iteration loop (the owner can actually run this)

```
# once
# install devkitPro gba-dev + python3 + mGBA
# clone butano 21.8.0 as third_party/butano

cd /Users/robertgaray/orca/the-doge-bag
make -j"$(sysctl -n hw.ncpu)"
open -a mGBA the-doge-bag.gba          # or: mgba-qt the-doge-bag.gba

# device (owner with the Mini Plus — a Mac-only engineer is not the Onion gate)
cp the-doge-bag.gba /Volumes/<SD>/Roms/GBA/The\ Doge\ Bag.gba
# eject, insert in Miyoo
# Games → GBA → SELECT → Refresh all roms → launch
# GLO / Y to switch mGBA ↔ gpSP
```

Device checklist is in Testing. **Onion acceptance is owned by whoever has the Mini Plus.** PR1 can merge on mGBA-only; the slice (PR11) cannot.

### Toolchain pin

| Piece | Pin |
|---|---|
| Host | macOS, `/bin/zsh` |
| Cross | **devkitARM** via [devkitPro Getting Started](https://devkitpro.org/wiki/Getting_Started), group `gba-dev` (all members). Default prefix `/opt/devkitpro`. |
| Engine | **Butano 21.8.0 (3 Aug 2026)** git submodule `third_party/butano`. Docs: [gvaliente.github.io/butano](https://gvaliente.github.io/butano/). C++23 since 18.0.0. |
| Python | 3.x on PATH (`PYTHON := python3` in Makefile; template ships `python`). |
| Editor | Tiled 1.10+ for maps; Aseprite or Usenti/GIMP (indexed BMP, **no color-space chunk**) for sprites. |
| Music | OpenMPT for `.it`/`.xm`. |
| Not v1 | Wonderful Toolchain; BlocksDS (NDS). |

---

## Engine Choice

### Recommendation: **Butano**

Butano is a high-level C++ engine on top of Tonclib, Universal GBA Library, agbabi, stdgba, and Maxmod ([README](https://github.com/GValiente/butano), zlib). It is the 2024–2026 default for "I want to ship a GBA game, not a graphics demo."

What we actually get:

- `bn::sprite_ptr`, regular/affine BGs, `bn::sprite_text_generator`, mosaic, blending, windows, HDMA helpers.
- `bn::fixed` = `fixed_t<12>` (20.12).
- Asset pipeline: drop BMP+JSON in `graphics/`, IT/XM/WAV in `audio/`, headers appear in `build/`.
- `bn::sram::read/write`, `clear(int bytes)`, `write_offset(data, offset)`. Sized 32 KB.
- `bn::core::update()` vblank; asserts + emulator logging + profiler.
- No heap in the engine's own sprite/BG handles (RAII + shared ownership). Custom STL (ETL-like) **without exceptions**.
- Two complete sample games in-tree (Butano Fighter itch zip ~1.7 MB; Varooom 3D).
- Build suffixes: `*.bn_iwram.cpp` (IWRAM ARM), `*.bn_ewram.cpp`, `*.bn_noflto.cpp`.
- Active 2026 changelog (21.x).

**Coordinates (Butano FAQ, do not ignore):** sprite **and** background positions are relative to the **center of the screen**. `(0, 0)` is the middle of 240×160, not the top-left. `top_left` helpers exist and are slower — gameplay does not use them. See Feel Spec diagram.

**IWRAM (Butano FAQ):** `BN_CODE_IWRAM` on the **declaration is not enough**. The definition must live in a `*.bn_iwram.cpp` file so the build places ARM (not Thumb) in IWRAM. Do not qualify anything until the profiler says so. Log `used_static_iwram` in PR1. IWRAM is 32 KB **including Butano**.

### Why not the others

| Option | Verdict |
|---|---|
| **libtonc / Tonc** | Best documentation in the scene ([Tonc](https://gbadev.net/tonc/)). C, not a game engine. Use Tonc as the *textbook*, Butano as the *engine*. |
| **Custom engine on libgba** | 6–12 months before a camera and a coin. Kills the vertical slice. |
| **libseven / gba-hpp** | Modern C replacements. Still not an engine. |
| **Godot-export-to-GBA** | **Myth.** There is no supported Godot → `.gba` exporter that produces a Mode-0 ROM gpSP will run. |
| **gbajs / gbajs2** | A **JavaScript GBA emulator**, not a game toolkit. |
| **Wonderful Toolchain + raw C** | Skip for v1 on this owner's Mac. |

**Hard rationale:** the owner wants a *great game*, not a GBA hello-world résumé. Butano's cost is C++ compile times and "don't fight the engine." PR1 is a bootable ROM in **2–3 days if devkitARM is already installed**, not a quarter — the **slice** is the quarter.

---

## Gameplay Design (what we steal)

### Super Mario Bros. / Super Mario World — verb-first teaching

Miyamoto on 1-1: they simulated what the player would do and packed "jump, stomp, ?-block, mushroom ≠ Goomba" into the first screens, with **no text** ([IGN interview coverage](https://www.ign.com/articles/miyamoto-explains-how-super-mario-bros-world-1-1-was-created)). 1-1 was built *after* harder levels so the team knew which skills to teach. Goomba replaced Koopa as the first enemy because stomp-then-kick was too many verbs.

**Rules we copy:**

1. **One new verb per stage, taught in a safe pocket, practiced, twisted, examined.** Introduce / practice / twist / exam inside a single stage.
2. **Power-up changes the verb, not a stat stick.** Flamethrower / hop-burn / tape-cut change collision or movement, not +10% damage. **No morphs.**
3. **World map is a toy.** Secret path to The Bird App.
4. **Fair death.** You can point at the spike. Spikes = **1 heart + knockback**, not instant kill, unless a tile is explicitly `instant` (none in Zip2 / 1-1). Checkpoints are frequent.
5. **Coins that sing.** Consecutive coins pitch up. 100 Doge → **a heart refill + rank bump**, not a lives economy.

### Wario Land 4 (GBA) — the cousin

Structure ([GameSpot review](https://www.gamespot.com/reviews/wario-land-4-review/1900-2831796/), MarioWiki, StrategyWiki):

- Hub pyramid, four themed passages + entry + golden.
- Each stage: find **4 jewel pieces** + **Keyzer** (unlocks next) + optional CD.
- Hit the frog switch → **timed escape** back to the portal.
- Passage boss once all jewels are in.
- Transformations are **level keys**, not loadout.
- Tone: greedy cartoon antihero.

**What we take:** hub, 4-seal + optional CD analog, one gimmick per world, boss as exam, completionist loop.  
**What we drop:**

- **Keyzer-style gating is gone for good.** Beating a stage unlocks the next. Seals are optional (rank + extra room).
- Frog-switch timed escape is **optional S-rank only** (locked O3, 2026-08-26), not the only clear.
- Body transformations. Our gimmicks are R/L verbs.

### Other GBA excellence (steal camera, juice, structure — not IP)

| Game | Steal |
|---|---|
| *Mario vs. Donkey Kong* | Toybox juice, 4-color-readable silhouettes, puzzle-platform cadence. |
| *Kirby & the Amazing Mirror* | Hub of hubs, generous health. |
| *Metroid Fusion* | Corridor camera, boss as ability exam, **camera-room doors** (Alternative 6). |
| *Aria of Sorrow* | Menu that does not pause the *feel* of the world. |
| *Klonoa: Empire of Dreams* | Camera slightly ahead; grab-and-throw as The Pal verb (**R**, not A). |

### Difficulty & death

- Hit → **8 frames hit-stop** (sim frozen, **including** the invuln clock) → then knockback + **90 frames** invuln. Mosaic **on Elon's OBJ only** (2 px, 6 frames), never whole-screen.
- Spikes / walkers: **1 heart**. Empty hearts → respawn at last checkpoint. Doge collected since that checkpoint reset; seals already banked at a checkpoint stay.
- Zip2 walker: stomp or take 1 heart (you can “die once” if you had 1 heart — not an instant kill).
- No game-over screen that dumps to title. Continue is instant.
- Rank S/A/B/C on the results card. **Starting tune** (par time is filled per stage once the room exists; PR12 freezes the table):

| Rank | Time | Doge | Seals | Hits |
|---|---|---|---|---|
| **S** | ≤ par | ≥ 80% | 4/4 | 0 |
| **A** | (any) | ≥ 80% | 4/4 | any, **or** ≤ par and 3/4 seals |
| **B** | (any) | ≥ 50% | ≥ 2 | any |
| **C** | cleared | — | — | — |

  Evaluate top-down (first match). S unlocks the world's extra room.

---

## Feel Spec

Starting values for an engineer to type in. **Playtest on the Miyoo.** These are not sacred. They *are* the first commit of `src/game/feel.hpp`.

GBA frame = **1/59.7275 s ≈ 16.74 ms**. Spec talks in **frames** and **pixels**. All positions/velocities are `bn::fixed` (20.12). **Do not construct `bn::fixed` from a runtime `float` on ARM.** Use integer ratios; the `constexpr` ctor may run on the host.

### Coordinate convention (one origin)

```
Butano screen: (0,0) = CENTER of 240×160
               x+ right, y+ down
               visible x ∈ [-120, +120), y ∈ [-80, +80)

World: same units. Map center is world (0,0).
Player _pos = FEET (world).
Sprite pivot (Butano) = sprite center.
  sprite.set_position(_pos.x(), _pos.y() - 16)   // 32×32 sprite; feet at _pos
Hitbox relative to _pos (not "sprite center"):
  x = _pos.x() + box_ox, y = _pos.y() + box_oy
  box_ox = -6, box_oy = -22, box_w = 12, box_h = 22
  → 12×22 box standing on the feet.

Camera (Butano): camera (cx, cy) places world (cx, cy) at screen center.
  target = player._pos + (facing * cam_lead, fall_lead)
  lerp toward target; dead zone around player in screen space.
  Then **clamp** so the 240×160 view ⊆ the room (regular BGs wrap; do not use wrap as a feature).
    |cx| ≤ map_w/2 − 120,  |cy| ≤ map_h/2 − 80
    256×256 room: |cx| ≤ 8, |cy| ≤ 48
    512×256 room: |cx| ≤ 136, |cy| ≤ 48
  Clamp wins over lead (drop lead near edges). Optional: 8 px transparent BMP border; gameplay still clamps.
```

```mermaid
flowchart LR
  tiled["Tiled px top-left of map"] --> conv["tmx2bn stores Tiled px"]
  conv --> rt["Runtime: wx = tx - map_w/2; wy = ty - map_h/2"]
  rt --> feet["_pos feet"]
  feet --> spr["sprite (0,-16) from feet"]
  feet --> box["hitbox ox=-6 oy=-22"]
  feet --> cam["camera target = feet + lead"]
```

### Jump model (one path)

No overlapping “systems.” Order every airborne frame. **`_cut` is a latch** (not “A up” every frame).

0. **Land:** `_cut = 0`; `_hold = 0`.
1. **Start jump** if (A pressed this frame **or** `_buffer > 0`) **and** (`grounded` **or** `_coyote > 0`): `vy = jump_vel`; `_hold = jump_hold_max`; `_cut = 0`; consume coyote + buffer.
2. **Hold:** if A held **and** `_hold > 0` **and** `vy < 0`: `_hold--`. Do **not** apply `jump_vel_cut`.
3. **Release cut (edge, once):** if `!_cut` **and** A not held **and** `vy < 0`: `vy *= jump_vel_cut`; `_hold = 0`; `_cut = 1`. **Never cut when `_cut`.** (A still-rising cut applied every frame would exponentially decay `vy`.)
4. **Gravity:** if `abs(vy) < apex_window` use `grav_apex`, else `grav`. Clamp `vy ≤ fall_max`.
5. Stomp bounce is `stomp_vel` (not a second jump model).

Tap-jump: press frame starts the jump (A is held that frame); the next frame with A up applies **one** cut → short hop (~1 tile). Hold 12 frames then apex hang → ~43 px (**2 tiles** comfortable, **not** a 3-tile vertical). Full-arc: never release until `vy ≥ 0` (no cut).

**“3-tile gap is fair” means 48 px HORIZONTAL.** At walk (1.25 px/f, hang ~38 f) ≈ 47.5 px — teach-run gap. At run ≈ 76 px. A 3-tile *vertical* gap is **not** jumpable (43 < 48).

```cpp
// src/game/feel.hpp
#pragma once
#include "bn_fixed.h"

namespace feel {

using fx = bn::fixed;

// Horizontal (ratios: no runtime float)
constexpr fx walk_speed      = fx(5) / 4;        // 1.25 px/f  ~75 px/s
constexpr fx run_speed       = fx(2);            // 2.00 px/f  ~119 px/s  hold B
constexpr fx accel_ground    = fx(737) / 4096;   // ~0.180
constexpr fx accel_air       = fx(369) / 4096;   // ~0.090
constexpr fx friction_ground = fx(901) / 4096;   // ~0.220
constexpr fx friction_air    = fx(123) / 4096;   // ~0.030
constexpr fx skid_boost      = fx(328) / 4096;   // ~0.080

// Jump / gravity  (y+ down)
constexpr fx jump_vel        = fx(-18637) / 4096; // ~-4.55
constexpr fx jump_vel_cut    = fx(1843) / 4096;   // ~0.450  multiply vy on release
constexpr fx grav            = fx(983) / 4096;    // ~0.240
constexpr fx grav_apex       = fx(491) / 4096;    // ~0.120
constexpr fx apex_window     = fx(2253) / 4096;   // ~0.550
constexpr fx fall_max        = fx(19661) / 4096;  // ~4.80
constexpr int coyote_frames  = 6;                 // ~100 ms  — int, not fx
constexpr int buffer_frames  = 8;                 // ~134 ms
constexpr int jump_hold_max  = 12;

// Juice
constexpr int landing_lag    = 2;
constexpr int hitstop_frames = 8;   // freezes sim INCLUDING invuln tick
constexpr int invuln_frames  = 90;  // starts after hit-stop
constexpr int squash_land_fr = 4;   // affine OBJ
constexpr int stretch_jump_fr= 3;

// Camera (world px; Butano camera origin = screen center)
constexpr fx cam_lead        = fx(28);
constexpr fx cam_lead_y      = fx(12);
constexpr fx cam_lerp        = fx(491) / 4096;    // ~0.12
constexpr fx cam_dead_x      = fx(16);
constexpr fx cam_dead_y      = fx(10);
constexpr int cam_shake_hit  = 3;
constexpr fx cam_shake_amp   = fx(1);

// Combat / collect
constexpr fx stomp_vel       = fx(-10240) / 4096; // -2.50 == jump_vel * 0.55
constexpr int coin_magnet_px = 12;
constexpr int coin_sing_max  = 8;
constexpr int checkpoint_auto= 1;

// Elon 32×32 sprite; _pos = feet; box relative to _pos
constexpr int sprite_w       = 32;
constexpr int sprite_h       = 32;
constexpr fx box_w           = fx(12);
constexpr fx box_h           = fx(22);
constexpr fx box_ox          = fx(-6);
constexpr fx box_oy          = fx(-22);
constexpr fx sprite_from_feet_y = fx(-16); // add to _pos.y for set_position
constexpr fx orb_speed          = fx(5) / 2;      // 2.50 px/f throw
constexpr int orb_ttl           = 90;

} // namespace feel
```

**Tune notes:**

- Walk 1.25 / run 2.00 → full-screen run in **120 frames (~2.01 s)**. Mario-Advance-ish, not Celeste-fast.
- Jump height ≈ `v²/2g` = 4.55² / 0.48 ≈ **43 px (~2.7 tiles)** before apex hang.
- Coyote 6 / buffer 8 is an action-platformer window (generous for a handheld D-pad).
- Floaty on Miyoo → `grav` toward 0.28, `jump_vel` toward −4.30, before touching coyote.
- Sticky → lower `friction_ground`, raise `accel_ground`.

**Input poll:** `bn::keypad` every frame *before* physics. Jump on **pressed**. No software debounce.

---

## World / Story

Cartoon-biography. Elon is the playable character. Real events are **adapted into gimmicks**, not reenacted. Sources for facts: Britannica; [CNN Fast Facts](https://www.cnn.com/world/elon-musk-fast-facts); contemporaneous news cited per world. Isaacson *Elon Musk* (Simon & Schuster, 12 Sep 2023) is background reading; this spec does not depend on unverified chapter titles.

**Framing device.** A corkboard over a desk: Polaroids with **parody captions**, a Doge sticker, a flamethrower receipt, a “the bird is freed” sticky. Walking the map is walking the career. The narrator is a **Doge** (optional barking one-liners, 28 characters max, no lore dumps). Coin only on-screen in v1.

**In-game name map (v1 art / filenames / HUD):**

| Spec / history | Polaroid / stage title | Filenames |
|---|---|---|
| Zip2 garage | The Garage | `0_1_garage.tmx` |
| PayPal / X.com | **The Pal** | `1_1_lobby.tmx` … `1_b_board.tmx` |
| Tesla | **T-Sla** | `2_1_garage.tmx` … |
| SpaceX | **The Pad** | `3_1_pad.tmx` … |
| DOGE (gov) | **The Red Tape** | `4_1_forms.tmx` … |
| Twitter / X | **The Bird App** | `s_1_timeline.tmx` |
| xAI | **The Closet** | `p_1_closet.tmx` |
| Jewel analog | **Seals** (not “blue checks”) | |
| Bird mini-boss | **The Seal Hydra** | |
| Stainless wedge secret | **the wedge** (not “Cybertruck”) | |
| T-Sla 2-4 | **Four Lines** (not “S3XY”) | |

### World count vs ROM

| Content | Stages | Est. compressed BG+sprites | Notes |
|---|---|---|---|
| Hub + Garage `0-1` | 1 | 200 KB | Tutorial |
| W1 The Pal | 4 + boss | 900 KB | Required |
| W2 T-Sla | 4 + boss | 1.0 MB | Required |
| W3 The Pad | 4 + boss | 1.1 MB | Mode 0; Mode 1 hangar post-slice |
| W4 The Red Tape | 4 + boss | 900 KB | Required |
| Secret: Bird App | 2 + mini-boss | 400 KB | Unlock: 4 S-ranks **or** desk sticky |
| Postgame xAI closet | 1 | 200 KB | **Always ships** (O2, 2026-08-26) |
| Shared (player, HUD, UI, audio) | — | 1.5–2.0 MB | |
| **v1 target** | | **~8 MB** | *Wario Land 4* size; xAI may push over |
| Hard cap | | **16 MB** | Still fine on Onion |

**Vertical slice ships: hub + `0-1` Garage + W1-1 (room chain) + boss door → 1-B + HUD + save.** That is already a game.

### Unlock graph

Keyzer-style “find the ghost key” is **gone**. Seals never lock doors.

```mermaid
flowchart TD
  start[Desk] --> g[0-1 The Garage]
  g -->|clear| w11[1-1 Lobby]
  w11 -->|slice ROM: boss door open| boss[1-B The Board]
  w11 -->|full game| w12[1-2]
  w12 --> w13[1-3] --> w14[1-4] --> boss
  boss -->|clear| w2[W2 T-Sla 2-1]
  w2 --> w2b[2-B] --> w3[W3 The Pad]
  w3 --> w3b[3-B] --> w4[W4 The Red Tape]
  w4 --> w4b[4-B]
  w4b -->|clear| xai[The Closet xAI postgame]
  deskEgg[Desk sticky / 4 S-ranks] --> bird[Bird App]
```

- Beat previous **stage** to unlock the next stage in that world.
- Beat the **world boss** to unlock the next world's 2-1 / 3-1 / 4-1.
- Beat **4-B** to unlock The Closet (xAI postgame). Always in v1.
- Slice `#ifdef SLICE_BOSS_DOOR` (or a `maps/1_1_lobby.json` flag `boss_door_unlocked: true`) opens 1-1 → 1-B.

### Hub — "The Desk"

- Tone: warm lamp, cork, sticky notes, a sleeping Doge (background tile, not an OBJ follower).
- Nodes: The Garage polaroid (always unlocked), then The Pal / T-Sla / The Pad / The Red Tape as they unlock. The Closet polaroid after 4-B.
- Toy: moving the cursor is a tiny walk; A enters; secrets behind the flamethrower **poster** (not the gun) and the 420 sticky.
- Collectible counter: Doge (lifetime) + seals per world as pushpins.

### Stage `0-1` — The Garage (tutorial) — **frozen for the slice**

**History (not on screen):** 1995, Elon and Kimbal Musk, online city guide / maps for newspapers. Lived in the office, showered at the YMCA. Compaq bought Zip2 in 1999 for about **$307 million**; Elon's share commonly reported ~**$22 million** (Britannica; CNN Fast Facts).

**Gimmick:** none. Verbs only: run, jump, stomp, coin, checkpoint, door.

**Teach in order (no text):**

1. Empty floor + a Doge coin at jump height (affordance).
2. Walking “404 spider.” Stomp or take 1 heart. Fair, not instant kill.
3. `?` crate with a heart. Path: crate, wall, bounce back to Elon.
4. Horizontal gaps (Feel Spec is source of truth): **first 36 px** (walk + coyote clears; 32–40 px band). **Second 48 px** (B-run exam — walk hang ≈ 47.5 px, so this is *not* walkable). Put the 36 px gap in room C and the 48 px exam in room D so D is not overcrowded with checkpoint + door.
5. Checkpoint flag (a “beta” floppy) — writes SRAM.
6. Door → results stub → desk.

**Size:** chain of **four 256×256 camera-rooms** (A walk/coin, B stomp, C ?-crate + 36 px gap, D 48 px run-gap + checkpoint + door). Not one 512×256 strip. Files: `0_1_garage_a.tmx` … `_d.tmx` + `maps/0_1_garage.json`.

**Palette:** CRT green/amber, beige cubicles, 1995 posters.  
**Collect:** 50 Doge, 1 optional “Yellow Pages” seal.  
**Boss:** none. The door is the exam.  
**Joke:** shower splash room, “FREE SOAP,” coin cluster. Water tiles = slow + splash SFX, not a swim state.

### World 1 — The Pal — **1-1 + The Board frozen for the slice**

**History (not on screen):** March 1999, Musk founds X.com. March 2000 merger with Confinity. 2001 rename to PayPal. September 2000 coup ousts Musk as CEO while he is on a flight. eBay acquires PayPal in **2002 for $1.5 billion**; CNN Fast Facts: Musk **$165 million**. Do not put dollar amounts on screen unless we need a gag; if we do, use **$165M**.

**Tone / tiles:** early-web blue, auction-yellow accents, server racks, “YOU'VE GOT FUNDS” banners. **No PayPal / eBay / X logos.**

**Gimmick / verb:** **R grab / R throw payment orbs.** 1-button. Hold while moving and jumping. Throw in facing direction, speed 2.5 px/f (`feel::orb_speed`). **In-flight object is `OrbFlight`** (not a Pickup): one ricochet off `solid` (invert the axis of penetration, `bounces++`), despawn when `bounces > 1` or `ttl == 0` (90 f). Hits `invoice` / `switch` / gavel (trigger + despawn) and stuns `enemy_bat` (despawn). **Held** orb: `_has_orb`, child sprite on Elon, no world entity. Pedestal is `Pickup::Orb`. Drop on hurt: spawn `Pickup::Orb` at feet (re-grabbable). World-local (O6).

**1-1 Lobby — room chain (pedagogy, not a 2-screen toy):**

| Room | Size | Lesson |
|---|---|---|
| A | 256×256 | **Introduce:** orb on a pedestal, dummy invoice 24 px away, no enemies. |
| B | 256×256 | **Practice:** three invoices at different heights. Coins in plain sight. |
| C | 512×256 | **Twist:** ricochet off a wall to hit a switch behind Elon. One bat. |
| D | 256×256 | **Exam:** two bats + a toll-gate that needs an orb. Then the **boss door**. |

Camera **stops at room doors** (Metroid-style; Alternative 6). Doors are 16×48 triggers; no streaming of one giant BG. tmx2bn emits one regular BG **per room** (fast 256/512 sizes). **Room graph** is the stage manifest (below), not an implicit header.

**1-2 … 1-4** (full game, not slice): content-bible quality, not mood. 1-2 merging corridors + orb. 1-3 auto-scroll plane, readable 90f switch timers (fail = 1 heart, not a void). 1-4 vertical paddle rooms; optional seal behind a **non-lethal** 1-minute bid clock.

**Boss: The Board — 3-phase script (slice).**

Arena: **one screen** 240×160. Table sprite 64×32 (or two 32×32). Gavel 16×16. Elon 32×32. No coins during the fight.

| Phase | HP | Script |
|---|---|---|
| 1 | 1 hit | Table telegraphs **40f** (palette flash + squash), slams L **20f**, rests **90f** with gavel exposed at +x. Player must throw orb into gavel. Miss = table idle, repeat telegraph. |
| 2 | 1 hit | Same, but slam direction alternates; one **fake 20f** flash before the real 40f. |
| 3 | 1 hit | Table splits into two 32×16 platforms (still regular OBJ, not affine BG). Gavel hops every 80f. Last hit. |

Not an HP sponge (exactly 3 orb hits). Joke: each hit prints “SYNERGY” as **BG tiles**, not extra OBJ text. Victory: table splits, Elon walks the “SOLD” paddle (animated BG) to results.

**World collectible:** **4 seals per stage** (jewel analog) + Doge.  
**Eggs (parody):** a tarp-covered 1-letter sign; a 12-key jingle that does nothing.

### World 2 — T-Sla (full game; not slice)

**History:** Tesla chairman 2004; CEO **October 2008**. 2008 “worst year” — Tesla and SpaceX both near death (BBC SXSW 2018: “skin of their teeth”). 2018 Model 3 “production hell”: parking-lot tent assembly to hit 5,000/week — cited Wired 22 Jun 2018, Bloomberg Businessweek 12 Jul 2018 (play-idea source; not a documentary beat). Stainless wedge body, windows broken on stage (2019 reveal). Short sellers as cultural antagonists.

**Gimmick:** conveyors (collision bits 3/4, ignored as solid until this world) + breaker stomps. **L** = Not-A-Flamethrower (short burst, cuts cable-ties). Verb, not DPS. **Locked O9, 2026-08-26:** this is the world-2 L-tool. The desk poster is a secret, not the gun.

**Stages (one-line until a later content bible):** 2-1 conveyor intro; 2-2 robots + breaker; 2-3 tent wind; 2-4 Four Lines; 2-B The Short Seller (conveyor → breaker → L on the valve). Health telegraph = descending tickers as **BG**, not a real stock chart widget.

**Collectible:** stainless panels (4/stage).  
**Eggs:** the wedge ramp; 420 crate; “funding secured” crumbly graffiti.

### World 3 — The Pad (full game; not slice)

**History:** SpaceX 2002. Falcon 1: three failures, fourth try **2008-09-28** first private liquid-fueled orbital rocket. NASA CRS ~**$1.6B** Dec 2008. Starman 2018. Hyperloop 2013 cameo.

**Gimmick:** **L** hop-burn (not A — A is jump). Limited fuel gems. Coupler platforms collide on red.

**Stages (one-line):** 3-1 wreckage teach; 3-2 coupler; 3-3 barge; 3-4 stack; 3-B mass tokens then barge land.

**v1 renderer stays Mode 0.** A Mode 1 affine hangar is post-slice (drop HUD BG).

### World 4 — The Red Tape (full game; not slice)

**History:** Dogecoin tweets; Department of Government Efficiency via EO **2025-01-20** reorganizing USDS → United States DOGE Service ([White House EO](https://www.whitehouse.gov/presidential-actions/2025/01/establishing-and-implementing-the-presidents-department-of-government-efficiency/)). Musk as **SGE ≤130 days**, senior advisor, **not** USDS administrator ([GAO-26-108403](https://files.gao.gov/reports/GAO-26-108403/index.html); left WHO May 2025 per that report). Public-institution satire, not a campaign ad.

**Gimmick:** **L** shears ribbons (`tape` tiles). Over-cutting drops marked floors. Exam is selective.

**Stages:** 4-1 teach cut vs leave; 4-2 130-day clock as **door schedule**, not a death timer; 4-3 recap stack; 4-4 **Scissors vs Shears** (safe scissors route / optional chaos shears for S-rank — **no chainsaw staging**); 4-B Titan: cut three binding ribbons, leave four floor-ribbons.

### Secret world — The Bird App

Unlock: desk sticky “the bird is freed” (close 2022-10-27; rebrand Jul 2023 — CNN Fast Facts) **or** 4 S-ranks.

**Gimmick:** 280-unit meter. Recharges **+2 per frame on ground**, **+0 in air**, spend **40** on L-dash / “post.” Mini-boss: **The Seal Hydra**. No named employees.

### Postgame — The Closet (xAI)

Founded July 2023 (CNN Fast Facts). **Always ships** (O2, 2026-08-26). One room of fake-solid tiles that look solid and aren't. Unlock: clear 4-B. Filename `p_1_closet.tmx`. Do not drop this room to hit an 8 MB target; the cap is 16 MB.

### Easter eggs (earned, PG-13)

**In:** Hyperloop capsule slide; Not-A-Flamethrower; “the bird is freed”; 420 crate; Doge tweet-bubbles (original art); “thanks I hate it” on the wedge ramp; Starship stack; Starman dummy (original suit); Four Lines palette swap; Burnt Hair perfume as a useless shop item; office shower; “funding secured” graffiti.

**Out of bounds:** “pedo guy”; sexual content; attacks on private individuals or children; real photographs of family; political campaigning as a win condition; Nazi jokes; chainsaw-as-ideology staging; anything that needs a content warning beyond PG-13 slapstick.

### NPCs (composites only)

| Name | Role |
|---|---|
| Doge | Narrator / coin face. Original drawing. Not a follower OBJ in v1. |
| The Board | World 1 boss. |
| The Short Seller | World 2 boss. |
| The Regulator | Optional hall NPC. Clipboard. |
| The Red Tape Titan | World 4 boss. |
| The Bird App | Place, not a person. |
| Co-founder | **Unnamed** beige sweater in The Garage if needed. No Kimbal, no Peter, no Parag. |

---

## Art Direction

- **240×160, pixel, 4bpp sprites by default** (16 palettes × 15 colors + transparent). Prefer 4bpp for Elon.
- **Elon silhouette:** round skull, **hair is the read** (a 3–4 px dark tuft from the right). Black tee, jeans. Eyes 2 px.
- **Doge coin:** 8×8 and 16×16, bronze, original Shiba. Not Kabosu. Shine every 12 frames.
- **World palettes (draft):** Garage CRT green; The Pal web-blue/gold; T-Sla white/orange; The Pad rust/teal then B&W; The Red Tape manila/grey + one red ribbon.
- **Readability > likeness.** *Wario Land 4* proportions.
- **Tiles:** 8×8, 16-color per world. Autotile in Tiled; converter explodes to unique 8×8 for grit.
- **Title:** “THE DOGE BAG” original lettering. **Disclaimer is baked into the title regular BG**, not `sprite_text_generator` (five lines would blow the OBJ budget). Max 8 decorative OBJ (Doge blink).

---

## Proposed Design

### Repo layout

```
the-doge-bag/
  Makefile                         # copy Butano template, then patch vars below
  README.md
  docs/DESIGN.md
  src/
    main.cpp
    save_id.bn_noflto.cpp
    game/
      feel.hpp
      scene.hpp                    # enum + EWRAM scene objects
      player.cpp / player.hpp
      camera.cpp
      level.cpp
      physics.cpp
      pickup.cpp
      enemy.cpp
      hud.cpp
      save.cpp
      scene_title.cpp
      scene_map.cpp
      scene_stage.cpp
      scene_results.cpp
      world_pal.cpp
      ...
    game/player.bn_iwram.cpp       # only after profiler; empty in v1
  include/
  graphics/
  audio/
  dmg_audio/                       # empty v1
  maps/
    0_1_garage.json              # stage manifest (room graph)
    0_1_garage_a.tmx … _d.tmx
    1_1_lobby.json
    1_1_lobby_a.tmx … _d.tmx
    1_b_board.json
    1_b_board.tmx
  tools/
    tmx2bn.py
    check_sram_string.py           # greps the-doge-bag.gba
    test_crc.py
  data/
  third_party/butano/
  build/
```

**Makefile:** copy [`butano/template/Makefile`](https://github.com/GValiente/butano/blob/master/template/Makefile) wholesale. Patch only:

```
TARGET          := the-doge-bag
LIBBUTANO       := third_party/butano/butano
PYTHON          := python3
SOURCES         := src src/game
INCLUDES        := include
GRAPHICS        := graphics
AUDIO           := audio
AUDIOBACKEND    := maxmod
DMGAUDIO        := dmg_audio
ROMTITLE        := THE DOGE BAG
ROMCODE         := TDBG
USERFLAGS       := -DBN_CFG_AUDIO_MIXING_RATE=BN_AUDIO_MIXING_RATE_16_KHZ
USERFLAGS       += -DBN_CFG_AUDIO_STEREO=false
EXTTOOL         := @$(PYTHON) -B tools/tmx2bn.py --build=$(BUILD) maps
```

`EXTTOOL` runs every build; `tmx2bn.py` must be **idempotent** (rewrite outputs only when inputs change). Do not hand-maintain a partial Makefile.

Save ID:

```cpp
// src/save_id.bn_noflto.cpp  — skip LTO so the string is findable
alignas(4) volatile const char SAVE_ID[12] = "SRAM_Vnnn"; // GBATEK literal nnn
```

Fallback if gpSP builds a 0-byte `.srm`: change to `"SRAM_V113"`.

### Runtime architecture

Not a general ECS. Typed pools + a scene enum. **Scene objects live in EWRAM** (`BN_DATA_EWRAM` or `unique_ptr` after `bn::core::init`) so they do not blow 32 KB IWRAM (Butano FAQ).

```mermaid
flowchart TB
  subgraph boot [Boot]
    init["bn::core::init()"]
    log["log used_static_iwram/ewram/rom"]
    savechk["Save::format_if_needed()"]
  end
  subgraph scenes [One active scene, EWRAM]
    title[Title]
    map[Desk map]
    stage[Stage]
    pause[Pause overlay]
    results[Results]
  end
  subgraph stage_loop [Stage 60 Hz]
    input[keypad]
    player[Player::update]
    enemies[Enemy pool cull sprites]
    pickups[Pickup pool cull sprites]
    phys[Physics tile AABB]
    cam[Camera lerp]
    hud[HUD BG0 no camera]
    vblank["bn::core::update()"]
  end
  init --> log --> savechk --> title
  title --> map
  map --> stage
  stage --> stage_loop
  stage -->|goal / boss door| results --> map
```

### Concrete C++ types

```cpp
class Player {
public:
    enum class State : uint8_t {
        Idle, Run, Jump, Fall, Hurt, Hold, Throw, Cut, Burn, Ignite
        // no Transform, no Climb
    };
    void update(const CollisionMap& map);
    bn::fixed_rect hitbox() const; // from _pos + box_*
    bn::fixed_point feet() const { return _pos; }

private:
    bn::fixed_point _pos;     // FEET, world / Butano-center space
    bn::fixed_point _vel;
    State _state = State::Idle;
    int8_t _facing = 1;
    uint8_t _coyote = 0;
    uint8_t _buffer = 0;
    uint8_t _hold = 0;
    uint8_t _cut = 0;             // jump-cut latch; reset on land / new jump
    uint8_t _invuln = 0;
    uint8_t _hitstop = 0;
    uint8_t _hearts = 3;
    uint8_t _has_orb = 0;         // held; no world entity
    bn::sprite_ptr _sprite;
    bn::optional<bn::sprite_ptr> _orb_held; // child sprite while _has_orb
    bn::optional<bn::sprite_affine_mat_ptr> _aff; // squash only
};

class Camera2D {
    bn::camera_ptr _cam; // gameplay BGs + sprites; NOT HUD
    // lerp then clamp: |cx| ≤ map_w/2 − 120, |cy| ≤ map_h/2 − 80
    void update(const Player& p, bn::fixed map_w, bn::fixed map_h);
};

struct Pickup {
    enum class Kind : uint8_t { Doge, Seal, Heart, CD, Checkpoint, Orb, Invoice };
    // Orb = pedestal / dropped; in-flight is OrbFlight
    bn::fixed x, y;
    Kind kind;
    uint8_t alive;
    uint8_t on_screen;
    bn::optional<bn::sprite_ptr> spr; // reset() when off-screen
};

struct Enemy {
    enum class Kind : uint8_t { Walker, Bat, Robot, Boss };
    bn::fixed x, y, vx, vy;
    Kind kind;
    uint8_t hp;
    uint8_t stun;
    bn::optional<bn::sprite_ptr> spr;
};

// Thrown payment. Pool 2. Counts toward "other pickups ≤ 6" live OBJ.
struct OrbFlight {
    bn::fixed_point pos;          // center
    bn::fixed_point vel;          // throw: (facing * orb_speed, 0)
    uint8_t bounces;              // 0 at throw; +1 per solid; despawn if > 1
    uint8_t ttl;                  // 90 frames
    uint8_t alive;
    bn::optional<bn::sprite_ptr> spr;
};

class StageScene {                 // BN_DATA_EWRAM
    CollisionMap _col;
    bn::regular_bg_ptr _bg0_hud;   // camera-unaware
    bn::regular_bg_ptr _bg1_play;  // has camera
    bn::regular_bg_ptr _bg2_para;  // has camera
    bn::vector<Pickup, 32> _picks; // pool; ≤8 coins SPRITES at once
    bn::vector<Enemy, 16> _enemies;
    bn::vector<OrbFlight, 2> _orbs;
    bn::vector<bn::sprite_ptr, 12> _particles;
    Player _player;
    Camera2D _cam;
    uint8_t _room = 0;
};
```

**Sprite accounting (must not exceed 48 live OBJ):**

| Source | Max live sprites |
|---|---|
| Elon | 1 |
| Enemies on-screen | 8 (pool may be 16; `spr.reset()` off-screen) |
| Coins on-screen | **8** (pool 32; cull) |
| Other pickups (seals, pedestal orb, invoices) + **OrbFlight** | 6 |
| Particles | 12, first to drop on scanline fail |
| Boss extras | 4 |
| **Total** | **≤ 48** |
| HUD hearts / digits | **0 OBJ** — BG0 tiles |
| Title disclaimer | **0 OBJ** — baked BG |

Scanline fail: drop particles, then coins. Never more than four 32 px sprites on one line.

### Physics (20.12)

During `_hitstop > 0`: decrement hit-stop only; skip input, integrate, invuln, enemies.

Else:

1. Accel from D-pad, clamp to walk/run.
2. Friction if no input.
3. Jump model (Feel Spec) including **`_cut` latch**.
4. `pos += vel`.
5. Axis-separated AABB vs 16×16 gameplay tiles (2×2 hardware tiles). Horizontal first. One-way: collide iff `vy ≥ 0` and previous feet were above.
6. Grounded = downward probe 1 px. On land: `_cut = 0`.
7. Coyote / buffer as specified.
8. **OrbFlight:** `pos += vel`; AABB vs solid (invert the penetrated axis, `bounces++`, despawn if `bounces > 1`); vs invoice/switch/gavel (trigger + despawn); vs bat (stun + despawn); `--ttl`, despawn at 0. Held orb is not in this pool.

Collision tile flags (`uint8_t` per 16×16 cell):

| bit | meaning | v1 |
|---|---|---|
| 0 | solid | yes |
| 1 | one-way | yes |
| 2 | hazard (1 heart + knockback) | yes |
| 3 | conveyor L | **reserved**; treat as solid until T-Sla |
| 4 | conveyor R | reserved / solid |
| 5 | water | splash + slow; no swim state |
| 6 | tape | ignored until The Red Tape |
| 7 | secret (hidden until bump) | optional |

No ladder bit. No instant-kill in v1. Unknown collision IDs = empty (do not trap the player). `tmx2bn` **rejects** collision local-ID ≥ 9 (no second flags plane in `_col.bin`).

Probes: feet-left/right, head-left/right, mid-left/right. No pixel-perfect sprite collision in v1.

### Level format — `tmx2bn.py` contract

**Input:** Tiled 1.10+ **TMX** (orthogonal, 16×16 gameplay grid) **per room**. Stage graph is a sidecar **manifest** `maps/<stage>.json` (not Tiled JSON as the map source). Collision tileset: **local IDs after subtracting `firstgid`** (classic TMX footgun). GID 0 = empty.

**Layers (exact names):**

| Layer | Type | Output |
|---|---|---|
| `tiles_play` | tile | BG1 BMP |
| `tiles_bg` | tile | BG2 BMP (optional) |
| `collision` | tile | `_col.bin` via ID table |
| `entities` | object | `_ent.bin` |

**Collision tile IDs → flags** (tileset `collision.png`, 16×16):

| Tiled ID | flags bits | meaning |
|---|---|---|
| 0 | 0 | empty |
| 1 | bit0 | solid |
| 2 | bit1 | one-way |
| 3 | bit2 | hazard 1-heart |
| 4 | bit3 | conveyor L (v1: solid) |
| 5 | bit4 | conveyor R (v1: solid) |
| 6 | bit5 | water |
| 7 | bit6 | tape |
| 8 | bit7 | secret |
| ≥ 9 | — | **reject** (no instant-kill plane in v1 `_col.bin`) |

**Entity record — 8 bytes, little-endian:**

```
offset  type   field
0       u8     kind
1       u8     flags   bit0: facing 1=right (spawn / dest facing)
2–3     u16    x       Tiled pixel X of object **point** (not a 32×32 rect origin)
4–5     u16    y       Tiled pixel Y (map top-left in Tiled; feet for spawns)
6       u8     param0  spawn id (player_spawn); dest **room index** (door / boss_door);
                       seal index 0–3; invoice id
7       u8     param1  dest **spawn id** (door / boss_door); else spare
```

**Stage manifest** (`maps/1_1_lobby.json`; same shape for `0_1_garage.json`, `1_b_board.json`):

```json
{
  "rooms": ["1_1_lobby_a", "1_1_lobby_b", "1_1_lobby_c", "1_1_lobby_d"],
  "start_room": 0,
  "start_spawn": 0,
  "boss_door_unlocked": true
}
```

Room swap (v1: instant, no fade): load dest room’s BG + `_col.bin` + `_ent.bin`, place feet at the dest spawn point, clamp camera to the new room. `boss_door` uses the same param0/param1; if locked, it is solid until 1-4 (slice: `boss_door_unlocked: true` or `SLICE_BOSS_DOOR`).

**Kind enum (stable):**

| kind | name | Tiled object `type` / `name` |
|---|---|---|
| 0 | player_spawn | `player_spawn` |
| 1 | doge | `doge` |
| 2 | seal | `seal` |
| 3 | heart | `heart` |
| 4 | checkpoint | `checkpoint` |
| 5 | door | `door` |
| 6 | boss_door | `boss_door` |
| 7 | enemy_walker | `enemy_walker` |
| 8 | enemy_bat | `enemy_bat` |
| 9 | orb | `orb` |
| 10 | invoice | `invoice` |
| 11 | switch | `switch` |
| 12 | boss | `boss` |

Runtime converts Tiled px → Butano world: `wx = x - map_w/2`, `wy = y - map_h/2`. Player spawn objects are **points**; `y` is **feet** (do not use a 32×32 Tiled rect whose origin is top-left).

**`_col.bin`:** `u16 width_tiles`, `u16 height_tiles`, then `width*height` `u8` flags. Little-endian.

**`_ent.bin`:** `u16 count`, then `count` records.

**BMP / JSON:** indexed 4bpp, palette index 0 = transparent. `graphics/<room>.json`:

```json
{ "type": "regular_bg", "bpp_mode": "bpp_4_manual", "big": false }
```

Set `"big": true` iff width or height > 512 and multiple of 256 (Butano FAQ: big BGs up to 16384 px, slower). **Slice rooms stay ≤512 on each axis** so grit unique-tile cap is comfortable.

**Two visual layers:** two BMPs / two BGs, **not** one composite (unless `tiles_bg` is missing).

**Grit 1024-tile cap:** regular BGs max **1024** unique tiles. Converter enables repeated/flipped tile reduction. If grit reports 1025 (Butano FAQ: grit can emit a junk extra tile), fail the build with “reduce tileset or split the room.” Budget **≤800** unique play tiles per room to leave headroom.

**Worked 2×2 tile example** (Garage room A, 32×32 px = 2×2 gameplay tiles):

Tiled collision **local** IDs (after `firstgid`):

```
0 0
1 1    → floor solid on the bottom row; top of that solid is Tiled y = 16
```

`_col.bin`: `02 00  02 00  00 00 01 01`

One entity `player_spawn` **point** at Tiled **(16, 16)** — feet **on** the surface, not in it. Map 32×32 → world spawn `(16-16, 16-16) = (0, 0)`. `param0 = 0` (spawn id).

**PR split:** converter (no art) is its own PR; first Garage room art is the next.

### Sprite / tile / palette budgets

**Gameplay stage (Mode 0):**

| Slot | Budget |
|---|---|
| Live OBJ | **≤ 48** of 128 |
| Affine mats | 2 of 32 (Elon squash, optional boss) |
| OBJ palettes | 8 of 16 |
| BG palettes | 8 of 16 |
| BG layers | BG0 HUD **no camera**; BG1 play; BG2 parallax; BG3 optional wash |
| Unique BG tiles | **≤ 800** of 1024 |

**Title:** 1 regular BG (disclaimer baked) + ≤8 OBJ.  
**Boss:** Elon + table/gavel + ≤8 FX. Coins off.

### Scene types

| Scene | BG | OBJ | Audio |
|---|---|---|---|
| Title | 1 regular (baked text) | ≤8 | Title `.it` |
| Desk map | 1–2 regular | Elon 16×16 cursor + 8 pins | Hub loop |
| Stage | 3 regular Mode 0 | ≤48 | Stage loop + SFX |
| Boss | 2–3 regular Mode 0 | tight | Boss loop |
| Results | 1 regular (baked rank glyphs OK) | ≤16 | Jingle |

No affine BG in v1 scenes.

---

## API / Interface Changes

```cpp
// src/game/save.hpp
// Packing-stable: all u32, then u16, then u8. No implicit AAPCS pad.
// offset  size
struct SaveFile {
    uint32_t magic;            // 0    4   'DOGE' 0x444F4745
    uint32_t doge_lifetime;    // 4    4
    uint16_t version;          // 8    2   1
    uint16_t crc;              // 10   2   CRC-16-CCITT poly 0x1021 init 0xFFFF
                               //          (treat this field as 0 while computing)
    uint16_t doge_session;     // 12   2
    uint8_t  generation;       // 14   1   ping-pong counter
    uint8_t  worlds;           // 15   1   bit0 Garage done, bit1 Pal boss, …
    uint8_t  stages[8];        // 16   8   bitfield per world (bit4 = boss)
    uint8_t  seals[8][6];      // 24   48  [world][stage] count 0–4
    uint8_t  rank[8][6];       // 72   48  0=none, 1=C, 2=B, 3=A, 4=S
    uint8_t  cds;              // 120  1
    uint8_t  options;          // 121  1   bit0 reduce shake, bit1 reduce flash
    uint8_t  pad[134];         // 122  134
};                             // 256
static_assert(sizeof(SaveFile) == 256);
static_assert(alignof(SaveFile) == 4);

class Save {
    static bool load(SaveFile& out);          // highest generation with valid CRC
    static void write(const SaveFile& in);    // write the other slot; generation++
    static void format_if_needed();           // clear(512) then write empty slot 0
};
```

**Ping-pong:** slot A @ SRAM offset **0**, slot B @ **256**. Each `write` targets the slot with the **lower** `generation` (or invalid CRC) via `bn::sram::write_offset(save, slot * 256)`. `load` picks the **highest** `generation` with matching CRC. Torn write: incomplete slot fails CRC; previous slot remains.

**First boot:** if both slots fail magic/CRC, `bn::sram::clear(512)` (two slots — not 32 KB on an 8-bit bus), then `write` an empty slot. Checkpoint and pause write the **256-byte struct**, not the whole SRAM. `tools/test_crc.py` uses this layout (or a packed 256-byte fixture) for `sizeof` and CRC.

Title screen (baked into BG; names the real entities so the parody is unambiguous):

```
THE DOGE BAG
an unofficial fan parody
not affiliated with, endorsed by,
or associated with Elon Musk,
Tesla, SpaceX, PayPal, xAI,
Dogecoin, or the U.S. government
Press Start
```

---

## Data Model Changes / Save

- **Media:** SRAM 32 KB @ `0x0E000000`, 8-bit bus.
- **Layout:** two **256-byte** slots at 0 and 256. Rest unused (`0xFF`).
- **Migration:** `version`; v1 ignores unknown bits.
- **Onion:** `.srm` beside the **current** core. Confirm directory spelling on the owner's SD. In-game save on checkpoint **and** pause-Start.
- **No RTC.**
- **CI:** `check_sram_string.py the-doge-bag.gba` must find `SRAM_Vnnn` (or `SRAM_V113`).

---

## Audio Plan

| Channel | Use |
|---|---|
| Maxmod **DirectSound** music | Stage loops, ≤8 channels, **16 kHz mono**. OpenMPT `.it`. Crash → reconvert `.it`↔`.xm` (Butano FAQ). |
| WAV SFX | Jump, land, stomp, hurt, coin, seal, checkpoint, throw, cut, ignite. **8-bit PCM, 16 kHz, mono, ≤1.0 s** (match mix rate; avoid resample on gpSP). Longer clips are music, not SFX — Maxmod will reject them as samples. |
| Coin sing | Same WAV, `bn::sound_handle::set_speed(fx(100 + 7 * streak) / 100)` (21.6.0+), streak `0..8`. Integer `7*streak/100` is **zero** — must use `bn::fixed`. |
| DMG | Off in v1. |

Makefile pins mix rate and **stereo false**. Fallback: `BN_AUDIO_MIXING_RATE_13_KHZ`.  
**ROM budget:** music < **1.2 MB** for the slice (title, hub, 1-1, boss). Original only.

---

## Alternatives Considered

### 1. Native Onion SDL2 (Automagica-shaped) vs real `.gba`

| | Onion SDL2 | `.gba` ROM |
|---|---|---|
| CPU | Dual Cortex-A7, 128 MB | ARM7TDMI 16.78 MHz, 288 KB WRAM |
| Display | 640×480 native | 240×160, 2× letterbox **if integer scale on** |
| Tools | C11, SDL2, union-miyoomini-toolchain | Butano, devkitARM, mGBA |
| Portability | Miyoo / similar ARM handhelds | Every GBA emulator, flash carts, Analog Pocket |
| AI / net | Possible | No |
| User ask | No | **Yes** |

**Decision:** `.gba`. Do not reopen unless the owner kills K1.

### 2. Pure speedrun Mario vs Wario-4 hybrid vs top-down RPG

**Decision:** Wario-4 hybrid (K3). Pure Mario is the fallback if gimmicks slip: ship W1 as a straight platformer.

### 3. Butano vs libtonc vs Godot-GBA-myth vs gbajs

**Butano.** Godot-GBA is not a thing. gbajs is an emulator.

### 4. Lives + game-over vs infinite continue + S-rank

**Infinite continue + S-rank** (K5). Vintage lives = optional modifier, not default.

### 5. 4 worlds vs 6+ vs "hub of Elon's desk"

**Decision:** 4 worlds + Garage tutorial + 1 secret + **xAI closet postgame always** (K4 / O2). Desk is the map, not the game.

### 6. One big regular BG vs camera-room chain vs Mode 1 affine BG

| | Big regular BG | Camera-room chain | Mode 1 affine BG |
|---|---|---|---|
| Butano | `"big": true`, ≤16384 px, slower CPU | several 256/512 BGs, swap on door | BG2 affine, lose 1–2 regular layers |
| Pedagogy | Fine if wide enough | **Best for introduce/practice/twist/exam** | Mood, not teaching |
| Slice 1-1 | Two-screen 512×256 is too short | **Chosen:** 4 rooms | Not v1 |

**Decision:** room chain for 1-1 / 0-1. Big BG allowed later if a stage is one continuous space. Affine BG post-slice only.

### 7. Stereo 16 kHz vs mono 16 kHz vs 13 kHz

**Decision:** **mono 16 kHz** (CPU). 13 kHz fallback on gpSP crackle. Stereo is a polish flag, not v1.

---

## Security, Privacy, Legal / IP

This is a **fan parody** of public events and a public figure. **Not legal advice.** It is the project's shipping policy.

### Right of publicity (Elon the character)

US state law (esp. California *Comedy III* / *Kirby v. Sega* transformative-use; *Rogers v. Grimaldi* for related trademark claims) has protected **transformative, cartoon, commentary** uses of celebrities in games more often than photoreal roster games (*Hart* / *No Doubt* went the other way because they were realistic sims). *Kirby* is **not a safe harbor** for a playable living person. We stay on the cartoon-commentary side and **do not sell** until counsel says so:

- 32×32 caricature, exaggerated hair, not a scan.
- Satire of **public** career events already widely reported.
- Title-screen disclaimer (no endorsement, no affiliation).
- Game title is **The Doge Bag**, not “Tesla presents.”
- Commercial itch.io is a worse publicity fact pattern than a free GitHub ROM (O8 **locked**: GitHub free).

### Trademarks

PayPal, Tesla, SpaceX, X, xAI, Dogecoin, US government seals are protected marks.

- **Do not** reproduce logos, wordmarks, or seals in art, HUD, or **filenames**.
- **v1 polaroids and stage titles use parody names** (K14). Real names appear only in this spec and in the title-screen “not affiliated with …” list (needed so the parody points at the original).
- HUD never shows a trademarked logo.
- Collectibles are **seals**, not “blue checks.”

### Doge / Dogecoin / Kabosu

Original coin-Shiba. No 2013 Kabosu photo. No Dogecoin wordmark.

### Music / samples

Original only.

### People

- Public figure Elon: caricature under the parody frame, with the publicity caveat above.
- Co-founders / execs: **composites or omit**. No “Peter”, no named journalists, no family, no children.
- “Pedo guy” and any defamation of private persons: **banned**.

### LICENSE (PR23)

- **Game code:** zlib-compatible (matches Butano). Do **not** copy Butano `common` example fonts without their credits / licenses.
- **Assets:** all rights reserved / fan parody until counsel. **Do not** default to CC-BY-NC (does not grant publicity rights; can confuse Butano zlib).
- Tone is affectionate roast (O1 locked, 2026-08-26). Desk art (PR9) follows K11.

### Privacy / network

No network stack. No telemetry. `BN_LOG` is debug-only.

### Threat model (game)

| Threat | Mitigation |
|---|---|
| SRAM corrupt | Magic + CRC-16-CCITT; ping-pong slots |
| gpSP wrong save type | `SRAM_Vnnn` in `.gba`; fallback `SRAM_V113`; device test |
| Photosensitivity | Options bit; mosaic on Elon OBJ only |
| Likeness / TM letter | Parody names already shipped; free distribution; counsel before paid |
| Assert screen on device | Release: asserts off (`BN_ASSERT` / debug config). Never show a red assert on Onion. |

---

## Observability

No live servers.

| Tool | Use |
|---|---|
| `BN_LOG` + mGBA debug console | Positions, scene names |
| Butano profiler | Frame time; gameplay scenes must stay < 1 frame |
| Select+L meter (debug builds) | fps, IWRAM, live OBJ, scanline peak |
| `bn::memory::used_static_iwram/ewram/rom` | Log at title (PR1) |
| Feel overlay (debug) | Draw hitbox, coyote flag |

Release builds: no on-screen asserts, no Select+L meter.

**60 fps on gpSP:** frameskip 0, meter ≥ 59, no crackle — mGBA’s frame counter is **not** the device.

---

## Testing

### Host (every PR)

1. `make -j` on macOS with devkitARM.
2. Boot in **mGBA**.
3. `python3 tools/check_sram_string.py the-doge-bag.gba`
4. `python3 tools/test_crc.py`
5. Manual: 60 fps, **48 px horizontal** gap, save/load.

### Onion device checklist (slice gate; owner of the Mini Plus)

- [ ] File is `Roms/GBA/The Doge Bag.gba`.
- [ ] SELECT → Refresh all roms.
- [ ] Boots on **mGBA** and **gpSP** (GLO / Y).
- [ ] BIOS present or absent: mGBA still boots; gpSP may need `gba_bios.bin`.
- [ ] Test **integer scale + keep aspect** *and* default stretch; HUD fully visible both.
- [ ] gpSP: frameskip 0, Select+L ≥ 59, no crackle on 8-coin streak + 4 enemies.
- [ ] Checkpoint save → RetroArch Quit → relaunch → progress in that core's `.srm`. Confirm folder name on this SD.
- [ ] First-boot SRAM format works on a **zeroed** file and a **0xFF** file.
- [ ] `.srm` size 32 KB (if 0 bytes on gpSP: switch to `SRAM_V113`).

---

## Rollout Plan

No feature flags beyond `USERFLAGS` / `SLICE_BOSS_DOOR`. Rollout is **ROM versions**.

1. **v0.1 Hello ROM** — boots, baked title, Start. mGBA; Onion when a Mini Plus is in the room.
2. **v0.2 Feel** — greybox Elon, Feel Spec, scene stack.
3. **v0.3 Garage `0-1`** — coins, checkpoint, SRAM (not PayPal 1-1).
4. **v0.4 Slice** — 1-1 room chain + **unlocked boss door** + The Board + HUD + desk stub. **Fun gate.** (~a quarter of calendar time, not a week.)
5. **v0.5 World 1 complete** (1-2..1-4; boss door now locked until 1-4).
6. **v0.6–0.8** Worlds 2–4.
7. **v0.9** Secret Bird App, xAI closet, polish, S-ranks.
8. **v1.0** **GitHub Releases, free** `.gba` + README. No paid itch without counsel (O8 locked).

**Rollback:** Git tag every shippable `.gba`. Copy the previous file over.

---

## Risks

| Risk | Sev | Mitigation |
|---|---|---|
| 128 OBJ / scanline flicker | **High** | Live cap 48; cull `spr.reset()`; particles then coins |
| ROM > 16 MB | Med | LZ77 tiles; cap extra stages; xAI closet still ships |
| Likeness / TM complaint | **High** | Parody names, original art, free distro, no logos, counsel before paid |
| Scope creep | **High** | K4; slice gate |
| gpSP save autodetection | **High** | `SRAM_Vnnn` in `.gba`; `SRAM_V113` fallback |
| Game Switcher flush | Med | Checkpoint writes; #1819 on new Onion |
| Maxmod crash | Med | Reconvert; 16 kHz mono; ≤8 channels |
| Floaty/stiff jump on device | Med | Feel Spec knobs; Miyoo, not only a Mac |
| Fat 4:3 stretch eats HUD | Med | 224×144 safe; test both scalers |
| IWRAM exhaustion | Med | Scenes in EWRAM; log usage; no premature `BN_CODE_IWRAM` |
| 1-1 too short to teach | Med | Room chain, not 512×256 |
| Engineer fights C++ | Med | Butano examples; no STL containers |

---

## Open Questions

Owner answers **2026-08-26** freeze O1, O2, O3, O8, O9. Do not reopen. Remaining items keep their shipping defaults.

1. **O1. Tone slider?** Affectionate roast vs warmer hagiography vs sharper satire. **Resolved 2026-08-26: affectionate roast (K11). Locked.**
2. **O2. Extra worlds?** Zip2 as `0-1` vs full Garage world vs Bird App in v1 vs xAI postgame. **Resolved 2026-08-26: keep four required worlds + Zip2 `0-1` + Bird App secret; always ship the xAI closet postgame (even if ROM > 8 MB, still < 16 MB). Locked.**
3. **O3. Timed escape?** Optional S-rank vs mandatory vs never. **Resolved 2026-08-26: optional, S-rank only. Locked.**
4. **O4. Doge buddy?** **Closed:** coin-only v1 (K13). Reopen after sprite budget is proven.
5. **O5. Lives vintage mode?** Debug/options toggle (shipping default). Not required.
6. **O6. Grab/throw global?** **World-local** (default). Drop on hit.
7. **O7. Language?** English only v1.
8. **O8. Distribution?** **Resolved 2026-08-26: GitHub Releases, free. Locked.** No paid itch without counsel.
9. **O9. Flamethrower?** **Resolved 2026-08-26: Not-A-Flamethrower is the T-Sla (world 2) L-tool. Locked.** Desk poster remains a secret, not the gun.
10. **O10. Polaroid names?** **Closed for v1:** parody names (K14). Reopen only with counsel.

---

## References

### Hardware / engine

- Nintendo, *AGB Programming Manual* v1.1 — CPU 16.78 MHz, 240×160, 32 KB + 256 KB WRAM, 96 KB VRAM, 128 OBJ.
- [Tonc — Hardware](https://gbadev.net/tonc/hardware.html), [Tonc — Regular sprites](https://www.coranac.com/tonc/text/regobj.htm).
- [GBATEK memory map](https://problemkaputt.de/gbatek-gba-memory-map.htm), [GBATEK Cart Backup IDs](http://problemkaputt.de/gbatek-gba-cart-backup-ids.htm), GBATEK LCD OBJ (1210 / 954 cycles; affine `10+2n`).
- [Butano](https://github.com/GValiente/butano) **21.8.0 (3 Aug 2026)**, [Getting started](https://gvaliente.github.io/butano/getting_started.html), [Import](https://gvaliente.github.io/butano/import.html), [FAQ](https://gvaliente.github.io/butano/faq.html) (screen-center coords; IWRAM = macro **and** `.bn_iwram.cpp`; big BG ≤16384; SRAM `clear(int)`; stereo CPU note).
- [Onion OS 4.3 GBA](https://onionui.github.io/docs/emulators/gba).
- Onion PR [#1721](https://github.com/OnionUI/Onion/pull/1721); [#1815](https://github.com/OnionUI/Onion/issues/1815); fix PR #1819.
- Wario Land 4 ROM size **8,388,608** (No-Intro). SMA / F-Zero 4 MB per GBATEK.

### Craft

- Miyamoto on SMB 1-1 (IGN / Eurogamer).
- *Wario Land 4*: GameSpot 2001; MarioWiki; StrategyWiki.
- Celeste feel notes (Thorson 2020), adapted to GBA frames.

### Biography (public)

- [Britannica / Elon Musk](https://www.britannica.com/money/Elon-Musk); [CNN Fast Facts](https://www.cnn.com/world/elon-musk-fast-facts) ($165M PayPal figure).
- Zip2 sale ~$307M (1999); PayPal–eBay $1.5B (2002).
- Falcon 1 orbital success 28 Sep 2008; NASA CRS ~$1.6B Dec 2008.
- Tesla 2018 tent: Wired 22 Jun 2018; Bloomberg Businessweek 12 Jul 2018 (citations for the play-idea; not re-opened as primary text here).
- Twitter close 27 Oct 2022; “the bird is freed”; rebrand X Jul 2023.
- DOGE EO 20 Jan 2025; SGE ≤130 days; not USDS admin; [GAO-26-108403](https://files.gao.gov/reports/GAO-26-108403/index.html).
- 420 / “funding secured” 7 Aug 2018 (public SEC record).

### Legal (orientation, not advice)

- *Rogers v. Grimaldi*, 875 F.2d 994 (2d Cir. 1989).
- *Comedy III Productions v. Saderup*, 25 Cal. 4th 387 (2001); *Kirby v. Sega of America*, 144 Cal. App. 4th 47 (2006).
- *Hart v. Electronic Arts*; *No Doubt v. Activision* — realistic-sim counterexamples.

---

## PR Plan

PRs **1–11 are a linear scaffold**, not independently mergeable. Rough calendar assumes **one engineer with Butano/C++**, devkitARM already installed, and **Onion QA owned by whoever has the Mini Plus**. The vertical slice is on the order of a **quarter**, not a week. Content PRs after the slice (12+) can overlap by world.

| # | Title | Files | Depends | Effort | Description |
|---|---|---|---|---|---|
| **PR1** | **chore: repo skeleton + Hello World `.gba`** | Copy Butano **template Makefile** and patch vars; `src/main.cpp`; `src/save_id.bn_noflto.cpp`; title **BG** with baked disclaimer; submodule 21.8.0; `.gitignore`; README; `tools/check_sram_string.py` (scans **`.gba`**) | — | **2–3 days** | Mode 0, `ROMTITLE THE DOGE BAG`. Log `used_static_iwram`. **Acceptance:** mGBA boot. Onion boot is a **plus**, not a merge blocker (needs the Mini Plus). |
| **PR2** | **feat: scene stack in EWRAM** | `scene.hpp`, title→placeholder stage→title, no gameplay | PR1 | **2–4 days** | One active scene. `BN_DATA_EWRAM` / heap-after-init. Proves IWRAM headroom. |
| **PR3** | **feat: greybox Elon + Feel Spec** | `feel.hpp`, `player.cpp`, `camera.cpp`, `physics.cpp`, one solid test room | PR2 | **1–2 weeks** | 32×32 rect, run/jump/coyote/buffer/hold-cut/apex. **`_cut` latch** (cut once per jump). Camera lead then **clamp** to the room. Select+L hitbox. **Acceptance:** 48 px **horizontal** gap fair at **run**; 36 px fair at walk; 60 fps. |
| **PR4** | **feat: tmx2bn converter** | `tools/tmx2bn.py` + a 2×2 fixture map (no game art) | PR2 | **1–2 weeks** | Contract above. Spawn point on the floor surface. Reject collision local-ID ≥ 9. Idempotent EXTTOOL. Fail on >1024 unique tiles. |
| **PR5** | **feat: first real room via converter** | `maps/0_1_garage_a.tmx`, `level.cpp` | PR3, PR4 | **3–5 days** | Solids, one-way, spike (1 heart), door. |
| **PR6** | **feat: Doge coins that sing + HUD as BG0** | `pickup.cpp`, `hud.cpp`, 16 kHz mono WAVs | PR5 | **3–5 days** | ≤8 coin **sprites**; pool 32 with `spr.reset()`. Hearts = BG tiles, camera-unaware. |
| **PR7** | **feat: checkpoints + SRAM ping-pong** | `save.cpp`, pause | PR6 | **3–5 days** | `clear(512)`, CRC-16-CCITT, two **256-byte** slots at 0 and 256. `test_crc.py` matches `sizeof`. mGBA save/load. Onion `.srm` when hardware is present. |
| **PR8** | **feat: 0-1 Garage full teach** | four rooms, walker, `?` crate | PR7 | **1 week** | SMB pedagogy. Door → results stub. |
| **PR9** | **feat: desk world map stub** | `scene_map.cpp`, parody polaroids | PR8 | **1 week** | Cursor walk, enter 0-1. Tone is affectionate roast (O1 locked). |
| **PR10** | **feat: 1-1 Lobby room chain + R grab/throw** | `world_pal.cpp`, `OrbFlight` pool, `orb` / `invoice` entities, `1_1_lobby.json` | PR9 | **2 weeks** | Four rooms via manifest. Introduce/practice/twist/exam. Thrown orb is `OrbFlight` (not Pickup). Boss door **unlocked**. |
| **PR11** | **feat: 1-B The Board** | 3-phase script above | PR10 | **2 weeks** | **Slice complete.** Fun gate. Onion both cores. |
| **PR12** | **feat: results rank + seals packing** | `seals[8][6]`, results BG | PR11 | **3–5 days** | S-rank table in Difficulty & death; fill par times per stage. |
| **PR13** | **feat: Pal 1-2..1-4; lock boss door** | maps | PR12 | content | Full W1. Door locked until 1-4. |
| **PR14** | **feat: T-Sla gimmick + 2-1** | conveyors, L Not-A-Flamethrower | PR12 | content | Parallelizable with PR13 after Player frozen. L-tool is the gun (O9); desk poster is not. |
| **PR15** | **feat: T-Sla 2-2..2-B** | | PR14 | content | |
| **PR16** | **feat: The Pad hop-burn + 3-1** | L burn, fuel gems | PR12 | content | Mode 0. |
| **PR17** | **feat: The Pad 3-2..3-B** | | PR16 | content | |
| **PR18** | **feat: Red Tape L-cut + 4-1** | tape bits | PR12 | content | |
| **PR19** | **feat: Red Tape 4-2..4-B** | | PR18 | content | Required worlds done. |
| **PR20** | **feat: Bird App + desk eggs** | | PR19 | content | Secret world. |
| **PR21** | **feat: xAI closet postgame** | `p_1_closet.tmx`, fake-solid tiles, desk polaroid after 4-B | PR19 | content | **Always ships** (O2). Do not gate on ROM size. |
| **PR22** | **chore: audio/juice/Onion QA** | | PR11+ | ongoing | |
| **PR23** | **docs: v1.0 LICENSE + GitHub free release** | zlib code; ARR assets; no Butano font theft | PR22 | | GitHub Releases only (O8). No itch paid without counsel. |

---

*End of design document. Status: **Accepted** (rev 3 + owner answers 2026-08-26). Next action: PR1 Hello World `.gba` (mGBA). Onion when the Mini Plus is in the room.*
