#include "script_component.hpp"
#include "\z\crs\addons\main\script_radio_ids.hpp"

class CfgPatches {
    class ADDON {
        name = COMPONENT_NAME;
        author = AUTHOR;
        url = "https://github.com/Andx667/civilian-radio-suite";
        requiredVersion = REQUIRED_VERSION;
        requiredAddons[] = {"crs_common", "acre_sys_antenna"};
        units[] = {QGVAR(station)};
        weapons[] = {};
        VERSION_CONFIG;
    };
};

#include "CfgAcreComponents.hpp"
#include "CfgVehicles.hpp"
#include "CfgWeapons.hpp"
#include "RscRadioDialog.hpp"
