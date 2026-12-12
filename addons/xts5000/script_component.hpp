#define COMPONENT xts5000
#define COMPONENT_BEAUTIFIED XTS 5000
#include "\z\crs\addons\main\script_mod.hpp"
#include "\z\crs\addons\main\script_macros.hpp"
#include "\z\crs\addons\common\script_radio.hpp"

// The radio item and ACRE2 component. ACRE2 only looks at inventory items whose classname
// starts with "ACRE" (sys_core getGear, sys_server masterIdTracker), so the radio can't use
// the crs_ prefix. Battery and ground item keep it.
#define RADIO_CLASS ACRE_CRS_XTS5000
