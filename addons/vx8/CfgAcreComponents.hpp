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
        // VX-8's SRH805S
        defaultComponents[] = {
            {0, "ACRE_22CM_UHF_SMA"}
        };

        crs_dialog = QGVAR(RadioDialog);
        crs_battery = QGVAR(battery);
        // Battery life in hours while switched on (FNB-101LI, 1100 mAh; the GPS draws too);
        // transmitting drains this many times faster
        crs_batteryLife = 8;
        crs_batteryTransmitFactor = 5;
        crs_knobImages = QPATHTOF(data\ui\knobs\%1_%2_ca.paa);
        crs_transmitPower = 5000;
        // 2 m band (144-148 MHz) and, beyond the real 430-450 MHz, down to 400 MHz so the upper
        // band reaches the BF-888S channels (docs/research.md, Decisions)
        crs_bands[] = {{144, 148}, {400, 450}};
        // A power key: the VOL knob only sets the volume
        crs_volumeIsPower = 0;
        // GPS (the VX-8R's FGPS-2 add-on, treated as fitted): GPS page, position sent with its
        // transmissions like APRS
        crs_gpsBuiltIn = 1;
    };
};
