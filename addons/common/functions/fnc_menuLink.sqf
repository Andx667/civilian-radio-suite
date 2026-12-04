#include "..\script_component.hpp"
/*
 * Author: Andx
 * LINK status page of the radio menu: the power the radio transmits with and the strength of the
 * signal it receives, or of the last one it heard (handleMultipleTransmissions keeps it). Radios
 * with a GPS also show the grid the last heard station reported at the start of its transmission,
 * if its radio had a GPS fix, like the VX-8's APRS position reports. See menuHome for the events.
 *
 * Arguments:
 * 0: Event, "render" or "key" <STRING>
 *
 * Return Value:
 * LCD fields for "render" <HASHMAP>, false for "key" (uses no keys) <BOOL>
 *
 * Example:
 * ["render"] call crs_common_fnc_menuLink
 *
 * Public: No
 */

params ["_event"];

if (_event == "key") exitWith {false};

private _radioId = GVAR(currentRadioId);
private _power = ([_radioId, "getCurrentChannelData"] call acre_sys_data_fnc_dataEvent) getVariable ["power", 0];
private _signal = [_radioId, "signal"] call acre_sys_data_fnc_getScratchData;
private _receiving = [_radioId, "receiving", false] call acre_sys_data_fnc_getScratchData;
private _heardPosition = [_radioId, "heardPosition"] call acre_sys_data_fnc_getScratchData;

createHashMapFromArray [
    ["title", "LINK"],
    ["line1", format ["PWR %1W", round (_power / 1000)]],
    ["line2", if (isNil "_signal") then {"NO SIGNAL YET"} else {format ["%1 %2 dBm", ["LAST", "RX"] select _receiving, round _signal]}],
    // The grid only on radios with a GPS (the VX-8's APRS position reports)
    ["hint", switch (true) do {
        case (isNil "_heardPosition" || {getNumber (([_radioId] call FUNC(getRadioConfig)) >> "crs_gpsBuiltIn") != 1}): {""};
        case (_heardPosition isEqualTo []): {"FROM NO GPS"};
        default {"FROM GRID " + mapGridPosition ASLToAGL _heardPosition};
    }]
]
