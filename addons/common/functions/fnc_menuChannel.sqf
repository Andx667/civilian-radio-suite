#include "..\script_component.hpp"
/*
 * Author: Andx
 * CHAN page of the radio menu: type a channel number and confirm with MENU (enter) to change to it. Clear
 * deletes the last digit, and with nothing typed goes back home. See menuHome for the events.
 *
 * Arguments:
 * 0: Event, "render" or "key" <STRING>
 * 1: Action, for "key" <STRING>
 * 2: Digit, for "key" <STRING>
 *
 * Return Value:
 * LCD fields for "render" <HASHMAP>, whether the key was used for "key" <BOOL>
 *
 * Example:
 * ["render"] call crs_common_fnc_menuChannel
 *
 * Public: No
 */

params ["_event", ["_action", ""], ["_digit", ""]];

private _radioId = GVAR(currentRadioId);
private _current = [_radioId, "getCurrentChannel"] call acre_sys_data_fnc_dataEvent;
// Channels 1-16 of the current band (see menuBand)
private _count = CHANNEL_COUNT;
private _first = _current - _current % CHANNEL_COUNT;

if (_event == "key") exitWith {
    if (_digit != "") exitWith {
        if (count GVAR(menuInput) < 2) then {GVAR(menuInput) = GVAR(menuInput) + _digit};
        true
    };
    switch (_action) do {
        case "clear": {
            if (GVAR(menuInput) == "") exitWith {false};
            GVAR(menuInput) = GVAR(menuInput) select [0, count GVAR(menuInput) - 1];
            true
        };
        case "enter": {
            if (GVAR(menuInput) == "") exitWith {false};
            private _channel = parseNumber GVAR(menuInput) - 1;
            if (_channel < 0 || {_channel >= _count}) exitWith {
                GVAR(menuMessage) = format ["CHANNELS 1-%1", _count];
                GVAR(menuInput) = "";
                true
            };
            ["setCurrentChannel", _first + _channel] call acre_sys_data_fnc_guiDataEvent;
            GVAR(menuInput) = "";
            GVAR(menuPage) = "home";
            true
        };
        default {false};
    };
};

private _frequency = ([_radioId, "getCurrentChannelData"] call acre_sys_data_fnc_dataEvent) getVariable ["frequencyRX", 0];
createHashMapFromArray [
    ["title", "CHANNEL"],
    ["line1", [
        format ["%1 CH %2%3", BAND_NAMES select floor (_current / CHANNEL_COUNT), ["", "0"] select (_current % CHANNEL_COUNT < 9), _current % CHANNEL_COUNT + 1],
        format ["%1 CH %2_", BAND_NAMES select floor (_current / CHANNEL_COUNT), GVAR(menuInput)]
    ] select (GVAR(menuInput) != "")],
    ["line2", [format ["%1 MHz", _frequency toFixed 3], format ["1-%1", _count]] select (GVAR(menuInput) != "")],
    ["hint", ["", "MENU = SET"] select GVAR(menuDigits)]
]
