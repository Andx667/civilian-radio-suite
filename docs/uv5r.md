# Baofeng UV-5R

A cheap dual-band civilian handheld (VHF and UHF) with a short stub antenna, working as an ACRE2 radio. Its UHF band talks to ACRE2's Baofeng BF-888S out of the box.

## Using the radio

The UV-5R works like the ACRE2 radios: pick it up, select it with the ACRE2 radio keys and talk with your PTT key. Open it with ACRE2's *Open radio* key. It plays through its loudspeaker by default, so people near you hear it too; switch to the headset on the AUDIO page.

In the radio window:

![The UV-5R radio window with its controls](images/uv5r_controls.png#only-light)
![The UV-5R radio window with its controls](images/uv5r_controls_dark.png#only-dark)

| Control | Left click | Right click |
| --- | --- | --- |
| Knob on top | Volume up | Volume down |
| MENU | Open the menu (home screen); confirm a typed channel, frequency or tone, or switch an option (in the menu) | |
| ▲ / ▼ | Next / previous channel of the band (home screen); next / previous menu page (in the menu, without leaving it) | |
| EXIT | Delete the last typed digit; with nothing typed, back to the home screen | |
| BAND | Switch between the VHF and the UHF band | |
| Number keys | Type digits on the menu pages | |
| Strip under the keypad | Put in your fullest spare battery (batteries on) | |

Turning the volume all the way down switches the radio off.

The home screen shows RX or TX, the band, the CTCSS tone, the transmit power and the battery on top, the frequency with the channel number, and the channel's name if the mission gave it one. The menu pages are CHAN (type a channel, 1-16), BAND, FREQ (type a frequency within the band), TONE (CTCSS tone), AUDIO (loudspeaker or headset), BAT (battery, with batteries on) and LINK (transmit power and signal strength).

## Channels and bands

Each preset has 16 channels on each band. BAND switches between them and keeps the channel number.

| Band | Channels | Frequencies | Tone |
| --- | --- | --- | --- |
| VHF | 1-16 | the suite's own: `default` 145.000-145.375 MHz in 25 kHz steps, `default2` 145.400-145.775, `default3` 145.800-146.175, `default4` 146.200-146.575 | none |
| UHF | 1-16 | ACRE2's BF-888S: `default` 400.00-400.15 MHz in 10 kHz steps, `default2` 400.16-400.31, `default3` 400.32-400.47, `default4` 400.48-400.63 | CTCSS 69.3 Hz |

UHF channel *n* is the BF-888S's channel *n* of the same preset, so the two radios talk to each other without any setup. The VHF channels are shared with the Yaesu VX-8.

ACRE2 itself has no radios for a particular side: all sides use the same radios and are kept apart by giving them different presets. To do that for the UV-5R, call this on every client before the radios are handed out, for example in `initPlayerLocal.sqf`:

```sqf
private _preset = switch (side group player) do {
    case east: {"default2"};
    case west: {"default3"};
    case independent: {"default4"};
    default {"default"};
};
["ACRE_CRS_UV5R", _preset] call acre_api_fnc_setPreset;
```

These are the presets ACRE2's `acre_api_fnc_setupMission` gives its own radios (it leaves the BF-888S out). If the mission gives the BF-888S the same preset per side, each side's UHF channels still match its BF-888S.

## The real radio and the game

| Real radio | In the game |
| --- | --- |
| 136-174 MHz and 400-520 MHz | Frequencies in both bands on the FREQ page |
| 4 W high, 1 W low | Always 4 W |
| 128 memory channels | 16 channels per band and preset |
| CTCSS and DCS tones | CTCSS only (ACRE2 has no DCS) |
| 1800 mAh Li-ion battery | About 12 hours, with [batteries](batteries.md) on (CBA setting) |
| FM broadcast radio, flashlight, VOX, dual watch | Not modelled |
| Keypad, VFO/MR, A/B and BAND keys, side PTT, CALL and MONI | Keypad and BAND in the radio window; PTT is ACRE2's PTT key |

The receiver's values are those of ACRE2's BF-888S.

## Classnames

| Item | Classname | Use |
| --- | --- | --- |
| Baofeng UV-5R | `ACRE_CRS_UV5R` | Inventory item, e.g. `player addItem "ACRE_CRS_UV5R"` |
| Baofeng UV-5R (on the ground) | `crs_uv5r_item` | Eden and Zeus: *Equipment > Inventory Items*. The radio lying on the ground, to be picked up. |
| UV-5R Battery | `crs_uv5r_battery` | Spare battery, e.g. `player addMagazine "crs_uv5r_battery"` |

## Model

Based on [Handheld portable radio (walkie-talkie)](https://sketchfab.com/3d-models/handheld-portable-radio-walkie-talkie-282d16b8d5a84343953eb6d8d135722a) by Andrzej Borkowski (abg_3d), licensed [CC BY-NC 4.0](https://creativecommons.org/licenses/by-nc/4.0/): non-commercial use only. Modified: scaled, reduced in detail, split into parts.
