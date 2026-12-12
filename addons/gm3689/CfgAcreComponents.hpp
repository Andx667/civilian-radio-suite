class CfgAcreComponents {
    class EGVAR(common,radioBase);
    class EGVAR(common,rackBase);

    class RADIO_CLASS: EGVAR(common,radioBase) {
        name = CSTRING(DisplayName);
        isPackRadio = 0;
        isDeployable = 0;

        // Receiver: SINAD rating and sensitivity range in dBm, like ACRE2's BF-888S and the other
        // CRS radios (docs/research.md, Decisions)
        sinadRating = -119;
        sensitivityMin = -116;
        sensitivityMax = -50;

        connectors[] = {
            {"Antenna", CONNECTOR_BNC},
            {"Audio/Data", CONNECTOR_U_283},
            // Connects to the vehicle rack (RADIO_CONNECTOR_RACK)
            {"Vehicle", CONNECTOR_CRS_RACK}
        };
        // The rack's antenna; the radio is only used there
        defaultComponents[] = {
            {0, "ACRE_270CM_VEH_BNC"}
        };

        // No crs_battery: it runs on the vehicle's or the station's power
        crs_dialog = QGVAR(RadioDialog);
        crs_knobImages = QPATHTOF(data\ui\knobs\%1_%2_ca.paa);
        // 25 W, the most of the 1-25 W version
        crs_transmitPower = 25000;
        // VHF 136-174 MHz and UHF 403-470 MHz are separate models of the real radio; this one has
        // both, and its UHF band reaches down to 400 MHz for the BF-888S channels (docs/research.md,
        // Decisions)
        crs_bands[] = {{136, 174}, {400, 470}};
        // On/off/volume knob: all the way down is off
        crs_volumeIsPower = 1;
    };

    // Rack with ACRE2's vehicle whip, for vehicles and the station. The radio in it can't be taken
    // out (common's rackInitialize). Vehicles get it through their AcreRacks config or
    // ACRE2's API.
    class RACK_CLASS: EGVAR(common,rackBase) {
        name = CSTRING(Rack_DisplayName);
        connectors[] = {
            {"Antenna", CONNECTOR_BNC},
            {"Radio", CONNECTOR_CRS_RACK}
        };
        // ACRE2's vehicle whip, as on its VRC-110: its gain covers both bands (30-514 MHz)
        defaultComponents[] = {
            {0, "ACRE_270CM_VEH_BNC"}
        };
        crs_radios[] = {QUOTE(RADIO_CLASS)};
    };
};
