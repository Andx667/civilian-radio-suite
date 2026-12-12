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
        // Battery life in hours while switched on and silent (high capacity NiMH 1800 mAh). With
        // the transmit factor, the spec sheet's 5/5/90 profile comes out at its 9 h.
        crs_batteryLife = 11;
        crs_batteryTransmitFactor = 5;
        crs_knobImages = QPATHTOF(data\ui\knobs\%1_%2_ca.paa);
        // 5 W high power (UHF; the VHF model goes up to 6 W)
        crs_transmitPower = 5000;
        // VHF 136-174 MHz and UHF R1 380-470 MHz are separate models of the real radio; this one
        // has both (docs/research.md, Decisions)
        crs_bands[] = {{136, 174}, {380, 470}};
        // On/off/volume knob: all the way down is off
        crs_volumeIsPower = 1;
    };
};
