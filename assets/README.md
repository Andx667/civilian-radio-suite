# Source assets

Blender sources for the radios. These files are not packed into the mod; `tools/build_models.py` builds the P3Ds, PAAs and rvmats in `addons/<component>/data/` from them (see the script's docstring and M3TR Radio Suite's `assets/README.md`, whose pipeline this is).

## Credits

All models come from Sketchfab and must be credited wherever the mod is published.

| Model | Original | Author | Licence |
| --- | --- | --- | --- |
| Baofeng UV-5R | [Handheld Portable Radio – Walkie Talkie](https://sketchfab.com/3d-models/handheld-portable-radio-walkie-talkie-282d16b8d5a84343953eb6d8d135722a) | Andrzej Borkowski (abg_3d) | [CC BY-NC 4.0](https://creativecommons.org/licenses/by-nc/4.0/) |
| Yaesu VX-8 | [Radio Yaesu VX-8](https://sketchfab.com/3d-models/radio-yaesu-vx-8-aff7fc139e114b96ab81834c1ad04670) | Origamix | [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/) |
| DP4601e | [Walkie Talkie Radio Motorola DP4601e 3D model](https://sketchfab.com/3d-models/walkie-talkie-radio-motorola-dp4601e-3d-model-978afc922f974987bda03bed9e24cdc6) | Chernix | [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/) |
| XTS 5000 | [Walkie Talkie XTS5000](https://sketchfab.com/3d-models/walkie-talkie-xts5000-9d0cff6aca644d5899b443f0d92d5888) | zombitt | [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/) |
| STP8000 | [Sepura Radio](https://sketchfab.com/3d-models/sepura-radio-9e9ecff836944840a7fe8b1fcdfa66c5) | marikav | [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/) |
| GM3689 | [Motorola GM3689 VHF/UHF Radio](https://sketchfab.com/3d-models/motorola-gm3689-vhfuhf-radio-a4e40c7fa77046a2b8b0a85c4837443b) | Rodrigo Arantes (pepe83) | [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/) |

The UV-5R model is **non-commercial**: the mod may only be distributed for free.

## Layout

```text
assets/
  textures/   textures from the downloads, unchanged except the XTS 5000's, the STP8000's and the GM3689's (glTF baseColor, metallicRoughness,
              normal, emissive, specularf0), prefixed with the radio (uv5r_, vx8_, dp4601e_,
              xts5000_, stp8000_, gm3689_)
  entities/   one .blend per entity; materials link ../textures relatively, nothing is packed
```

Both folders are stored with Git LFS (`git lfs install` before cloning).

## Conventions

- Real-world scale in metres, object scale applied.
- Origin at the bottom centre of the body, resting on Z = 0.
- Front faces **+Y**, as in M3TR and Russian Radio Suite (to be confirmed on the first export: the Type 87 vehicle needed −Y).
- Each entity file has one collection named `crs_<entity>`, holding an empty `crs_<entity>` that all parts are parented to.
- Materials have backface culling on, so Blender's viewport shows faces the way Arma draws them.

## Entities

| File | What it is | Parts | Faces | Size W×D×H (m) |
| --- | --- | --- | --- | --- |
| `uv5r.blend` | Baofeng UV-5R with battery and antenna | 49 | 16,760 | 0.065 × 0.040 × 0.248 (body 0.058 × 0.034 × 0.111) |
| `vx8.blend` | Yaesu VX-8(R) with stub antenna | 17 | 10,726 | 0.061 × 0.030 × 0.142 (body 0.058 × 0.024 × 0.095) |
| `dp4601e.blend` | DP4601e with battery, belt clip and antenna | 23 | 18,436 | 0.068 × 0.038 × 0.226 (body 0.061 × 0.027 × 0.130) |
| `xts5000.blend` | XTS 5000 with battery and antenna | 12 (+ 5 markers) | 4,336 (+ 79) | 0.064 × 0.039 × 0.259 (body 0.062 × 0.039 × 0.167) |
| `stp8000.blend` | STP8000 with battery and antenna | 3 (+ 9 markers) | 4,550 (+ 1,761) | 0.065 × 0.041 × 0.296 (body 0.061 × 0.041 × 0.132) |
| `gm3689.blend` | GM3689 with microphone and cord | 9 (+ 1) | 13,671 (+ 1,586) | 0.185 × 0.128 × 0.223 (body 0.169 × 0.118 × 0.044) |
| `vx8_battery.blend` | stand-in VX-8 battery pack | 4 | 116 | 0.056 × 0.011 × 0.066 |

Both were imported through MCP for Blender's Sketchfab integration (glTF), turned so the front faces +Y, and scaled so the body matches the real radio's published size: UV-5R 58 × 110 × 32 mm (factor 0.826 on the import), VX-8 60 × 95 mm (factor 0.475). The downloads' proportions matched those figures within a few millimetres. FBX hierarchies and empties were removed; the meshes are unchanged.

### Baofeng UV-5R

The download's labels read "TELEXOM" and "VX-6R" (a made-up brand); it is modelled on the UV-5R. One material, `uv5r` (baseColor, metallicRoughness, normal, emissive, 4096²). Parts, renamed from the download's Polish names:

| Part | Download | What it is |
| --- | --- | --- |
| `body` | `core` | housing and speaker grille |
| `battery`, `battery_contacts` | `bateria`, `plytki` | removable battery pack and its contacts |
| `display`, `display_frame` | `szybka`, `obudowaSzybki` | LCD glass (the window's display region) and its frame |
| `keypad_01` … `keypad_16` | `przycisk1` … `przycisk16` | keypad, rows from the top, left to right: MENU ▲ ▼ EXIT / 1 2 3 ★ / 4 5 6 0 / 7 8 9 # |
| `key_vfo_mr`, `key_ab`, `key_band`, `key_reset` | `vForKey`, `abKey`, `bandKey`, `reset` | front keys and the small key under VFO/MR |
| `key_front_frame` | `przyciskPrzodObudowa` | surround of the VFO/MR key |
| `key_ptt`, `key_call`, `key_monitor`, `side_key_frame` | `PTTbutton`, `callButton`, `nizejPTTbutton`, `lewePrzyciskiObudowa` | side keys (PTT, CALL above it, MONI below) and their frame |
| `knob_base`, `knob_middle`, `knob_top` | `regulDol`, `regulSrodek`, `regulGora` | the volume/power knob (the UV-5R has no channel knob) |
| `antenna_whip`, `antenna_base`, `antenna_socket`, `antenna_connector` | `antena`, `antenaObudowaDol`, `wejscieAnteny`, `konektor` | antenna and its socket |
| `flashlight_lens`, `flashlight_ring` | `lampka`, `obreczLampki` | flashlight on top |
| `grip_left`, `grip_right`, `charge_port`, `charge_port_cover`, `lanyard_loop`, `rear_pin`, `screw_1` … `screw_4` | `obicieL`, `obicieR`, `ladowanieObudowa`, `ladowanieZamkniecie`, `zawieszka`, `tylCylinder`, `sruba` | the rest of the housing |

### Yaesu VX-8

The download shows three copies of the radio (31,810 faces in all); the upright one with its antenna is kept. It was turned 11.8° about the vertical axis (fitted to the LCD glass's plane) and is now square to +Y; its body is 58 × 24 × 95 mm. Its labels read "FM TRANSCEIVER VX-8" with a 144/430 MHz display, the original VX-8R, and the antenna is a Diamond SRH805S stub. Materials `vx8_radio` (baseColor, metallicRoughness, normal, emissive, specularf0, 4096²) and `vx8_glass` (display and LED glass, 1024²). The parts keep the download's names (`_low_Radio_0` / `_low_Glass_0` dropped, lower case):

| Part | What it is |
| --- | --- |
| `radio_base` | housing with the battery (not a separate part), keys' surround and grille |
| `protection` | rubber bottom protector |
| `glass_screen`, `screen_small` | LCD glass (the window's display region), LED window |
| `button_front_4` | keypad (BAND … 0, 20 keys in 30 loose parts) |
| `button_front`, `button_front_2`, `button_front_2_part`, `button_front_3` | ▲ ▼ MENU, power key, keys left of the display |
| `button_left`, `button_right`, `button_rear` | side keys (PTT etc.), right-side jack cover, rear parts |
| `top_cover`, `sticks` | top: jack covers and antenna socket; knob shafts |
| `knob_dial`, `knob_volume` | the DIAL knob (large, right; the download's `top_cover_2`) and the VOL knob (behind the antenna, cut out of `top_cover`), turned by the radio window |
| `antenna` | SRH805S stub |

`vx8_battery.blend` is a plain stand-in for the FNB-101LI battery (56 × 10 × 66 mm, unverified; materials `vx8_battery` and `vx8_battery_contacts`, plain colours), for the battery item: the download's battery isn't a separate part.

### DP4601e

For the `dp4601e` addon. Imported the same way (glTF through MCP for Blender), turned 180° so the front faces +Y, and scaled so the body is 130 mm tall, the height Motorola gives (130 × 55 × 36 mm, [DP4000e series page](https://www.motorolasolutions.com/en_xu/products/mototrbo/dp4000e-series.html)). Depth matches (36 mm without the belt clip); the housing comes out about 61 mm wide, 68 mm across the PTT and the accessory connector cover, so check the width against the real radio before building. The download's labels carry no brand; the display text ("Ch 3 / Team 1 / Contact / Zone") is painted into the texture.

The download is one merged mesh (Sketchfab's material merger) of 299 loose pieces; they were grouped into named parts by position. One material, `dp4601e` (baseColor, metallicRoughness, normal, 2048²; the page's AO and height maps aren't in the glTF download). Control names follow the user guide's "Radio Controls" chapter (DP4600/DP4601e limited keypad user guide, 68012007023-FP):

| Part | What it is |
| --- | --- |
| `body`, `front_cover`, `top_cover` | housing with the bottom details, front shell, top plate |
| `speaker_grille`, `display`, `display_frame` | grille, LCD glass (the window's display region) and its frame |
| `key_p1`, `key_p2`, `key_menu_ok`, `key_back`, `key_nav` | front keys: P1 top left, P2 top right, Menu/OK bottom left, Back/Home bottom right, 4-way navigation between them |
| `knob_channel`, `knob_volume` | channel selector (outer) and on/off/volume (next to the antenna), each its own part for turning |
| `key_emergency` | emergency button between the volume knob and the antenna |
| `key_side_1`, `key_ptt`, `key_side_2`, `key_side_3`, `side_key_frame` | left side, top to bottom, and their surround |
| `accessory_cover` | universal connector cover on the right side, with its screw |
| `battery`, `belt_clip` | battery pack (rear half) and the clip on it |
| `antenna` | whip antenna |

### XTS 5000

For the `xts5000` addon. Imported the same way, turned 90° so the front faces +Y, and scaled (factor 0.862 on an import at 0.3 m) so the body is 167 mm tall, the height on Motorola's [spec sheet](https://www.abix.com.br/wp-content/uploads/Ficha-XTS5000.pdf) (6.58 × 2.44 in, 167 × 62 mm); the width then matches too. One material, `xts5000` (baseColor, metallicRoughness, normal, 4096²). The Motorola name and logo were removed from all three textures (front, battery and the embossed marks on the housing and antenna), covered with the surface next to them; the "XTS 5000" labels stay. The download's metalness map marks the LCD as metal, which renders it dark; the material leaves metalness out. The meshes are unchanged, only split into parts:

| Part | What it is |
| --- | --- |
| `body`, `top_cover` | housing with the keys and the LCD painted on, top plate |
| `battery` | battery pack on the back |
| `knob_channel`, `channel_base` | channel selector and its fixed dial (numbers 1 to 5), cut apart so only the knob turns |
| `knob_volume`, `volume_base` | on/off/volume knob, leaning 14.7° outwards, and its fixed collar |
| `toggle`, `toggle_base` | the A/B/C switch |
| `key_ptt`, `accessory_cover` | PTT on the left side, connector cover on the right |
| `antenna` | whip antenna |
| `display`, `key_soft`, `key_home`, `key_nav`, `keypad` | markers: copies of those bits of the housing's front, a hair in front of it, which give the radio window its LCD and key regions. The in-game model leaves them out. |

### STP8000

For the `stp8000` addon. A 3D scan in one piece, scaled (1 unit = 55 mm) so the housing is 132 mm tall, the real radio's height (133 mm, German [quick guide](https://digitalfunk.rlp.de/fileadmin/digitalfunk/Downloads/StP_8000_kurz.pdf)); the scan is 6 mm deeper than the real one. Every face was there twice, once per side: one of each pair is left. One material, `stp8000`, with only a base colour (4096²), like the download.

- The scan's photo texture showed mostly the table it lay on. The UV islands were packed anew and the colours baked into them, so the radio fills the texture.
- The Sepura logo was removed above the display and on the battery; the display's scratches and reflections gave way to an even background.
- The knob and the antenna were cut off the housing at a height of 134 mm and the cuts closed.

| Part | What it is |
| --- | --- |
| `body` | housing with battery, keys and LCD, all painted on |
| `knob_volume` | Navi knob, left of the emergency button seen from the front |
| `antenna` | whip antenna |
| `battery` | copy of the housing's back, closed where it was cut, for the battery item; not in the radio's model |
| `display`, `key_power`, `key_context_left`, `key_context_right`, `key_nav`, `key_green`, `key_red`, `keypad` | markers for the radio window's regions, like the XTS 5000's |

### GM3689

For the `gm3689` addon. Imported the same way and turned 180° so the front faces +Y. At 1 unit = 1 cm the housing is exactly the real radio's 169 × 44 × 118 mm, so it isn't scaled otherwise. One material, `gm3689` (baseColor, metallicRoughness, normal, emissive, 1024²). The Motorola name and logo were removed from the front, the speaker grille (a plain disc is left) and the microphone; the "GM3689" label stays. The emissive texture keeps the lit LCD and keys, but not the three LEDs. The pane over the LCD is gone: Arma would draw it opaque. The download is one merged mesh; its loose pieces were grouped into named parts:

| Part | What it is |
| --- | --- |
| `body` | housing with front panel, speaker grille and microphone socket |
| `display` | LCD, 1.6 mm behind the front panel (the window's display region) |
| `knob_volume` | on/off/volume knob |
| `key_up`, `key_down`, `key_p` | the up/down key cut in two, P1 to P4 (four loose parts) |
| `led` | red, yellow and green LED |
| `mic` | microphone with its PTT and cord sleeve, hanging beside the radio |
| `cord` | the coiled cord, hanging 18 cm below the radio; only for the radio window |
| `ground_cord` | our own, shorter cord for the in-game model, whose microphone lies beside it (`GM3689_PARTS` in `tools/build_models.py`); the radio window leaves it out |

## Docs pictures

`python tools/build_docs_pictures.py [radio ...]` draws the labelled radio windows for the docs into `docs/images/<radio>_controls.png` and `<radio>_controls_dark.png` (transparent, in the colours of the docs' light and dark theme; the pages show one each with `#only-light` / `#only-dark`): the window picture with its knob pictures and the LCD's home screen in Arma's `LCD14` font (unpacked from the game's `uifonts_f_data.pbo`; set `ARMA3` to the game folder), with a blue heading, a short text and a line to each control. The lines' ends come from the generated `gui_layout.hpp`; the labels and where their lines turn are set by hand in the script's `RADIOS`. Re-run it after the `gui` step of `build_models.py`. Copied from M3TR Radio Suite.
