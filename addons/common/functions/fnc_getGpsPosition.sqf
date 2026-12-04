#include "..\script_component.hpp"
/*
 * Author: Andx
 * The position a radio's GPS reports, if it has one (crs_gpsBuiltIn); otherwise it has no fix.
 * The position is the radio's object: its carrier, or the radio itself on the ground.
 *
 * Arguments:
 * 0: Radio ID <STRING>
 *
 * Return Value:
 * Position ASL, [] without a fix <ARRAY>
 *
 * Example:
 * ["acre_crs_vx8_id_1"] call crs_common_fnc_getGpsPosition
 *
 * Public: No
 */

params ["_radioId"];

private _fix = getNumber (([_radioId] call FUNC(getRadioConfig)) >> "crs_gpsBuiltIn") == 1;
if (!_fix) exitWith {[]};

private _object = [_radioId] call acre_sys_radio_fnc_getRadioObject;
if (isNull _object) exitWith {[]};
getPosASL _object
