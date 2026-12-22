# crs_common

The ACRE2 radio implementation shared by all CRS radios (Baofeng UV-5R, Yaesu VX-8, DP4601e, XTS 5000, STP8000, GM3689). A radio addon only adds its config, model and radio window picture. Copied from M3TR Radio Suite's `m3trs_common` and cut down: no swappable or ground spike antennas, or replaced items; added the two bands.

## How it works

### Adding a radio

1. Item (`CfgWeapons`): a class inheriting `ACRE_BaseRadio`, plus `CRS_RADIO_IDS(<class>)` from `main/script_radio_ids.hpp` for the 512 unique ID classes ACRE2 swaps in when a radio is handed out. ACRE2 builds the ID names with `format ["%1_id_%2", ...]`, so that naming is fixed.
2. The classname has to start with `ACRE` (we use `ACRE_CRS_<RADIO>`): ACRE2 ignores every other inventory item when looking for radios (`acre_sys_core_fnc_getGear`, `acre_sys_server_fnc_masterIdTracker`). A radio without the prefix never gets an ID, and nothing errors.
3. ACRE2 component (`CfgAcreComponents`): a class of the same name inheriting `crs_common_radioBase`, which wires every interface to the functions here. The radio sets `name`, `isPackRadio`, receiver (`sinadRating`, `sensitivityMin/Max`), `connectors[]`, `defaultComponents[]` and:
   - `crs_dialog`: its dialog class
   - `crs_transmitPower`: transmit power in mW for its presets
   - `crs_bands[]`: its two bands, `{{min, max}, {min, max}}` in MHz, lower band first, see *Bands*
   - `crs_volumeIsPower`: 1 if volume all the way down switches the radio off (radios without a power switch)
   - `crs_knobImages`: format string for its knob pictures (`%1` knob, `%2` position), usually `QPATHTOF(data\ui\knobs\%1_%2_ca.paa)`
   - `crs_battery`, `crs_batteryLife`, `crs_batteryTransmitFactor`: its battery, see *Batteries*
   - `crs_gpsBuiltIn`: 1 if it has a GPS, see *GPS*
4. Dialog: inherits `crs_common_RadioDialog`, with a picture, LCD controls (`crs_common_LcdText`, `LcdSegment`, `LcdBar`, placed with `LCD_POS`), `crs_common_Knob` controls and the key area (`crs_common_KeyArea`, `KeyPressed`, `crs_keys[] = GUI_KEYS`), all placed from the radio's generated `gui_layout.hpp`. All radio dialogs share the IDD and IDCs in `script_radio.hpp` (`IDC_CHANNEL`, `IDC_VOLUME`, `IDC_POWER`, ...); a radio only adds the controls it has.

`XEH_preInit` registers the presets of every `CfgAcreComponents` class with `crs_isRadio = 1` and adds its battery life setting, so radio addons need no scripts.

### Radio data and presets

- ACRE2 calls the interface functions with `[radioId, event, eventData, radioData]` and syncs `radioData` between machines itself; the functions only read and write that hash.
- Radio data: `channels` (array of channel hashes copied from the preset), `currentChannel` (from 0; see *Bands*), `volume` (knob position 0-1; `getVolume` returns its cube as the gain), `radioOn` (0 off, 0.5 booting, 1 on), `bootStart` (see *Booting*), `speaker` (true: loudspeaker, the default for these civilian handhelds; AUDIO page) and ACRE2's own `ACRE_INTERNAL_RADIOSPATIALIZATION`, which ACRE2 reads by name.
- Presets (`fnc_registerPresets`): all radios share one channel plan (`script_component.hpp`) of two bands, so they are in the same net by default (see *Bands*). Each channel hash holds every key ACRE2's signal code reads (`mode`, `frequencyTX/RX`, `power`, `modulation`, `encryption`, `TEK`, `trafficRate`, `syncLength`, `CTCSSTx/Rx`, `squelch`), so `getChannelData` returns the stored hash without copying. They also hold empty `label`, `name` and `description` for channel names: `acre_api_fnc_setPresetChannelField` only sets keys a channel already has and maps between these names only for ACRE2's own radios, so missions may use any of the three. `getChannelDescription` (ACRE2's `getListInfo` too) shows the first one set, else "Channel n". `menuHome` gives the radio displays its first `CHANNEL_NAME_LENGTH` characters as the `channelName` field. An LCD control whose field is empty shows its config `text` instead, so the MR3000P's FREQUENCY caption turns into the name only when one is set.
- `setChannelData` is a no-op: programming a radio in play isn't supported yet. Presets can be changed with ACRE2's `acre_api_fnc_setPresetChannelField` before radios are created, because `initializeRadio` copies the channels from the preset and the channel keys are ACRE2's standard field names.
- `fnc_getRadioConfig` maps a radio ID to its `CfgAcreComponents` class and caches it, because reception reads the receiver sensitivity many times a second.

### Bands

- Each preset has 32 channels: indexes 0-15 are the lower band, 16-31 the upper band (`CHANNEL_COUNT` = 16 per band). The band of a channel is `floor (index / 16)`; displays, hints and the CHAN page number channels 1-16 within their band and show the band (`BAND_NAMES`, VHF and UHF).
- **Lower band:** the suite's own net, 145.000 MHz upwards in 25 kHz steps, no tone. The four presets continue each other, so missions can give each side its own (default 145.000-145.375, default2 145.400-145.775, ...). It lies inside both radios' VHF band.
- **Upper band:** exactly ACRE2's Baofeng BF-888S presets: 400.00 MHz upwards in 10 kHz steps (default 400.00-400.15, default2 400.16-400.31, ...) with CTCSS 69.3 Hz on TX and RX. A CRS radio on upper channel n of a preset is on the BF-888S's channel n of the same preset.
- Switching (`fnc_menuBand`, the BAND page and the radios' BAND key through `menuKey`'s `band` action) moves `currentChannel` 16 up or down, so the channel number stays. It is ACRE2's own `setCurrentChannel`, synced like any channel change; ACRE2's API sees channels 1-32.
- The channel knob and ▲ / ▼ stay within the band (`fnc_onKnob`); CHAN takes 1-16 of the current band; FREQ accepts frequencies in the current band's limits from the radio's `crs_bands[]`.

### Booting

Switching a radio on boots it with the same timing as ACRE2's AN/PRC-152: it works after 3 s (`BOOT_TIME`, logo on the LCD), and its boot screen ends after 8.25 s (`BOOT_SCREEN_TIME`, progress bar for the last 5.25 s). `fnc_startBoot` sets the on/off state to 0.5 (`RADIO_BOOTING`) and, after `BOOT_TIME`, to 1. ACRE2 only transmits and receives on radios whose state is exactly 1.

- **What boots:** switching on with a knob (`onKnob`), and a switched-on radio getting power: a battery put in or swapped (`insertBattery`, batteries enabled). New radios start on, and `setOnOffState` 1 from outside switches on at once.
- **The final event** is needed although the time is known: on `setOnOffState` ACRE2 clears its cached on/off states and picks up transmissions already running. The timer only sends it if the radio is still in the boot it belongs to (same `bootStart`).
- **No stuck radios:** each machine stores `bootStart` (`CBA_missionTime`) when the state becomes 0.5, and `getOnOffState` returns 1 once `BOOT_TIME` has passed, even if the player who switched it on disconnected. `radioOn` then stays 0.5, so check `radioOn` with `> 0`, and use `getOnOffState` to ask whether the radio is ready.
- **Display:** until `BOOT_SCREEN_TIME` after `bootStart`, `renderGui` sets `GVAR(bootScreen)`, shows the `logo` layout (until `BOOT_TIME`) or the `boot` layout with the fields `name` and `progress`, and resets the menu to the home page. `onKey` ignores the keys meanwhile; the knobs work. This is display only: during the progress bar the radio already sends and receives. The radio station's display is lit while booting.

### Reception

`fnc_handleMultipleTransmissions`: the strongest compatible transmission wins (same modulation, same encryption and key, matching CTCSS tone if set). With ACRE2's interference setting on, it keeps `best / (best + others)` of its strength. Anything below the radio's `sensitivityMin` (plus the channel squelch) is dropped. `fnc_setReceiving` plays the squelch clicks when reception starts or stops.

### Radio window

`fnc_openGui` opens the radio's `crs_dialog` and sets the radio's menu pages (`GVAR(menuOrder)`: `GVAR(allMenuPages)` without GPS and BAT for radios without one); `fnc_renderGui` fills the LCD, turns the knobs and sets the tooltips; `fnc_onKnob` handles `channel`, `volume` and `power` clicks (left click up, right click down). `power` is a power key (the VX-8's and the STP8000's, `IDC_POWER`): a left click switches the radio off, or on with the boot. M3TR's OFF / RX / RX-TX mode switch is gone: neither CRS radio has one. While the window is open, a PFH runs `renderGui` every 0.25 s (`LCD_REFRESH_INTERVAL`), so reception, transmission and battery show live; it removes itself when the window closes.

**LCD.** The build takes the fixed reading baked into the texture off the window picture, and the dialog draws its own in Arma's `LCD14` (14-segment) font, laid out like the original's home screen. Controls with `crs_lcd = 1` are hidden while the radio is off. A control with an `crs_field` shows that field of the current menu page: text controls through `crs_format`, bars (`LcdBar`) as 0-1, segments (`crs_segment = n`) while the value is at least n. Controls without a field are the radio's fixed markings (`CH`, `BAT`, ...). `renderGui` collects the LCD controls once per window.

**Keys and menu.** One invisible button (`IDC_KEYS`) covers the keypad (`GUI_KEYPAD`, around all keys); it must not overlap a knob, or it takes the knob's clicks. `fnc_onKey` finds the key under the mouse in the dialog's `crs_keys[]` (`{name, x, y, w, h}`, fractions of the keypad region, generated by the build from the key objects), darkens it briefly (`IDC_KEY_PRESSED`) and clicks. While the radio is on, it looks the key up in the dialog's `crs_keyActions[]` (`{key, action, digit}`) and passes action and digit to `fnc_menuKey`. So the radios differ only in config: the manpacks' four-way pad turns pages like the real radio's (`prev`, `next`, `home`, `last`) and its number keys type; the MR3000P's keys type their digits (CAL 1 ... SET 0) and some also have an action (SEL `next`, ↑ ↓ `up` `down`); those type only once something is typed, so they still turn pages (`menuKey`). On the menu pages `up` / `down` are the next / previous page and skip the home page, so they can't end up changing the channel by accident; on the home page they change the channel. ESC/CLR is `clear`, ENT `enter` on both.

`fnc_menuKey` gives the key to the current page first (`GVAR(menuPage)`, a function in `GVAR(menuPages)`); a page returns whether it used it. Otherwise `next`, `prev`, `home` and `last` move through `GVAR(menuOrder)`, `up` / `down` through its menu pages only, and `clear` goes home. `menu` (the UV-5R's MENU key) opens the menu from the home page and is `enter` on the menu pages, like on the real radio; `band` switches the band on any page. A page takes `["render"]` and returns the LCD fields as a hashmap, or `["key", action, digit]`. The home page uses the LCD's home layout; all other pages share the menu layout (`crs_page = "menu"` controls: `title`, `number` (filled in by `renderGui`, e.g. `2/8`), `line1`, `line2`, `hint`, `enter`). `enter` is what the enter key does on the page (e.g. `SET`), empty if nothing: a dialog with a control for it shows it above its soft key (XTS 5000, STP8000), for the others `renderGui` adds it to the hint as `MENU = SET`. `GVAR(menuInput)` holds typed digits (cleared on page change and when the window opens); `GVAR(menuDigits)` is whether the radio has keys that type (any `crs_keyActions[]` entry with a digit, set by `openGui`), and CHANNEL, FREQUENCY and TONE leave out their "MENU = SET" hint without them; `GVAR(menuMessage)` a one-off message shown as the hint until the next key. The LCD texts are the radio's own wording, not translated.

| Page | Function | Keys |
|---|---|---|
| HOME | `fnc_menuHome` | `up` / `down`: channel within the band |
| CHAN | `fnc_menuChannel` | digits (1-16 of the current band), `enter` switches channel, `clear` deletes a digit |
| BAND | `fnc_menuBand` | `enter` switches between the lower and the upper band (also the `band` key action on any page) |
| FREQ | `fnc_menuFrequency` | six digits (`###.###` MHz), `enter` sets the current channel's frequency within its band, `clear` deletes a digit |
| TONE | `fnc_menuTone` | four digits (`###.#` Hz) or `0` for off, `enter` sets the current channel's CTCSS tone (one of `CTCSS_TONES`), `clear` deletes a digit |
| AUDIO | `fnc_menuAudio` | `enter` switches between headset and loudspeaker: synced radio state `speaker`, read by `fnc_isExternalAudio` |
| BAT | `fnc_menuBattery` | none: charge and time left |
| GPS | `fnc_menuGps` | none: grid and altitude from `fnc_getGpsPosition`, or no fix; only on radios with a GPS |
| LINK | `fnc_menuLink` | none: transmit power, received or last signal in dBm (`handleMultipleTransmissions` keeps it as scratch `signal`), grid of the last heard station (scratch `heardPosition`: `fnc_getGpsPosition` of the transmitting radio, taken when reception of a new transmitter starts, `[]` without a fix); the grid only on radios with a GPS (the VX-8's APRS position reports) |

**Frequencies and tones.** FREQ only accepts frequencies in the current band (`crs_bands[]`, MHz), TONE only the standard CTCSS tones (`CTCSS_TONES`, stored as the list's own value so it compares equal with ACRE2's radios). Channel hashes can't be sent over the network, so the changes are the radio states `frequencies` (`[channel index, MHz]`) and `tones` (`[channel index, Hz]`, 0 = off), set with `setState`, so every machine and JIP get them. `fnc_applyChannelSettings` gives the channel a local copy with that frequency (TX and RX) and tone (`CTCSSTx` and `CTCSSRx`), cached per channel in scratch data. The cache must be an array (or ACRE2 hash): ACRE2's garbage collector deletes every ACRE2 hash it can't reach through arrays and hashes. Lower-band presets have no tone; the upper band has the BF-888S's 69.3 Hz. ACRE2's other radios send and require 250.3 Hz by default, so talking to them needs that tone set on TONE. ACRE2's `setChannelData` stays unsupported.

Knobs turn by swapping pictures: each knob has a picture control (`IDC_CHANNEL_PICTURE`, `IDC_VOLUME_PICTURE`) under its invisible button, and `renderGui` shows the frame for the current state: the channel's number within its band (index mod 16) and `round (volume / 0.2)`. The frames come from the `gui` step of `tools/build_models.py`, which also fixes the positions' angles. `renderGui` runs on every change from the window and on the LCD refresh, so changes made elsewhere (keybinds, API) show too.

**Battery animation** (from M3TR, for a battery that shows in the window like ACRE2's AN/PRC-343 handle; neither CRS radio uses it, both carry the battery on the back). The window picture is rendered without the battery; a picture control (`IDC_BATTERY_PICTURE`) shows it, and `renderGui` hides it while no battery is in. `fnc_changeBattery`, called by the batteries addon's ACE3 actions and by the battery button, opens the window and flips that picture through `crs_batteryFrames` frames (`battery_<n>` in the knob pictures) with a PFH: the battery slides down and fades out (fading uncovers the picture without battery), the code that changes the battery runs, and if a battery is in afterwards it slides back on (`BATTERY_SLIDE_TIME`, `BATTERY_SWAP_PAUSE`). `GVAR(batteryAnimating)` keeps `renderGui` off the picture meanwhile. If the window closes early, the battery is still changed. Radios whose dialog has no frames (both CRS radios) change it straight away.

A battery button (`IDC_BATTERY`) calls `fnc_onBattery`; the dialog's `crs_batteryButton` says what it does. `"slot"` (from M3TR, for a battery that shows: an invisible button on `GUI_BATTERY_VISIBLE`, from a mask render): left click takes the battery out, or without one puts in the fullest the player carries. `"swap"` (UV-5R and VX-8: their windows don't show the battery): always puts in the fullest, swapping the one in it, and clicks. It works while the radio is off, unlike the keys, so a dead radio can get a new battery. Like the ACE3 entries, only with batteries enabled and for carried radios; `renderGui` hides the button otherwise and sets its tooltip.


### GPS

- A radio's GPS has a fix if it has one (`crs_gpsBuiltIn = 1`, the VX-8 and the DP4601e: the real VX-8R takes the FGPS-2 add-on, treated as fitted). `fnc_getGpsPosition` returns the radio object's position ASL then (its carrier, or the radio on the ground), `[]` otherwise.
- Its own position goes out with its transmissions: a receiving radio with a GPS shows the grid of the station last heard on LINK, like the VX-8's APRS position reports.

### Racks and stations

From M3TR Radio Suite (through ER-315 Radio), cut down to what the GM3689 needs.

- A rack is a `CfgAcreComponents` class inheriting `crs_common_rackBase` and a `CfgVehicles` class of the same name inheriting `ACRE_BaseRack`, with `CRS_RADIO_IDS`. It sets `connectors[]` (`Antenna`, then `Radio` with `CONNECTOR_CRS_RACK`), `defaultComponents[]` (its antenna) and `crs_radios[]`, the radio classes it takes. The radio has a third connector of the same type. The connector type is our own number (104), so other mods' racks don't take the radio and ours takes nothing else.
- `fnc_rackInitialize`: ACRE2's `initializeRack`, but with the rack's own antenna when the vehicle gives none (ACRE2 alone would attach none), and with `isRadioRemovable` always false: the radio in a CRS rack can't be taken out, whatever the vehicle's entry says. ACRE2 then offers neither mounting nor unmounting, so a rack needs its radio from the start (`mountedRadio`).
- `fnc_rackMountRadio` connects rack and radio when the rack is set up, so the radio uses the rack's antenna. `fnc_rackMountableRadio` only lets in the radios in `crs_radios[]`.
- Stations (`crs_common_stationBase`, a ThingX, from Western Radio Suite) are objects with an `AcreRacks` class: one rack, position `"external"` (usable from outside within ACRE2's 10 m), radio mounted. ACRE2 sets up a vehicle's racks only when a player gets in, so `XEH_postInit` sets up every station on the server with `acre_api_fnc_initVehicleRacks` (public), once a player is in the mission (it hands the setup to a player; a dedicated server starts without). ACRE2 adds its Racks menu to the class's ACE `ACE_MainActions` node, which `compat_ace` gives the stations.

### ACRE2 internals used

ACRE2 has no public API for implementing radios; its own guide ("Creating New Radio") builds radios on these functions, all marked `Public: No`. This is a deliberate exception to the "public functions only" rule. Check them when updating ACRE2:

- `acre_sys_data_fnc_dataEvent`, `guiDataEvent`, `guiInteractEvent`, `getPresetData`, `registerRadioPreset`, `getScratchData`, `setScratchData`
- `acre_sys_radio_fnc_canOpenRadio`, `radioExists`, `setRadioOpenState`, `canUnitTransmit`, `canUnitReceive`, `playRadioSound`, `getRadioObject`
- `acre_sys_sounds_fnc_loadSound`, `playSound`; `acre_main_fnc_fastHashCreate`, `fastHashCopy`
- `acre_sys_rack_fnc_initializeRack`, `getState`, `setState`, `attachComponent`, `getMountedRadio`; `acre_sys_components_fnc_attachComplexComponent`
- Settings `acre_sys_core_defaultRadioVolume`, `fullDuplex`, `interference`

The code is our own implementation of that interface. ACRE2 and this mod are both GPL-3.0; code adapted from ACRE2 keeps its original author in the function header.

### Batteries

- **Settings:** batteries are opt-in.
  - `crs_common_batteries` turns them on. It's global and needs a mission restart.
  - Each radio gets its own battery life setting, `crs_common_batteryLife_<radio class>`, in hours. They're added in `initSettings.inc.sqf`, with the radio's `crs_batteryLife` as the default.
- **Radio config:** `crs_battery` (its battery item), `crs_batteryLife` (hours) and `crs_batteryTransmitFactor` (how many times faster transmitting drains).
- **Battery items:** a battery item is a magazine (`CfgMagazines`, `count = 100`) whose round count is its charge in percent. So each battery keeps its own charge in inventories and containers, and Arma syncs it.
- **Charge, without ticking:**
  - Radio data `battery` holds `[item, charge 0-1, CBA_missionTime]`, with the item `""` when the battery is taken out. The charge is the one at that time.
  - `fnc_getBatteryCharge` works out the current charge. A radio that is on and has a battery drains `1 / life` per second.
  - `getState "batteryCharge"` returns that charge (-1 without a battery), so other code doesn't need the radio data.
- **Keeping machines in step:** ACRE2 replays data events on every machine, so the battery state is one value computed on the machine that changes it, sent with `setStateCritical`: ACRE2 holds plain `setState` changes back for up to 5 s, and other machines would mute a radio that just got a battery (ACRE2's receivers check the sender's radio with their own copy of its data).
  - `fnc_updateBattery` stores the charge up to now before anything that changes how the battery drains.
  - It also runs after PTT up, where it subtracts the transmission's extra drain: `crs_batteryTransmitFactor - 1` times its length. `handlePTTUp` sends that drain with the CBA event `crs_common_transmitDrain` to the machine of the radio's holder (`acre_sys_radio_fnc_getRadioObject`), which stores it: on a radio used by someone else (ACRE2's external use) the transmitting machine's copy may not yet have the holder's last battery change, and writing the whole battery state from it would undo that change.
  - `setOnOffState` is itself an event that runs on every machine, so it updates the radio data directly.
- **Empty radios:** `getOnOffState` reports a switched-on radio as off while its charge is 0 or it has no battery. A radio class without `crs_battery` gets no `battery` state and no battery life setting, and ignores batteries. The power switch stays where the player put it: `onKnob` toggles it from the radio state `radioOn`, not `getOnOffState`, so an empty radio can still be switched off. The window's battery button works for radios carried by `acre_player`, the unit whose window is open, also under Zeus remote control.
  - So an empty radio goes off on every machine at the same time, without any network message.
  - Switching it on again does nothing until it gets a battery with charge left.
  - The LCD shows the charge as battery bars, blinking below 10 %.
- **Notification:** `fnc_checkBatteries` runs every 10 s on clients while batteries are enabled. It notifies the player once when one of their radios (`acre_api_fnc_getCurrentRadioList`) runs empty while switched on.
- **Swapping:** `fnc_insertBattery` and `fnc_removeBattery` swap the radio's battery with one from the unit's inventory.
  - The ACE3 swap actions live in `crs_compat_ace`.
  - To remove a magazine with a given round count, they use `addMagazineAmmoCargo` with -1 on the container that holds it.

## Known limits

- No channel programming on a radio in play; channels come from the preset.
- No encryption.
- Transmit drain is counted at PTT up, so a nearly empty radio finishes its transmission and switches off afterwards.
