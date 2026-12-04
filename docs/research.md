# Research

Real-radio values the suite follows. Every value needs a source before it goes into config; until then it's marked *unverified*. A value that deliberately differs from the real radio says why under *Decisions*.

## Baofeng UV-5R

| Item | Real value | Source | Used |
| --- | --- | --- | --- |
| Bands (TX) | 136–174 MHz and 400–480 MHz (later batches 400–520 MHz) | *unverified* | |
| Transmit power | 4 W high, 1 W low | *unverified* | |
| Memory channels | 128 | *unverified* | |
| Tones | 50 CTCSS, 105 DCS | *unverified* | CTCSS only (ACRE2 has no DCS) |
| Battery | 7.4 V Li-ion, 1800 mAh | *unverified* | |
| Controls | volume/power knob (no channel knob), 16-key keypad (MENU ▲ ▼ EXIT, digits, ★ #), VFO/MR, A/B and BAND keys, side PTT, CALL and MONI | model | |
| Size | 58 × 110 × 32 mm | *unverified* | model scaled to it |
| Extras | FM broadcast receiver 65–108 MHz, flashlight, VOX, dual watch | *unverified* | not planned |

## Yaesu VX-8

The model is the original VX-8R (labels "FM TRANSCEIVER VX-8", display 144/430 MHz) with a Diamond SRH805S stub antenna. The VX-8R takes GPS as the FGPS-2 add-on; the suite treats it as fitted (see *Decisions*).

| Item | Real value | Source | Used |
| --- | --- | --- | --- |
| Bands (TX) | VX-8R/DR: 50, 144, 222 (US) and 430 MHz; VX-8GR: 144–148 and 430–450 MHz | *unverified* | |
| Receive | 0.5–999 MHz (wideband) | *unverified* | |
| Transmit power | 5 W (1.5 W on 222 MHz) | *unverified* | |
| APRS | built-in 1200/9600 baud TNC | *unverified* | LINK page: grid of the last station heard |
| GPS | VX-8GR built in; VX-8R/DR via FGPS-2 add-on | *unverified* | GPS page |
| Battery | FNB-101LI, 7.4 V Li-ion, 1100 mAh | *unverified* | |
| Size | 60 × 95 × 24 mm (without knobs and antenna) | *unverified* | model scaled to 95 mm high: 58 × 95 × 24 mm (it measured 34 mm deep while turned 11.8°, see assets/README.md) |
| Other | submersible (IPX7), Bluetooth headset (R/DR) | *unverified* | not planned |

## ACRE2 reference: Baofeng BF-888S

From ACRE2's source (`addons/sys_bf888s`): 400–470 MHz, 5 W, 16 channels, receiver `sinadRating` −119, `sensitivityMin` −116, `sensitivityMax` −50, 22 cm UHF SMA antenna. Default preset: 400.00–400.15 MHz (0.01 MHz steps), CTCSS 69.3 Hz; presets `default2`… continue at 400.16 MHz.

## Decisions

- **Two bands as a menu switch** (user decision): each radio has a lower band, the suite's own net, and an upper band equal to the BF-888S's channels and tone, so both talk to the BF-888S out of the box.
- **VX-8 upper band reaches 400 MHz** (gameplay, confirmed): the real VX-8 transmits only from 430 MHz, below the BF-888S's 400 MHz channels; the upper band is widened so the VX-8 joins the same net.
- **VX-8 GPS built in** (gameplay): the model's VX-8R needs the FGPS-2 add-on for GPS; the suite treats it as fitted instead of adding an accessory without a model.
- **UV-5R model labels**: the download reads "TELEXOM VX-6R" (a made-up brand); the in-game name is still Baofeng UV-5R.
- **Name**: "Baofeng UV-5R" for the walkie-talkie model, which is modelled on it, like ACRE2's "Baofeng BF-888S".
