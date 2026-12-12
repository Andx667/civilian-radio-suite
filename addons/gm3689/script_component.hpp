#define COMPONENT gm3689
#define COMPONENT_BEAUTIFIED GM3689
#include "\z\crs\addons\main\script_mod.hpp"
#include "\z\crs\addons\main\script_macros.hpp"
#include "\z\crs\addons\common\script_radio.hpp"

// The radio item and ACRE2 component. ACRE2 only looks at inventory items whose classname
// starts with "ACRE" (sys_core getGear, sys_server masterIdTracker), so the radio can't use
// the crs_ prefix. The station keeps it.
#define RADIO_CLASS ACRE_CRS_GM3689
// Its rack, in vehicles and in the station: the only place for it
#define RACK_CLASS ACRE_CRS_GM3689_RACK
