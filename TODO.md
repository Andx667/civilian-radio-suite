# TODO

## 1. Repo skeleton

- [x] Infrastructure copied from Russian Radio Suite (HEMTT, CI, docs, tools), renamed to `crs`
- [ ] GitHub repo, Pages and Workshop item (when asked)
- [x] `img/` banner, icon and picture, Workshop preview and gallery (`tools/promo/build_promo.py`)

## 2. Assets

- [x] Download both models (glTF) and put the textures in `assets/textures/`
- [x] One .blend per entity in `assets/entities/` (`uv5r.blend`, `vx8.blend`, `vx8_battery.blend`), following M3TR's asset conventions; VX-8 knobs cut out, VX-8 turned square to +Y (was 11.8° off)
- [x] VX-8: the original VX-8R; the 31.8k faces were three copies, one kept (10.7k)
- [x] Check both with backface culling in Blender (closed); confirm in game
- [x] Budget like the R-187P1: about 6k faces in LOD 1 (UV-5R 5.9k from 16.8k, VX-8 5.8k from 10.5k); textures 2048 px
- [ ] Check the front axis on the first export (M3TR's notes say Blender +Y is the front, the Type 87 needed −Y): +Y renders both radios' faces; confirm in game
- [x] `tools/build_models.py`: replace the Russian radios' tables with the UV-5R and VX-8

## 3. Common addon

- [x] Copy `m3trs_common` (M3TR Radio Suite) as `crs_common`; drop racks, stations, antenna swapping and deprecated-item handling
- [x] Band switch: a BAND menu page; the radio's channels are two blocks (lower band, upper band), the knob and CHAN select within the current block
- [x] Per-radio band limits for FREQ (`crs_bands[]` instead of one min/max)
- [x] Presets: upper band = BF-888S presets (400.00 MHz upwards, CTCSS 69.3 Hz, four presets like ACRE2's); lower band = the suite's own VHF plan inside 144–148 MHz, so both radios share it
- [x] Loudspeaker as the default audio (civilian handhelds play out loud)

## 4. Baofeng UV-5R

- [x] Item, ACRE2 component, 512 ID classes, ground item (`crs_uv5r_item`)
- [x] Radio window: keypad and BAND key, volume/power knob (no channel knob on the UV-5R), LCD fields; the whip as an overlay so the radio fills the window
- [x] Battery item and swap button (the battery is on the back, no animation)
- [ ] In game: window layout and LCD text sizes, keys, MENU flow, BAND, talking to a BF-888S
- [x] LCD hints say MENU (both radios confirm with MENU)

## 5. Yaesu VX-8

- [x] Item, ACRE2 component, 512 ID classes, ground item (`crs_vx8_item`)
- [x] Radio window with its own key layout: DIAL and VOL knobs, power key (common's mode switch became a power key), ▲ ▼ MENU and the 3 × 5 keypad
- [x] GPS page and LINK page (last heard station's grid, standing in for APRS); APRS key opens LINK
- [x] Battery item (stand-in model) and swap button
- [ ] In game: window layout and LCD text sizes, knobs, power key, GPS and LINK between two VX-8s

## 6. Batteries

- [x] Battery items and settings from M3TR (opt-in), ACE3 swap actions in `compat_ace`; player page `docs/batteries.md`
- [ ] In game: drain, empty radio switching off, swapping in the window and with ACE3

## 7. Release

- [x] Docs per radio with labelled control pictures, Workshop text, promo images
- [ ] In-game tests: talking to the BF-888S on the upper band, band switch, batteries, GPS/LINK; local host, dedicated server and JIP
