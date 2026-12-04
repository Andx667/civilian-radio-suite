#include "..\script_component.hpp"
/*
 * Author: Andx
 * Returns a channel's data with the frequency set on the radio's FREQ page (the "frequencies"
 * state, [channel index, MHz] pairs) and the CTCSS tone set on its TONE page (the "tones" state,
 * [channel index, Hz] pairs, 0 = off). The channel hashes are synced radio data and can't be sent
 * over the network, so they never change: changed channels get local copies, cached per channel,
 * frequency and tone. The cache is an array: ACRE2's garbage collector deletes every ACRE2 hash it
 * can't reach through arrays and hashes, and it doesn't look inside a HashMap, so copies kept in
 * one were deleted and read as empty.
 *
 * Arguments:
 * 0: Radio ID <STRING>
 * 1: Radio data <HASH>
 * 2: Channel index <NUMBER>
 * 3: Channel data <HASH>
 *
 * Return Value:
 * Channel data <HASH>
 *
 * Example:
 * ["acre_crs_uv5r_id_1", _radioData, 0, _channel] call crs_common_fnc_applyChannelSettings
 *
 * Public: No
 */

params ["_radioId", "_radioData", "_index", "_channel"];

if (isNil "_channel") exitWith {nil};
private _frequency = ((_radioData getVariable ["frequencies", []]) select {_x select 0 == _index}) param [0, [0, 0]] select 1;
private _tone = ((_radioData getVariable ["tones", []]) select {_x select 0 == _index}) param [0, [0, -1]] select 1;
if (_frequency <= 0 && {_tone < 0}) exitWith {_channel};

private _cache = [_radioId, "changedChannels"] call acre_sys_data_fnc_getScratchData;
if (isNil "_cache") then {
    _cache = [];
    [_radioId, "changedChannels", _cache] call acre_sys_data_fnc_setScratchData;
};

// One entry per channel: [index, frequency and tone, channel hash, copy]. A new frequency or tone
// replaces the channel's entry, so the cache never grows past the radio's channel count.
private _key = [_frequency, _tone];
private _entry = _cache findIf {(_x select 0) == _index};
// The channel hashes are replaced when the radio is initialised again; don't reuse old copies
if (_entry != -1 && {((_cache select _entry) select 1) isEqualTo _key} && {((_cache select _entry) select 2) isEqualTo _channel}) exitWith {(_cache select _entry) select 3};

private _copy = _channel call acre_main_fnc_fastHashCopy;
if (_frequency > 0) then {
    _copy setVariable ["frequencyTX", _frequency];
    _copy setVariable ["frequencyRX", _frequency];
};
if (_tone >= 0) then {
    _copy setVariable ["CTCSSTx", _tone];
    _copy setVariable ["CTCSSRx", _tone];
};
_cache set [[count _cache, _entry] select (_entry != -1), [_index, _key, _channel, _copy]];
_copy
