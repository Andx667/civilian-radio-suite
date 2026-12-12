# Yaesu VX-8

A rugged dual-band amateur handheld (2 m and 70 cm) with GPS and a short stub antenna, working as an ACRE2 radio. Its upper band talks to ACRE2's Baofeng BF-888S out of the box, and it shows where the last station it heard was.

## Using the radio

The VX-8 works like the ACRE2 radios: pick it up, select it with the ACRE2 radio keys and talk with your PTT key. Open it with ACRE2's *Open radio* key. It plays through its loudspeaker by default, so people near you hear it too; switch to the headset on the AUDIO page.

In the radio window:

![The VX-8 radio window with its controls](images/vx8_controls.png#only-light)
![The VX-8 radio window with its controls](images/vx8_controls_dark.png#only-dark)

| Control | Left click | Right click |
| --- | --- | --- |
| Large knob on top (DIAL) | Next channel of the band | Previous channel |
| Small knob behind the antenna (VOL) | Volume up | Volume down |
| Power key (right of the speaker) | Switch on or off | |
| MENU | Open the menu (home screen); confirm a typed channel, frequency or tone, or switch an option (in the menu) | |
| ▲ / ▼ | Next / previous channel of the band (home screen); next / previous menu page (in the menu, without leaving it) | |
| HM/RV | Delete the last typed digit; with nothing typed, back to the home screen | |
| BAND | Switch between the VHF and the UHF band | |
| APRS (bottom left) | Open the LINK page | |
| Number keys | Type digits on the menu pages | |
| Strip under the keypad | Put in your fullest spare battery (batteries on) | |

The home screen shows RX or TX, the band, the CTCSS tone, the transmit power and the battery on top, the frequency with the channel number, and the channel's name if the mission gave it one. The menu pages are CHAN (type a channel, 1-16), BAND, FREQ (type a frequency within the band), TONE (CTCSS tone), AUDIO (loudspeaker or headset), BAT (battery, with batteries on), GPS (your grid and altitude) and LINK (transmit power, signal strength and the grid of the station you last heard).

## GPS and position reports

The VX-8 knows where it is: the GPS page shows its grid and altitude. Every transmission carries its position, so a VX-8 that hears another VX-8 shows that station's grid on the LINK page, like the real radio's APRS position reports. Stations without GPS (the UV-5R, ACRE2's radios) show no grid.

## Channels and bands

Each preset has 16 channels on each band. BAND switches between them and keeps the channel number.

| Band | Channels | Frequencies | Tone |
| --- | --- | --- | --- |
| VHF | 1-16 | the suite's own: `default` 145.000-145.375 MHz in 25 kHz steps, `default2` 145.400-145.775, `default3` 145.800-146.175, `default4` 146.200-146.575 | none |
| UHF | 1-16 | ACRE2's BF-888S: `default` 400.00-400.15 MHz in 10 kHz steps, `default2` 400.16-400.31, `default3` 400.32-400.47, `default4` 400.48-400.63 | CTCSS 69.3 Hz |

UHF channel *n* is the BF-888S's channel *n* of the same preset. The VHF channels are shared with the Baofeng UV-5R.

To give each side its own channels, call this on every client before the radios are handed out, for example in `initPlayerLocal.sqf`:

```sqf
private _preset = switch (side group player) do {
    case east: {"default2"};
    case west: {"default3"};
    case independent: {"default4"};
    default {"default"};
};
["ACRE_CRS_VX8", _preset] call acre_api_fnc_setPreset;
```

## The real radio and the game

| Real radio | In the game |
| --- | --- |
| 144-148 MHz and 430-450 MHz (VX-8R also 50 and 222 MHz) | 144-148 MHz and 400-450 MHz on the FREQ page: the UHF band reaches down to the BF-888S |
| 5 W | Always 5 W |
| GPS (FGPS-2 add-on on the VX-8R) | Always fitted |
| APRS position and messages | The LINK page shows the last heard station's grid; no messages |
| CTCSS and DCS tones | CTCSS only (ACRE2 has no DCS) |
| FNB-101LI battery, 1100 mAh | About 8 hours, with [batteries](batteries.md) on (CBA setting) |
| Wideband receiver, Bluetooth headset, submersible | Not modelled |
| DIAL and VOL knobs, power key, 18 front keys, side PTT | Both knobs, the power key, ▲ ▼ MENU and the keypad in the radio window; PTT is ACRE2's PTT key |

The receiver's values are those of ACRE2's BF-888S.

## Classnames

| Item | Classname | Use |
| --- | --- | --- |
| Yaesu VX-8 | `ACRE_CRS_VX8` | Inventory item, e.g. `player addItem "ACRE_CRS_VX8"` |
| Yaesu VX-8 (on the ground) | `crs_vx8_item` | Eden and Zeus: *Equipment > Inventory Items*. The radio lying on the ground, to be picked up. |
| VX-8 Battery | `crs_vx8_battery` | Spare battery, e.g. `player addMagazine "crs_vx8_battery"` |

## Model

Based on [Radio Yaesu VX-8](https://sketchfab.com/3d-models/radio-yaesu-vx-8-aff7fc139e114b96ab81834c1ad04670) by Origamix, licensed [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/). Modified: scaled, reduced in detail, split into parts. The battery item is the mod's own stand-in.
