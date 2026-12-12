# crs_compat_ace

ACE3 support: swapping radio batteries through the ACE3 interaction menu, and the interaction node the radio stations need. The battery logic itself (charge, drain, settings, empty radios switching off) is in `crs_common`; this addon is the player side. Copied from M3TR Radio Suite's `m3trs_batteries`.

It needs ACE3 and is loaded only when ACE3 is (`skipWhenMissingDependencies`). Without ACE3, batteries still drain if enabled and are swapped only in the radio windows (`crs_common_fnc_onBattery`).

## How it works

- Gives the stations (`crs_common_stationBase`) the ACE interaction node `ACE_MainActions`. ACRE2 adds its Racks menu there (`acre_sys_rack_fnc_initActionVehicle`), and plain props (ThingX) don't have it. ACRE2's racks are used only through ACE's interaction menu, so without ACE3 a station's radio can't be used; that is ACRE2's requirement.
- An object action on the player at `["ACE_SelfActions", "ACRE_Interact", <radio ID>]` for each carried CRS radio (`crs_common_fnc_getCarriedRadios`), added on CBA's `loadout` and `unit` player events, never removed, and hidden while the radio isn't carried.
- Only while batteries are enabled (`crs_common_batteries`): the player events are added after `CBA_settingsInitialized`, and the setting needs a mission restart to change.
- A modifier function shows the charge in the entry's name.
- `fnc_batteryActions`: *Remove battery* for the battery in the radio, and *Insert* / *Swap to* for each charge level of the radio's own battery (`crs_battery`) the player carries. The work is done by `crs_common_fnc_removeBattery` and `crs_common_fnc_insertBattery`, run through `crs_common_fnc_changeBattery` (which animates the swap for radios whose battery shows in their window; neither CRS radio's does, so it changes it straight away). The ACE3 entries are the way to pick a battery with a given charge; a click in the window always puts in the fullest.
