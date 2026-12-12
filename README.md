# Civilian Radio Suite

<p align="center">
    <img src="./img/banner.jpg" alt="Civilian Radio Suite">
</p>

<p align="center">
    <a href="https://github.com/Andx667/civilian-radio-suite/issues">
        <img src="https://img.shields.io/github/issues-raw/Andx667/civilian-radio-suite.svg?style=flat-square&label=Issues" alt="Civilian Radio Suite Issues">
    </a>
    <a href="https://steamcommunity.com/sharedfiles/filedetails/?id=3850659974">
        <img src="https://img.shields.io/steam/downloads/3850659974.svg?style=flat-square&label=Downloads" alt="Civilian Radio Suite Downloads">
    </a>
    <a href="https://github.com/Andx667/civilian-radio-suite/blob/main/LICENSE">
        <img src="https://img.shields.io/badge/License-GPL--3.0-blue?style=flat-square" alt="Civilian Radio Suite License">
    </a>
    <br>
    <img src="https://img.shields.io/github/actions/workflow/status/Andx667/civilian-radio-suite/check.yml?style=flat-square&label=Check" alt="Check">
    <img src="https://img.shields.io/github/actions/workflow/status/Andx667/civilian-radio-suite/validate.yml?style=flat-square&label=Validate" alt="Validate">
</p>

__Requires__ [CBA_A3](https://github.com/CBATeam/CBA_A3) and [ACRE2](https://github.com/IDI-Systems/acre2). [ACE3](https://github.com/acemod/ACE3) is optional: it adds swapping batteries through the interaction menu, and ACRE2 needs it to use the GM3689.

__Civilian Radio Suite__ (CRS) adds civilian radios to ACRE2: the Baofeng UV-5R, the Yaesu VX-8, the DP4601e, the XTS 5000 and the STP8000 handhelds and the GM3689 vehicle radio. They work with ACRE2's own radios, with radio windows and menus like M3TR Radio Suite's.

The project is entirely __open-source__ and any contributions are welcome.

Radio Matrix: <https://radio.andx.eu>
Documentation: <https://andx667.github.io/civilian-radio-suite/>
Steam Workshop: <https://steamcommunity.com/sharedfiles/filedetails/?id=3850659974>
Discord: <https://discord.gg/ag4v6kxYAa>

## Features

- Baofeng UV-5R, Yaesu VX-8, DP4601e, XTS 5000 and STP8000 handhelds and the GM3689 vehicle radio as ACRE2 radios, with radio windows like the real radios': turning knobs, clickable keys and a working display
- Two bands, switched in the radio's menu: the upper band works with ACRE2's Baofeng BF-888S out of the box, the lower band is the suite's own net
- Radio menus: channel select, band, frequency and CTCSS tone per channel, headset or loudspeaker, battery and link status
- The GM3689 is built into vehicles (a 25 W rack for vehicle configs and missions to add) or stands as a radio station, to place in Eden or Zeus; both are used through ACE3's interaction menu
- GPS built into the VX-8, the DP4601e and the STP8000; their LINK page shows the grid of the station last heard, like the VX-8's APRS position reports
- Optional batteries that drain while the radio is on, swapped in the radio window or with ACE3
- Inventory items and placeable items for Eden and Zeus

Report bugs and ideas in the [issues](https://github.com/Andx667/civilian-radio-suite/issues).

## Contributing

For new contributors, see the [Contributing Setup & Guidelines](./.github/CONTRIBUTING.md). The models are built from the Blender sources in `assets/` with `tools/build_models.py`, the promo images with `tools/promo/build_promo.py`, the labelled pictures in the docs with `tools/build_docs_pictures.py` (see [assets/README.md](./assets/README.md)).

## Credits

- Baofeng UV-5R: [Handheld Portable Radio – Walkie Talkie](https://sketchfab.com/3d-models/handheld-portable-radio-walkie-talkie-282d16b8d5a84343953eb6d8d135722a) by Andrzej Borkowski, licensed [CC BY-NC 4.0](https://creativecommons.org/licenses/by-nc/4.0/); modified: scaled, reduced in detail, split into parts
- Yaesu VX-8: [Radio Yaesu VX-8](https://sketchfab.com/3d-models/radio-yaesu-vx-8-aff7fc139e114b96ab81834c1ad04670) by Origamix, licensed [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/); modified: scaled, reduced in detail, split into parts
- DP4601e: [Walkie Talkie Radio Motorola DP4601e 3D model](https://sketchfab.com/3d-models/walkie-talkie-radio-motorola-dp4601e-3d-model-978afc922f974987bda03bed9e24cdc6) by Chernix, licensed [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/); modified: scaled, reduced in detail, split into parts
- XTS 5000: [Walkie Talkie XTS5000](https://sketchfab.com/3d-models/walkie-talkie-xts5000-9d0cff6aca644d5899b443f0d92d5888) by zombitt, licensed [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/); modified: scaled, reduced in detail, split into parts, brand marks removed
- STP8000: [Sepura Radio](https://sketchfab.com/3d-models/sepura-radio-9e9ecff836944840a7fe8b1fcdfa66c5) by marikav, licensed [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/); modified: scaled, reduced in detail, split into parts, texture repacked and its display cleaned up, brand marks removed
- GM3689: [Motorola GM3689 VHF/UHF Radio](https://sketchfab.com/3d-models/motorola-gm3689-vhfuhf-radio-a4e40c7fa77046a2b8b0a85c4837443b) by Rodrigo Arantes, licensed [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/); modified: scaled, reduced in detail, split into parts, brand marks removed, shorter cord added for the station
- The shared radio code is based on [M3TR Radio Suite](https://github.com/Andx667/m3tr-radio-suite), the model pipeline on [Russian Radio Suite](https://github.com/Andx667/russian-radio-suite)

## License

Civilian Radio Suite is licensed under the [GNU General Public License v3.0](./LICENSE), like ACRE2. The models and textures are based on assets licensed CC BY 4.0 and CC BY-NC 4.0, see [Credits](#credits); because of the latter the mod may only be distributed non-commercially.
