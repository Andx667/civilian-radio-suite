#include "..\script_component.hpp"
/*
 * Author: Andx
 * Mounts a radio in a CRS rack: connects the rack's radio connector to the radio's vehicle connector, so the radio uses the rack's antenna. ACRE2 rack interface.
 *
 * Arguments:
 * 0: Rack ID <STRING>
 * 1: Event name <STRING>
 * 2: Radio ID <STRING>
 *
 * Return Value:
 * None
 *
 * Example:
 * ["acre_crs_gm3689_rack_id_1", "mountRadio", "acre_crs_gm3689_id_1"] call crs_common_fnc_rackMountRadio
 *
 * Public: No
 */

params ["_rackId", "", "_radioId"];

[_rackId, RACK_CONNECTOR_RADIO, _radioId, RADIO_CONNECTOR_RACK, call acre_main_fnc_fastHashCreate, false] call acre_sys_components_fnc_attachComplexComponent;
