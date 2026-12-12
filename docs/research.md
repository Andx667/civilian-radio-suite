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

## Motorola DP4601e

The limited keypad (LKP) model of the MOTOTRBO DP4000e series. Sources: the [DP4000e datasheet](https://www.motorolasolutions.com/content/dam/msi/docs/EA_Collaterals/ENGLISH/MOTOTRBO/Portables/dp4000e_datasheet_eng.pdf) (07-23) and the DP4600/DP4601e limited keypad user guide (68012007023-FP, February 2021), *Radio Controls*.

| Item | Real value | Source | Used |
| --- | --- | --- | --- |
| Bands (TX) | separate models: VHF 136–174 MHz, 300 MHz 300–360 MHz, UHF 403–527 MHz | datasheet | 136–174 and 400–527 MHz in one radio (see *Decisions*) |
| Transmit power | VHF 5 W, UHF 4 W high; 1 W low | datasheet | 5 W |
| Modes | analogue FM and digital DMR (Tier II/III) | datasheet | analogue only |
| Channels | 1000, in zones; channel selector knob with 16 positions | datasheet, user guide | 16 per band, one per knob position |
| Receiver | analogue sensitivity 0.16 µV (12 dB SINAD) | datasheet | BF-888S values (see *Decisions*) |
| GNSS | GPS and GLONASS, built in on the DP4601e (not the DP4600e) | datasheet | GPS page |
| Battery | IMPRES Li-ion 2100 mAh: 15.0 h analogue VHF, 14.5 h UHF (5/5/90 at high power); NiMH 1400 mAh to Li-ion 3000 mAh options | datasheet | 18 h while silent, ×5 while transmitting: 15 h at 5/5/90 |
| Controls | channel selector knob (outer), on/off/volume knob (next to the antenna), emergency button, side button 1 above the PTT, side buttons 2 and 3 below; front: P1, P2, MENU/OK, BACK/HOME, four-way pad; colour screen | user guide | both knobs and the front keys |
| Size, weight | 130 × 55 × 36 mm, 330 g with the 2100 mAh battery | datasheet | model scaled to 130 mm high |
| Other | Bluetooth, Wi-Fi, man down, AES-256, IP68 | datasheet | not planned |

## Motorola XTS 5000

Model III, with the full keypad. Sources: Motorola's XTS 5000 spec sheets [R3-4-2002A](https://www.abix.com.br/wp-content/uploads/Ficha-XTS5000.pdf) (2002, sheet 1) and a [later one](https://www.ecomeradio.com/Content/upload/pdf/202015814/Motorola-xts5000.pdf) with the VHF and UHF models (sheet 2).

| Item | Real value | Source | Used |
| --- | --- | --- | --- |
| Bands (TX) | separate models: VHF 136–174 MHz, UHF R1 380–470 MHz, UHF R2 450–512 MHz, 700/800 MHz | sheet 2 | 136–174 and 380–470 MHz in one radio (see *Decisions*) |
| Transmit power | VHF 1–6 W, UHF R1 1–5 W | sheet 2 | 5 W |
| Modes | analogue FM and digital ASTRO 25 (P25), encryption | both | analogue only |
| Channels | 1000 (early ones 512); top knob with 16 positions | both | 16 per band, one per knob position |
| Receiver | analogue sensitivity 0.20–0.25 µV (12 dB SINAD) | sheet 2 | BF-888S values (see *Decisions*) |
| GPS | only through an accessory speaker microphone | sheet 2 | none |
| Battery | high capacity NiMH 1800 mAh (NTN8923): 9 h at 5/5/90; NiCd 1525 mAh and Li-ion 1650 mAh: 8 h | sheet 1 | 11 h while silent, ×5 while transmitting: 9 h at 5/5/90 |
| Controls | 16-position channel knob, slanted on/off/volume knob, 2-position concentric switch, 3-position toggle switch, emergency button, side buttons; front: 3 soft keys, 3 navigation keys, 4 × 3 keypad; LCD with 4 lines of 12 characters | both | both knobs and the front keys |
| Size, weight | 6.58 × 2.44 × 1.83 in (167 × 62 × 46 mm) and 12.5 oz (354 g) without battery; NiMH battery 9.53 oz (270 g) | sheet 2 | model scaled to 167 mm high; 624 g |

## Sepura STP8000

The hand-portable of many European police, fire and rescue services (Germany's BOS, Britain's Airwave), a TETRA radio. The scan has no model label; the separate on/off and soft keys above the display and the key layout match the front view in the German [quick guide](https://digitalfunk.rlp.de/fileadmin/digitalfunk/Downloads/StP_8000_kurz.pdf) (Selectric/Sepura, 09/2009), the source for the table. The similar STP9000 has the same size and the same 1160 and 1880 mAh batteries ([product page](https://sepura.com/devices/stp9000-tetra-radio/)).

| Item | Real value | Source | Used |
| --- | --- | --- | --- |
| Bands (TX) | 380–430 MHz | quick guide | 380–430 MHz, and 136–174 MHz (see *Decisions*) |
| Transmit power | up to 1.8 W (class 3L) | quick guide | 1.8 W, the display rounds it to 2W |
| Modes | TETRA, trunked (TMO) and direct (DMO), encryption | quick guide | analogue only: ACRE2 has no TETRA |
| Channels | talk groups in folders | quick guide | 16 per band |
| Receiver | −112 dBm static (−115 dBm typical) | quick guide | BF-888S values (see *Decisions*) |
| GPS | built in, optional | quick guide | built in |
| Battery | standard 1160 mAh and high capacity 1880 mAh | STP9000 page; STP8000: *unverified* | 16 h while silent, ×5 while transmitting (see *Decisions*) |
| Controls | endless Navi knob (volume, menus), on/off and mode key, soft key, two context keys named by the display, four-way pad, green and red phone keys, 12-key keypad; PTT and side key, emergency button between knob and antenna | quick guide | knob, on/off key and the front keys |
| Display | 38 × 30 mm colour TFT, 176 × 220 pixels | quick guide | |
| Size, weight | 133 × 61 × 31 mm, under 250 g with the standard battery; 35 mm, under 275 g with the high capacity one | quick guide | model scaled to 132 mm high; 270 g |

## Motorola GM3689

No manual or data sheet could be read for it; the values come from dealers' pages for the [GM3688](https://www.hi-radio.com/product/motorola-gm3688-mobile-two-way-radio-uhf-vhf-car-vehicle-walkie-talkie/) ([another](https://www.etmyradios.com/motorola-long-range-25w-mobile-radio-gm3688-product/)), its sister model with the same housing, and from the model.

| Item | Real value | Source | Used |
| --- | --- | --- | --- |
| Bands (TX) | separate models: VHF 136–174 MHz, UHF 403–470 MHz | dealers | 136–174 and 400–470 MHz in one radio (see *Decisions*) |
| Transmit power | 1–25 W; high-power versions 25–45 W | dealers | 25 W |
| Channels | 64 (GM3688), 100 (GM3689) | dealers, *unverified* | 16 per band |
| Receiver sensitivity | not found | | BF-888S values (see *Decisions*) |
| Supply | 13.8 V DC from the vehicle, no battery | dealers | only in a vehicle rack or as a station |
| Controls | on/off/volume knob, up/down key, P1 to P4, microphone with PTT on a coiled cord; three LEDs (red, yellow, green); 8-character display | model; display: dealers, *unverified* | knob and keys |
| What P1 to P4 do from the factory | not found (programmable) | | MENU, BAND, LINK, HOME (see *Decisions*) |
| Size, weight | 44 × 169 × 118 mm, 1.01 kg | dealers | model at that size; 1.01 kg |

## ACRE2 reference: Baofeng BF-888S

From ACRE2's source (`addons/sys_bf888s`): 400–470 MHz, 5 W, 16 channels, receiver `sinadRating` −119, `sensitivityMin` −116, `sensitivityMax` −50, 22 cm UHF SMA antenna. Default preset: 400.00–400.15 MHz (0.01 MHz steps), CTCSS 69.3 Hz; presets `default2`… continue at 400.16 MHz.

## Decisions

- **Two bands as a menu switch** (user decision): each radio has a lower band, the suite's own net, and an upper band equal to the BF-888S's channels and tone, so both talk to the BF-888S out of the box.
- **VX-8 upper band reaches 400 MHz** (gameplay, confirmed): the real VX-8 transmits only from 430 MHz, below the BF-888S's 400 MHz channels; the upper band is widened so the VX-8 joins the same net.
- **VX-8 GPS built in** (gameplay): the model's VX-8R needs the FGPS-2 add-on for GPS; the suite treats it as fitted instead of adding an accessory without a model.
- **DP4601e has both bands** (gameplay): the real radio comes as a VHF or a UHF model; the suite's radios all have two bands, so this one has both, and its UHF band reaches down to 400 MHz (the real one starts at 403 MHz) for the BF-888S channels. One transmit power, 5 W.
- **DP4601e receiver** (gameplay): its datasheet sensitivity (0.16 µV, about −123 dBm) would give it more range than ACRE2's own handhelds; it keeps the BF-888S's values like the other CRS radios.
- **DP4601e menu without typing**: it has no number keys, so CHAN, FREQ and TONE only show their value. The real radio's channels are programmed with a computer too; missions change them through the preset.
- **DP4601e P1 and P2**: the real buttons are programmable; P1 switches the band (standing in for zones) and P2 opens the LINK page.
- **XTS 5000 has both bands** (gameplay): the real radio comes as a VHF or a UHF model; like the DP4601e this one has both. The UHF R1 band covers the BF-888S channels as it is. One transmit power, 5 W.
- **XTS 5000 receiver** (gameplay): it keeps the BF-888S's values like the other CRS radios, although its datasheet sensitivity (0.20–0.25 µV, about −121 to −119 dBm) is better.
- **XTS 5000 soft keys**: on the real radio the display names what they do, depending on the programming; here they are MENU, BAND (standing in for zones) and LINK.
- **STP8000 has a VHF band** (gameplay): the real radio only has 380–430 MHz. Like all the suite's radios it gets the VHF band too, so it reaches the suite's own net; its real band covers the BF-888S channels.
- **STP8000 transmit power**: the real 1.8 W, the least of the suite's radios, so it doesn't reach as far. The real radio makes up for it with a network of base stations.
- **STP8000 receiver** (gameplay): the BF-888S's values like the other CRS radios.
- **STP8000 battery**: no running time was found; 16 h is the DP4601e's 18 h scaled from its 2100 mAh to the high capacity battery's 1880 mAh.
- **STP8000 GPS**: optional in the real radio, treated as fitted like the VX-8's.
- **STP8000 keys**: the context keys do what the display says, like on the real radio: the left one is MENU (and confirms in the menu), the right one BAND, in place of the real radio's TMO/DMO. The green key opens the LINK page (the real one shows the call history), the red one ends an input or leaves the menu.
- **GM3689 is never carried** (user decision): it has no battery, so it is only used in a vehicle rack or as a radio station, and can't be taken out of either.
- **GM3689 has both bands** (gameplay): like the DP4601e, its UHF band reaches down to 400 MHz (the real one starts at 403 MHz) for the BF-888S channels. 25 W on both bands.
- **GM3689 receiver** (gameplay): the BF-888S's values like the other CRS radios.
- **GM3689 antenna**: ACRE2's 2.7 m vehicle whip, as on its own vehicle racks; its gain data covers 30–514 MHz, so both bands.
- **GM3689 P1 to P4**: programmable on the real radio; here the display's bottom line names them: MENU, BAND (standing in for zones), LINK and HOME. The real display shows 8 characters; this one shows more, like the suite's other radios.
- **UV-5R model labels**: the download reads "TELEXOM VX-6R" (a made-up brand); the in-game name is still Baofeng UV-5R.
- **Name**: "Baofeng UV-5R" for the walkie-talkie model, which is modelled on it, like ACRE2's "Baofeng BF-888S".
