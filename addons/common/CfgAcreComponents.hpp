class CfgAcreComponents {
    class ACRE_BaseRadio;

    // Intermediate class so Interfaces below can inherit ACRE_BaseRadio's fallback entries
    class GVAR(radioBase0): ACRE_BaseRadio {
        class Interfaces;
    };

    // Base of every CRS radio: wires ACRE2's interfaces to the common functions. A radio
    // inherits this and sets its name, receiver, connectors, default antenna and:
    //   crs_dialog            - its dialog class (see RscRadioDialog.hpp)
    //   crs_transmitPower     - transmit power in mW, for its presets
    //   crs_bands[]           - its two bands, {{min, max}, {min, max}} in MHz, lower band first,
    //                         for frequencies entered on the FREQ menu page
    //   crs_volumeIsPower     - 1 if turning the volume to zero switches the radio off
    //   crs_knobImages        - format string for its knob pictures, %1 knob, %2 position
    //   crs_battery           - its battery (CfgMagazines, round count = charge in percent)
    //   crs_batteryLife       - battery life in hours while on, default of its CBA setting
    //   crs_batteryTransmitFactor - how many times faster transmitting drains the battery
    //   crs_gpsBuiltIn        - 1 if it has a GPS (GPS menu page, its position is sent with its
    //                         transmissions and it shows the grid of the station last heard)
    class GVAR(radioBase): GVAR(radioBase0) {
        isAcre = 1;
        crs_isRadio = 1;
        crs_dialog = "";
        crs_transmitPower = 5000;
        crs_bands[] = {{144, 148}, {400, 470}};
        crs_volumeIsPower = 0;
        crs_knobImages = "";
        crs_battery = "";
        crs_batteryLife = 10;
        crs_batteryTransmitFactor = 1;
        crs_gpsBuiltIn = 0;

        class InterfaceClasses {
            CfgAcreDataInterface = "DefaultRadioInterface";
            CfgAcreInteractInterface = "DefaultRadioInterface";
            CfgAcreTransmissionInterface = "DefaultRadioInterface";
            CfgAcrePhysicalInterface = "DefaultRadioInterface";
        };

        class Interfaces: Interfaces {
            class CfgAcreDataInterface {
                initializeComponent = QFUNC(initializeRadio);

                getState = QFUNC(getState);
                setState = QFUNC(setState);
                setStateCritical = QFUNC(setState);
                getStates = QFUNC(getStates);

                getVolume = QFUNC(getVolume);
                setVolume = QFUNC(setVolume);
                getSpatial = QFUNC(getSpatial);
                setSpatial = QFUNC(setSpatial);
                getOnOffState = QFUNC(getOnOffState);
                setOnOffState = QFUNC(setOnOffState);

                getCurrentChannel = QFUNC(getCurrentChannel);
                setCurrentChannel = QFUNC(setCurrentChannel);
                getChannelData = QFUNC(getChannelData);
                getCurrentChannelData = QFUNC(getCurrentChannelData);
                setChannelData = QFUNC(setChannelData);

                getChannelDescription = QFUNC(getChannelDescription);
                getListInfo = QFUNC(getChannelDescription);

                isExternalAudio = QFUNC(isExternalAudio);
                getExternalAudioPosition = QFUNC(getExternalAudioPosition);
            };

            class CfgAcrePhysicalInterface {
                getExternalAudioPosition = QFUNC(getExternalAudioPosition);
            };

            class CfgAcreTransmissionInterface {
                handleBeginTransmission = QFUNC(handleBeginTransmission);
                handleEndTransmission = QFUNC(handleEndTransmission);
                handleSignalData = QFUNC(handleSignalData);
                handleMultipleTransmissions = QFUNC(handleMultipleTransmissions);
                handlePTTDown = QFUNC(handlePTTDown);
                handlePTTUp = QFUNC(handlePTTUp);
            };

            class CfgAcreInteractInterface {
                openGui = QFUNC(openGui);
                closeGui = QFUNC(closeGui);
            };
        };
    };
};
