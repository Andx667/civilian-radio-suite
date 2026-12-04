#include "..\script_component.hpp"
/*
 * Author: Andx
 * BAND page of the radio menu: switches between the lower band (the suite's own net) and the upper
 * band (ACRE2's Baofeng BF-888S channels). A radio's channels are the lower band's followed by the
 * upper band's (registerPresets), so switching keeps the channel number and moves CHANNEL_COUNT
 * channels up or down. The radios' BAND key does the same on any page (menuKey). See menuHome for
 * the events.
 *
 * Arguments:
 * 0: Event, "render" or "key" <STRING>
 * 1: Action, for "key" <STRING>
 *
 * Return Value:
 * LCD fields for "render" <HASHMAP>, whether the key was used for "key" <BOOL>
 *
 * Example:
 * ["key", "enter"] call crs_common_fnc_menuBand
 *
 * Public: No
 */

params ["_event", ["_action", ""]];

private _radioId = GVAR(currentRadioId);
private _channel = [_radioId, "getCurrentChannel"] call acre_sys_data_fnc_dataEvent;
private _band = floor (_channel / CHANNEL_COUNT);

if (_event == "key") exitWith {
    if (_action != "enter") exitWith {false};
    private _new = (_channel + CHANNEL_COUNT) % (2 * CHANNEL_COUNT);
    ["setCurrentChannel", _new] call acre_sys_data_fnc_guiDataEvent;
    ["Acre_GenericClick", [0, 0, 0], [0, 0, 0], 1, false] call acre_sys_sounds_fnc_playSound;
    true
};

(getArray (([_radioId] call FUNC(getRadioConfig)) >> "crs_bands") select _band) params ["_min", "_max"];
createHashMapFromArray [
    ["title", "BAND"],
    ["line1", BAND_NAMES select _band],
    ["line2", format ["%1-%2 MHz", _min, _max]],
    ["hint", format ["MENU = %1", BAND_NAMES select (1 - _band)]]
]
