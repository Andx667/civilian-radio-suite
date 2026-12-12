class CfgAcreComponents {
    class EGVAR(common,radioBase);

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
            {"Antenna", CONNECTOR_SMA},
            {"Audio/Data", CONNECTOR_U_283}
        };
        // ACRE2's BF-888S stub, like the other CRS radios
        defaultComponents[] = {
            {0, "ACRE_22CM_UHF_SMA"}
        };

        crs_dialog = QGVAR(RadioDialog);
        crs_battery = QGVAR(battery);
        // Battery life in hours while switched on and silent: the DP4601e's 18 h scaled to the
        // 1880 mAh of the high capacity battery (no data sheet value, docs/research.md, Decisions)
        crs_batteryLife = 16;
        crs_batteryTransmitFactor = 5;
        crs_knobImages = QPATHTOF(data\ui\knobs\%1_%2_ca.paa);
        // TETRA power class 3L: 1.8 W, well below the other CRS radios
        crs_transmitPower = 1800;
        // 380-430 MHz like the real radio, which has no VHF: the lower band is the suite's own net
        // (docs/research.md, Decisions)
        crs_bands[] = {{136, 174}, {380, 430}};
        // An on/off key: the knob only sets the volume
        crs_volumeIsPower = 0;
        // GPS (optional in the real radio, treated as fitted): GPS page, position sent with its
        // transmissions
        crs_gpsBuiltIn = 1;
    };
};
