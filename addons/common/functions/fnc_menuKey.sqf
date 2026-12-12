#include "..\script_component.hpp"
/*
 * Author: Andx
 * Handles a key in the radio menu. The current page gets it first (see menuHome); what it doesn't
 * use moves through the pages (GVAR(menuOrder)): "next", "prev", "home" and "last", and "clear"
 * goes back to the home page. "up" and "down" are the next and previous page too, but skip the home
 * page, where they change the channel. A page change clears the input. A key with both
 * an action and a digit only types once something is typed, so it still turns the pages of a page
 * that takes digits. "band" (the radios' BAND key) switches the band on any page (menuBand). "menu"
 * (the UV-5R's MENU key) opens the menu from the home page and is "enter" on the menu pages.
 *
 * Arguments:
 * 0: Action, e.g. "next", "enter", "clear", "up" or "" <STRING>
 * 1: Digit the key types, or "" <STRING>
 *
 * Return Value:
 * None
 *
 * Example:
 * ["next", ""] call crs_common_fnc_menuKey
 *
 * Public: No
 */

params ["_action", "_digit"];

GVAR(menuMessage) = "";
if (_action != "" && {_digit != ""} && {GVAR(menuInput) == ""}) then {_digit = ""};
if (_action == "menu") then {_action = ["enter", "next"] select (GVAR(menuPage) == "home")};
if (_action == "band") exitWith {["key", "enter"] call FUNC(menuBand)};
if (["key", _action, _digit] call (GVAR(menuPages) get GVAR(menuPage))) exitWith {};

private _order = GVAR(menuOrder);
private _index = _order find GVAR(menuPage);
private _menuCount = count _order - 1; // Without the home page, which is the first one
private _page = switch (_action) do {
    case "next": {_order select ((_index + 1) mod count _order)};
    case "prev": {_order select ((_index - 1 + count _order) mod count _order)};
    case "up": {_order select (_index mod _menuCount + 1)};
    case "down": {_order select ((_index - 2 + _menuCount) mod _menuCount + 1)};
    case "home";
    case "clear": {_order select 0};
    case "last": {_order select -1};
    default {""};
};
if (_page != "") then {
    GVAR(menuPage) = _page;
    GVAR(menuInput) = "";
};
