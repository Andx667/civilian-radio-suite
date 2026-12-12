class CfgVehicles {
    class ACRE_BaseRack;
    class EGVAR(common,stationBase);

    // Vehicle rack (see CfgAcreComponents.hpp). Vehicles get racks through their AcreRacks
    // config or ACRE2's API; this mod adds none by default.
    class RACK_CLASS: ACRE_BaseRack {
        author = AUTHOR;
        displayName = CSTRING(Rack_DisplayName);
    };

    CRS_RADIO_IDS(ACRE_CRS_GM3689_RACK)

    // The radio standing on a table or the ground with its microphone beside it, in a rack that
    // players use from outside (ACE interaction, Racks) within ACRE2's 10 m
    class GVAR(station): EGVAR(common,stationBase) {
        scope = 2;
        scopeCurator = 2;
        displayName = CSTRING(Station_DisplayName);
        model = QPATHTOF(data\crs_gm3689.p3d);
        class AcreRacks {
            class Rack_1 {
                displayName = CSTRING(DisplayName);
                // ACRE2 warns in the RPT about short names over 5 characters
                shortName = "GM";
                componentName = QUOTE(RACK_CLASS);
                allowedPositions[] = {"external"};
                mountedRadio = QUOTE(RADIO_CLASS);
                isRadioRemovable = 0;
                intercom[] = {};
            };
        };
    };
};
