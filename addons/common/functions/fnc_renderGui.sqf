#include "..\script_component.hpp"
/*
 * Author: Andx
 * Updates the radio dialog: LCD (layout and fields of the current menu page, see menuHome, or
 * the boot screen, see startBoot), knob positions, knob tooltips, and the battery picture and its
 * button.
 *
 * Arguments:
 * 0: Radio dialog <DISPLAY> (default: the open radio dialog)
 *
 * Return Value:
 * None
 *
 * Example:
 * [findDisplay 17300] call crs_common_fnc_renderGui
 *
 * Public: No
 */

params [["_display", findDisplay IDD_RADIO, [displayNull]]];

if (isNull _display) exitWith {};

private _radioId = GVAR(currentRadioId);
private _state = [_radioId, "getOnOffState"] call acre_sys_data_fnc_dataEvent;
private _on = _state > 0;
// The boot screen stays on after the radio already works (see startBoot); onKey checks it too
private _bootStart = [_radioId, "getState", "bootStart"] call acre_sys_data_fnc_dataEvent;
GVAR(bootScreen) = _on && {!isNil "_bootStart"} && {CBA_missionTime - _bootStart < BOOT_SCREEN_TIME};
private _channel = [_radioId, "getCurrentChannel"] call acre_sys_data_fnc_dataEvent;
private _volume = [_radioId, "getState", "volume"] call acre_sys_data_fnc_dataEvent;

// The dialog's LCD controls, looked up once per dialog (openGui clears the list)
if (GVAR(lcdControls) isEqualTo []) then {
    private _dialog = configFile >> getText (GVAR(currentGuiConfig) >> "crs_dialog") >> "controls";
    {
        private _config = _dialog >> ctrlClassName _x;
        if (getNumber (_config >> "crs_lcd") == 1) then {
            private _format = getText (_config >> "crs_format");
            GVAR(lcdControls) pushBack [_x, getText (_config >> "crs_page"), getText (_config >> "crs_field"), [_format, "%1"] select (_format == ""), getNumber (_config >> "crs_segment"), getText (_config >> "text")];
        };
    } forEach allControls _display;
};
// After the boot screen, the radio shows its home page
if (GVAR(bootScreen)) then {
    GVAR(menuPage) = "home";
    GVAR(menuInput) = "";
    GVAR(menuMessage) = "";
};
// The home page has its own layout; the other pages share the menu layout
private _layout = ["menu", "home"] select (GVAR(menuPage) == "home");
private _fields = createHashMap;
if (GVAR(bootScreen)) then {
    private _elapsed = CBA_missionTime - _bootStart;
    _layout = ["boot", "logo"] select (_elapsed < BOOT_TIME);
    _fields set ["name", getText (([_radioId] call FUNC(getRadioConfig)) >> "name")];
    _fields set ["progress", linearConversion [BOOT_TIME, BOOT_SCREEN_TIME, _elapsed, 0, 1, true]];
};
if (_on && {!GVAR(bootScreen)}) then {
    _fields = ["render"] call (GVAR(menuPages) get GVAR(menuPage));
    _fields set ["number", format ["%1/%2", (GVAR(menuOrder) find GVAR(menuPage)) + 1, count GVAR(menuOrder)]];
    // What the enter key does: above its soft key if the display has one (XTS 5000), otherwise in the
    // hint, for a key labelled MENU
    private _enter = _fields getOrDefault ["enter", ""];
    if (_enter != "" && {GVAR(lcdControls) findIf {_x select 2 == "enter"} == -1}) then {
        _fields set ["hint", ([_fields getOrDefault ["hint", ""], "MENU = " + _enter] select {_x != ""}) joinString "  "];
    };
    if (GVAR(menuMessage) != "") then {_fields set ["hint", GVAR(menuMessage)]};
};
{
    _x params ["_ctrl", "_page", "_field", "_format", "_segment", "_text"];
    private _shown = _on && {_page == _layout};
    _ctrl ctrlShow _shown;
    if (_shown && {_field != ""}) then {
        private _value = _fields getOrDefault [_field, ""];
        switch (true) do {
            case (_segment > 0): {_ctrl ctrlShow (_value >= _segment)};
            case (ctrlType _ctrl == 8): {_ctrl progressSetPosition _value}; // CT_PROGRESS
            // An empty text field shows the control's own text instead (e.g. a caption)
            case (_value isEqualTo ""): {_ctrl ctrlSetText _text};
            default {_ctrl ctrlSetText format [_format, _value]};
        };
    };
} forEach GVAR(lcdControls);

// ACRE2's own tooltip texts, so they read (and translate) like on its radios
(_display displayCtrl IDC_CHANNEL) ctrlSetTooltip format ["%1: %2 %3", localize "STR_ACRE_sys_radio_ui_CurrentChannel", BAND_NAMES select floor (_channel / CHANNEL_COUNT), _channel % CHANNEL_COUNT + 1];
(_display displayCtrl IDC_VOLUME) ctrlSetTooltip format ["%1: %2%3", localize "STR_ACRE_sys_radio_ui_CurrentVolume", round (_volume * 100), "%"];
// Knob pictures, one per position (tools/build_models.py gui step). Only radios with a channel
// knob have its controls; displayCtrl returns null otherwise.
private _knobImages = getText (GVAR(currentGuiConfig) >> "crs_knobImages");
if (_knobImages != "") then {
    {
        _x params ["_idc", "_knob", "_position"];
        (_display displayCtrl _idc) ctrlSetText format [_knobImages, _knob, _position];
    } forEach [
        [IDC_CHANNEL_PICTURE, "channel", _channel % CHANNEL_COUNT],
        [IDC_VOLUME_PICTURE, "volume", round (_volume / VOLUME_STEP)]
    ];
};
// Battery picture (radios whose battery shows, from M3TR): shown while a battery is in; changeBattery runs it while animating.
// The battery button (onBattery) takes the battery out or puts the fullest carried one in.
private _batteryButton = _display displayCtrl IDC_BATTERY;
if (!isNull _batteryButton) then {
    private _charge = [_radioId, "getState", "batteryCharge"] call acre_sys_data_fnc_dataEvent;
    if !(GVAR(batteryAnimating)) then {
        (_display displayCtrl IDC_BATTERY_PICTURE) ctrlShow (_charge >= 0);
    };
    private _clickable = GVAR(batteries) && {_radioId in ([acre_player] call FUNC(getCarriedRadios))};
    _batteryButton ctrlShow _clickable;
    if (!_clickable) exitWith {};
    private _battery = getText (([_radioId] call FUNC(getRadioConfig)) >> "crs_battery");
    private _counts = ((magazinesAmmo acre_player) select {(_x select 0) == _battery}) apply {_x select 1};
    private _slot = getText (configFile >> getText (GVAR(currentGuiConfig) >> "crs_dialog") >> "crs_batteryButton") == "slot";
    _batteryButton ctrlSetTooltip (switch (true) do {
        case (_slot && {_charge >= 0}): {format [LLSTRING(RemoveBattery), floor (_charge * 100), "%"]};
        case (_counts isEqualTo []): {LLSTRING(NoSpareBattery)};
        case (_charge >= 0): {format [LLSTRING(SwapBattery), selectMax _counts, "%"]};
        default {format [LLSTRING(InsertBattery), selectMax _counts, "%"]};
    });
};
(_display displayCtrl IDC_POWER) ctrlSetTooltip format ["%1: %2", LLSTRING(Power), [LLSTRING(Off), LLSTRING(On)] select (([_radioId, "getState", "radioOn"] call acre_sys_data_fnc_dataEvent) > 0)];
