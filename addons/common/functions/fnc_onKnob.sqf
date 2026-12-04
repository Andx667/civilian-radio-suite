#include "..\script_component.hpp"
/*
 * Author: Andx
 * Turns a knob on the radio dialog: left click turns it up, right click down. "power" is a
 * power key (the VX-8's): a left click switches the radio on or off. On radios with
 * crs_volumeIsPower, volume all the way down switches the radio off. Switching on boots it
 * (startBoot).
 *
 * Arguments:
 * 0: Knob, "channel", "volume" or "power" <STRING>
 * 1: Mouse button <NUMBER>
 *
 * Return Value:
 * None
 *
 * Example:
 * ["volume", 0] call crs_common_fnc_onKnob
 *
 * Public: No
 */

params ["_knob", "_button"];

private _step = [1, -1] select (_button == 1);
private _radioId = GVAR(currentRadioId);

switch (_knob) do {
    case "volume": {
        private _volume = [_radioId, "getState", "volume"] call acre_sys_data_fnc_dataEvent;
        // Snap to whole knob steps, so a default volume between steps can't land just above off
        private _new = (((round (_volume / VOLUME_STEP) + _step) * VOLUME_STEP) max 0) min 1;
        if (_new == _volume) exitWith {};
        ["setVolume", _new] call acre_sys_data_fnc_guiDataEvent;
        if (getNumber (([_radioId] call FUNC(getRadioConfig)) >> "crs_volumeIsPower") == 1) then {
            // Allow for float rounding: anything below half a step is the off position
            // Only a change counts, so turning the volume further up doesn't restart the boot.
            private _on = _new > VOLUME_STEP / 2;
            private _wasOn = ([_radioId, "getState", "radioOn"] call acre_sys_data_fnc_dataEvent) > 0;
            if (_on isEqualTo _wasOn) exitWith {};
            if (_on) then {
                [_radioId] call FUNC(startBoot);
            } else {
                ["setOnOffState", 0] call acre_sys_data_fnc_guiDataEvent;
            };
        };
        ["Acre_GenericClick", [0, 0, 0], [0, 0, 0], _new ^ 3, false] call acre_sys_sounds_fnc_playSound;
    };
    case "channel": {
        private _channel = [_radioId, "getCurrentChannel"] call acre_sys_data_fnc_dataEvent;
        // Within the current band (see menuBand)
        private _first = _channel - _channel % CHANNEL_COUNT;
        private _new = ((_channel + _step) max _first) min (_first + CHANNEL_COUNT - 1);
        if (_new == _channel) exitWith {};
        ["setCurrentChannel", _new] call acre_sys_data_fnc_guiDataEvent;
        ["Acre_GenericClick", [0, 0, 0], [0, 0, 0], 1, false] call acre_sys_sounds_fnc_playSound;
    };
    case "power": {
        if (_button != 0) exitWith {};
        // radioOn, not getOnOffState: a radio with an empty battery reports off but is switched on
        if (([_radioId, "getState", "radioOn"] call acre_sys_data_fnc_dataEvent) > 0) then {
            ["setOnOffState", 0] call acre_sys_data_fnc_guiDataEvent;
        } else {
            [_radioId] call FUNC(startBoot);
        };
        ["Acre_GenericClick", [0, 0, 0], [0, 0, 0], 1, false] call acre_sys_sounds_fnc_playSound;
    };
};

[] call FUNC(renderGui);
