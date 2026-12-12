class CfgAcreComponents {
    class ACRE_BaseRadio;
    class ACRE_BaseRack;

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

    // Base of every CRS vehicle rack (from M3TR Radio Suite). State, initialisation and antenna
    // handling are ACRE2's own rack functions (as its VRC racks use them); mounting is ours. A rack
    // inherits this and sets its name, connectors[] ({"Antenna", ...}, {"Radio",
    // CONNECTOR_CRS_RACK}), default antenna and crs_radios[], the radio classes it takes.
    // Its radio can't be taken out (rackInitialize).
    class GVAR(rackBase0): ACRE_BaseRack {
        class Interfaces;
    };

    class GVAR(rackBase): GVAR(rackBase0) {
        crs_radios[] = {};

        class InterfaceClasses {
            CfgAcreDataInterface = "DefaultRackInterface";
            CfgAcreInteractInterface = "DefaultRadioInterface";
            CfgAcreTransmissionInterface = "DefaultRadioInterface";
            CfgAcrePhysicalInterface = "DefaultRadioInterface";
        };

        class Interfaces: Interfaces {
            class CfgAcreDataInterface {
                getState = "acre_sys_rack_fnc_getState";
                setState = "acre_sys_rack_fnc_setState";
                handleComponentMessage = "acre_sys_data_fnc_noApiSystemFunction";

                // ACRE2's initializeRack, with the rack's own defaultComponents[] (its antenna) when
                // the vehicle's rack entry gives none
                initializeComponent = QFUNC(rackInitialize);

                attachComponent = "acre_sys_rack_fnc_attachComponent";
                // ACRE2's system handler does the detaching; an empty entry skips the rack-specific
                // call instead of logging a "not defined" warning on every unmount
                detachComponent = "";
                mountableRadio = QFUNC(rackMountableRadio);
                mountRadio = QFUNC(rackMountRadio);
                // Only when ACRE2's API removes the whole rack; nothing of ours to do
                unmountRadio = "";
            };
        };
    };
};
