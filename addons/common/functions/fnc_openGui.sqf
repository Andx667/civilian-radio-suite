#include "..\script_component.hpp"
/*
 * Author: Andx
 * Opens the radio dialog. ACRE2 radio interface.
 *
 * Arguments:
 * 0: Radio ID <STRING>
 * 1: Event name <STRING>
 * 2: Event data <ANY>
 * 3: Radio data <HASH>
 *
 * Return Value:
 * Whether the dialog opened <BOOL>
 *
 * Example:
 * ["acre_crs_uv5r_id_1", "openGui", nil, _radioData] call crs_common_fnc_openGui
 *
 * Public: No
 */

params ["_radioId"];

if !([_radioId] call acre_sys_radio_fnc_canOpenRadio) exitWith {false};

private _guiConfig = [_radioId] call FUNC(getRadioConfig);

GVAR(currentRadioId) = _radioId;
GVAR(currentGuiConfig) = _guiConfig;
// The radio's menu pages: the GPS page only for radios with a GPS, the BAT page only for those
// with a battery
private _unused = [];
if (getNumber (_guiConfig >> "crs_gpsBuiltIn") != 1) then {_unused pushBack "gps"};
if (getText (_guiConfig >> "crs_battery") == "") then {_unused pushBack "battery"};
GVAR(menuOrder) = GVAR(allMenuPages) - _unused;
// Radios without number keys (DP4601e) can't type on CHAN, FREQ and TONE: those pages drop their hint
GVAR(menuDigits) = (getArray (configFile >> getText (_guiConfig >> "crs_dialog") >> "crs_keyActions")) findIf {_x select 2 != ""} != -1;
GVAR(menuPage) = "home";
GVAR(menuInput) = "";
GVAR(menuMessage) = "";
GVAR(lcdControls) = [];
createDialog getText (_guiConfig >> "crs_dialog");
// Keep the LCD current (reception, transmission, battery) while the dialog is open. Every radio
// dialog has the same IDD, so a radio opened right after closing another would keep the old
// handler alive next to the new one: remove it first.
if (GVAR(lcdHandle) != -1) then {[GVAR(lcdHandle)] call CBA_fnc_removePerFrameHandler};
GVAR(lcdHandle) = [{
    if (isNull findDisplay IDD_RADIO) exitWith {
        [_this select 1] call CBA_fnc_removePerFrameHandler;
        GVAR(lcdHandle) = -1;
    };
    [] call FUNC(renderGui);
}, LCD_REFRESH_INTERVAL] call CBA_fnc_addPerFrameHandler;
// Keep CBA keybinds (e.g. PTT) working while the dialog is open. Not public CBA API, but the way
// ACRE2's own radios (e.g. sys_prc152 openGui) and ACE3's progress bar do it.
(findDisplay IDD_RADIO) call (uiNamespace getVariable "CBA_events_fnc_initDisplayCurator");
[_radioId, true] call acre_sys_radio_fnc_setRadioOpenState;
true
