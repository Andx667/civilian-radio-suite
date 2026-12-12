# Batteries

Each handheld comes with a full battery. With batteries enabled, the battery drains while the radio is switched on, and an empty radio switches off until its battery is swapped.

!!! info "Requirements"
    Batteries are off by default: enable them in the CBA settings. Batteries can be swapped in the radio window, or through the [ACE3](https://github.com/acemod/ACE3) interaction menu, which also lets you pick which battery.

| Battery | Classname | Fits | Battery life (default) |
|---|---|---|---|
| UV-5R Battery | `crs_uv5r_battery` | Baofeng UV-5R | 12 hours |
| VX-8 Battery | `crs_vx8_battery` | Yaesu VX-8 | 8 hours |
| DP4601e Battery | `crs_dp4601e_battery` | DP4601e | 18 hours |
| XTS 5000 Battery | `crs_xts5000_battery` | XTS 5000 | 11 hours |
| STP8000 Battery | `crs_stp8000_battery` | STP8000 | 16 hours |

Each radio only takes its own battery. The [GM3689](gm3689.md) has none: it is never carried.

## Settings

*Options > Addon Options > Civilian Radio Suite > Batteries*:

| Setting | Default | What it does |
|---|---|---|
| Batteries | off | Turns batteries on. Changing it needs a mission restart. |
| Baofeng UV-5R battery life (hours) | 12 | How long a full battery lasts in a radio that is switched on and only receiving. |
| Yaesu VX-8 battery life (hours) | 8 | The same for the VX-8. |
| DP4601e battery life (hours) | 18 | The same for the DP4601e. |
| XTS 5000 battery life (hours) | 11 | The same for the XTS 5000. |
| STP8000 battery life (hours) | 16 | The same for the STP8000. |

The defaults are about the real radios'. Most missions are shorter: lower the battery life to make batteries matter.

!!! note "Accelerated time of day"
    Battery life counts mission time, not the time of day. If the mission speeds up the day (`setTimeMultiplier`, e.g. the server's time acceleration), a battery still lasts the set hours of real time. With ×10 acceleration, a 12-hour battery lasts 120 in-game hours. To get a battery life in in-game hours, divide by the multiplier: about 1.2 hours for 12 in-game hours at ×10. `skipTime` doesn't drain batteries either.

## How batteries drain

- A battery drains while its radio is switched on.
- Transmitting drains it 5 times as fast as receiving.
- A radio that is switched off doesn't drain.

The charge shows as battery bars on the radio's display and on the BAT menu page. Below 10% they blink. When a battery runs empty, the radio switches off and you get a notification. It stays off until it gets a battery with charge left.

A radio left switched on boots again after its battery is put in or swapped. It can send and receive after 3 seconds; the start screen lasts about 8 seconds.

## Swapping

### In the radio window

All the handhelds carry the battery on the back, so the window doesn't show it. Click the strip under the keypad (the model label) to put in the fullest battery you carry; a battery already in the radio goes back to your inventory. This also works while the radio is off with an empty battery. The tooltip shows what a click does.

### With ACE3

Open ACE3 self interaction (default <kbd>Ctrl</kbd>+<kbd>Win</kbd>) > *Radios* (ACRE2's radio menu) > your radio > *Battery: ...*. It shows the charge, and inside:

- *Remove battery* takes the battery out and puts it in your inventory (on the ground if you have no room). Without a battery the radio is off.
- *Insert battery* / *Swap to battery* puts in a battery you carry, one entry per charge level, fullest first. A battery already in the radio goes back to your inventory with its charge.

## Spare batteries

A battery is a magazine: its round count is its charge in percent, and it keeps its charge when it is taken out, handed over or put in a crate. The inventory shows it like a partly used magazine.

```sqf
player addMagazine "crs_uv5r_battery";            // full
player addMagazine ["crs_vx8_battery", 50];       // half charged
_crate addMagazineCargoGlobal ["crs_uv5r_battery", 4];
```

There is no charger: a spare battery keeps the charge it has.
