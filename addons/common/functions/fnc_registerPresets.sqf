#include "..\script_component.hpp"
/*
 * Author: Andx
 * Registers the four ACRE2 presets of a radio: the shared channel plan (16 VHF FM channels per
 * preset, see script_component.hpp), each preset on separate frequencies so modules can give
 * each side its own preset.
 *
 * Arguments:
 * 0: Radio class <STRING>
 * 1: Transmit power in mW <NUMBER>
 *
 * Return Value:
 * None
 *
 * Example:
 * ["ACRE_CRS_UV5R", 4000] call crs_common_fnc_registerPresets
 *
 * Public: No
 */

params ["_radioClass", "_power"];

{
    private _presetIndex = _forEachIndex;
    private _channels = [];
    // Lower band (the suite's own net), then upper band (ACRE2's BF-888S channels and tone)
    {
        _x params ["_base", "_spacing", "_tone"];
        for "_i" from 0 to (CHANNEL_COUNT - 1) do {
            private _channel = call acre_main_fnc_fastHashCreate;
            private _frequency = _base + (_presetIndex * CHANNEL_COUNT + _i) * _spacing;
            {
                _channel setVariable _x;
            } forEach [
                ["mode", "singleChannel"],
                ["frequencyTX", _frequency],
                ["frequencyRX", _frequency],
                ["power", _power],
                ["modulation", "FM"],
                ["encryption", 0],
                ["TEK", ""],
                ["trafficRate", 16],
                ["syncLength", 256],
                ["CTCSSTx", _tone],
                ["CTCSSRx", _tone],
                ["squelch", 0],
                // Channel name for missions (acre_api_fnc_setPresetChannelField, ACRE2's Name Channels
                // module). It only sets fields a channel already has and maps the field name only for
                // ACRE2's own radios, so all three names it uses are here; see getChannelDescription.
                ["label", ""],
                ["name", ""],
                ["description", ""]
            ];
            _channels pushBack _channel;
        };
    } forEach [
        [LOWER_BASE_FREQUENCY, LOWER_CHANNEL_SPACING, 0],
        [UPPER_BASE_FREQUENCY, UPPER_CHANNEL_SPACING, UPPER_TONE]
    ];
    private _presetData = call acre_main_fnc_fastHashCreate;
    _presetData setVariable ["channels", _channels];
    [_radioClass, _x, _presetData] call acre_sys_data_fnc_registerRadioPreset;
} forEach ["default", "default2", "default3", "default4"];
