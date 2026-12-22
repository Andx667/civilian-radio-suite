#include "script_component.hpp"

ADDON = false;

#include "XEH_PREP.hpp"

GVAR(radioConfigs) = createHashMap;
GVAR(radioClasses) = (configProperties [configFile >> "CfgAcreComponents", "isClass _x && {getNumber (_x >> 'crs_isRadio') == 1}", true]) select {
    configName _x != QGVAR(radioBase)
};

// Every machine needs the presets: ACRE2 initialises radios from them.
{
    [configName _x, getNumber (_x >> "crs_transmitPower")] call FUNC(registerPresets);
} forEach GVAR(radioClasses);

#include "initSettings.inc.sqf"

// A transmission's extra battery drain, stored on the machine of the radio's holder (handlePTTUp)
[QGVAR(transmitDrain), {
    params ["_radioId", "_extra"];
    [_radioId, _extra] call FUNC(updateBattery);
}] call CBA_fnc_addEventHandler;

if (hasInterface) then {
    GVAR(currentRadioId) = "";
    GVAR(batteryAnimating) = false;
    GVAR(bootScreen) = false;
    GVAR(lcdControls) = [];
    GVAR(lcdHandle) = -1;
    // Radio menu pages, see fnc_menuHome; the order is the order of the pages on the radio
    // and the radio's own list leaves out pages it has no use for (openGui: GPS without a GPS, BAT without a battery)
    GVAR(allMenuPages) = ["home", "channel", "band", "frequency", "tone", "audio", "battery", "gps", "link"];
    GVAR(menuOrder) = GVAR(allMenuPages);
    GVAR(menuDigits) = true;
    GVAR(menuPages) = createHashMapFromArray [
        ["home", FUNC(menuHome)],
        ["channel", FUNC(menuChannel)],
        ["band", FUNC(menuBand)],
        ["frequency", FUNC(menuFrequency)],
        ["tone", FUNC(menuTone)],
        ["audio", FUNC(menuAudio)],
        ["battery", FUNC(menuBattery)],
        ["gps", FUNC(menuGps)],
        ["link", FUNC(menuLink)]
    ];
    GVAR(menuPage) = "home";
    GVAR(menuInput) = "";
    GVAR(menuMessage) = "";
};

ADDON = true;
