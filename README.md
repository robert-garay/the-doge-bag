# the-doge-bag

A Game Boy Advance cartoon-biography platformer. You play **Elon**. Collect Doge coins. Career worlds (The Pal, T-Sla, The Pad, The Red Tape) follow public events as parody, not documentary.

**Spec:** [`docs/DESIGN.md`](docs/DESIGN.md)

This is an unofficial fan parody. It is not affiliated with, endorsed by, or associated with Elon Musk, Tesla, SpaceX, PayPal, xAI, Dogecoin, or the U.S. government.

## Play (current)

**Start** on the title → greybox test room. **A** jump, **B** run, **D-pad** move. Walk-gap then run-gap. **Start** again → title. **Select+L** logs feet/vel.

## Hello `.gba`

Boots a Mode 0 title screen with the disclaimer baked into a regular background, embeds `SRAM_Vnnn`, and logs IWRAM use. Scene objects live in EWRAM (`unique_ptr` after `bn::core::init`).

### Build (macOS)

1. Install [devkitPro pacman](https://devkitpro.org/wiki/Getting_Started) and `gba-dev` (all group members). Default prefix `/opt/devkitpro`.
2. `export DEVKITPRO=/opt/devkitpro DEVKITARM=$DEVKITPRO/devkitARM`
3. `git submodule update --init --recursive`
4. `make -j10`
5. Open `the-doge-bag.gba` in [mGBA](https://mgba.io).

If local pacman is not installed, Docker works:

```sh
docker run --rm -v "$PWD:/work" -w /work devkitpro/devkitarm \
  bash -lc 'export DEVKITPRO=/opt/devkitpro DEVKITARM=/opt/devkitpro/devkitARM
            make -j$(nproc)'
```

Then:

```sh
python3 tools/check_sram_string.py the-doge-bag.gba
```

Regenerate the title background after editing `tools/gen_title_bg.py`:

```sh
python3 tools/gen_title_bg.py
```

### Miyoo Mini Plus / Onion OS

Copy `the-doge-bag.gba` to `Roms/GBA/`. Refresh ROMs. Test **mGBA and gpSP**. Integer scale + keep aspect is a Tweaks/GLO setting, not always the default. Do not ship `gba_bios.bin` in this repo.

## License

Game code will be zlib-compatible (same family as Butano). Art is original fan parody; all rights reserved until the v1.0 LICENSE PR. Do not copy Butano `common` fonts into this tree.
