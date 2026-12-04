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
// The radio's menu pages: the GPS page only for radios with a GPS
private _gps = getNumber (_guiConfig >> "crs_gpsBuiltIn") == 1;
GVAR(menuOrder) = GVAR(allMenuPages) select {_x != "gps" || _gps};
GVAR(menuPage) = "home";
GVAR(menuInput) = "";
GVAR(menuMessage) = "";
GVAR(lcdControls) = [];
createDialog getText (_guiConfig >> "crs_dialog");
// Keep the LCD current (reception, transmission, battery) while the dialog is open
[{
    if (isNull findDisplay IDD_RADIO) exitWith {[_this select 1] call CBA_fnc_removePerFrameHandler};
    [] call FUNC(renderGui);
}, LCD_REFRESH_INTERVAL] call CBA_fnc_addPerFrameHandler;
// Keep CBA keybinds (e.g. PTT) working while the dialog is open
(findDisplay IDD_RADIO) call (uiNamespace getVariable "CBA_events_fnc_initDisplayCurator");
[_radioId, true] call acre_sys_radio_fnc_setRadioOpenState;
true
