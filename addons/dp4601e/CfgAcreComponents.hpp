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
        // Battery life in hours while switched on and silent (IMPRES Li-Ion 2100 mAh). With the
        // transmit factor, the datasheet's 5/5/90 profile comes out at its 15 h (analogue, VHF).
        crs_batteryLife = 18;
        crs_batteryTransmitFactor = 5;
        crs_knobImages = QPATHTOF(data\ui\knobs\%1_%2_ca.paa);
        // 5 W high power (VHF; the UHF model has 4 W)
        crs_transmitPower = 5000;
        // VHF 136-174 MHz and UHF 403-527 MHz are separate models of the real radio; this one has
        // both, and its UHF band reaches down to 400 MHz for the BF-888S channels (docs/research.md,
        // Decisions)
        crs_bands[] = {{136, 174}, {400, 527}};
        // On/off/volume knob: all the way down is off
        crs_volumeIsPower = 1;
        // GNSS (GPS and GLONASS) built in: GPS page, position sent with its transmissions
        crs_gpsBuiltIn = 1;
    };
};
