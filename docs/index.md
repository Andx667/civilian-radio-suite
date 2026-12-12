# Civilian Radio Suite

**Civilian Radio Suite** (CRS) adds civilian radios to ACRE2: the [Baofeng UV-5R](uv5r.md), the [Yaesu VX-8](vx8.md), the [DP4601e](dp4601e.md), the [XTS 5000](xts5000.md) and the [STP8000](stp8000.md) handhelds and the [GM3689](gm3689.md) vehicle radio. They work with ACRE2's own radios, with radio windows and menus like M3TR Radio Suite's.

The project is entirely open-source and any contributions are welcome.

!!! info "Requirements"
    Civilian Radio Suite requires [CBA_A3](https://github.com/CBATeam/CBA_A3/releases/latest) and [ACRE2](https://github.com/IDI-Systems/acre2/releases/latest). [ACE3](https://github.com/acemod/ACE3) is optional: it adds swapping batteries through the interaction menu, and ACRE2 needs it to use the GM3689.

## Features

- Baofeng UV-5R, Yaesu VX-8, DP4601e, XTS 5000 and STP8000 handhelds and the GM3689 vehicle radio as ACRE2 radios, with radio windows like the real radios': turning knobs, clickable keys and a working display
- Two bands, switched in the radio's menu: the upper band works with ACRE2's Baofeng BF-888S out of the box, the lower band is the suite's own net
- Radio menus: channel select, band, frequency and CTCSS tone per channel, headset or loudspeaker, battery and link status
- The GM3689 is built into [vehicles](gm3689.md#in-a-vehicle) (a 25 W rack for vehicle configs and missions to add) or stands as a [radio station](gm3689.md#radio-station), to place in Eden or Zeus; both are used through ACE3's interaction menu
- GPS built into the VX-8, the DP4601e and the STP8000; their LINK page shows the grid of the station last heard, like the VX-8's APRS position reports
- Optional [batteries](batteries.md) that drain while the radio is on, swapped in the radio window or with ACE3
- Inventory items and placeable items for Eden and Zeus
