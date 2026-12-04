class CfgAcreComponents {
    class EGVAR(common,radioBase);

    class RADIO_CLASS: EGVAR(common,radioBase) {
        name = CSTRING(DisplayName);
        isPackRadio = 0;
        isDeployable = 0;

        // Receiver: SINAD rating and sensitivity range in dBm, like ACRE2's BF-888S
        sinadRating = -119;
        sensitivityMin = -116;
        sensitivityMax = -50;

        connectors[] = {
            {"Antenna", CONNECTOR_SMA},
            {"Audio/Data", CONNECTOR_U_283}
        };
        // ACRE2's BF-888S stub: its gain is the NA-701's, a dual-band 144/430 MHz stub like the
        // UV-5R's own
        defaultComponents[] = {
            {0, "ACRE_22CM_UHF_SMA"}
        };

        crs_dialog = QGVAR(RadioDialog);
        crs_battery = QGVAR(battery);
        // Battery life in hours while switched on (1800 mAh, about 12 h with little talking);
        // transmitting drains this many times faster
        crs_batteryLife = 12;
        crs_batteryTransmitFactor = 5;
        crs_knobImages = QPATHTOF(data\ui\knobs\%1_%2_ca.paa);
        // 4 W high power
        crs_transmitPower = 4000;
        // VHF 136-174 MHz and UHF 400-520 MHz, like later UV-5R batches
        crs_bands[] = {{136, 174}, {400, 520}};
        // One knob for volume and power: all the way down is off
        crs_volumeIsPower = 1;
    };
};
