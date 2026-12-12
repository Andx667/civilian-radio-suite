class CfgWeapons {
    class CBA_MiscItem_ItemInfo;
    class ACRE_BaseRadio;

    // ACRE2 radio. The matching CfgAcreComponents class has the same name.
    class RADIO_CLASS: ACRE_BaseRadio {
        author = AUTHOR;
        scope = 2;
        scopeCurator = 2;
        displayName = CSTRING(DisplayName);
        useActionTitle = CSTRING(DisplayName);
        descriptionShort = CSTRING(DescriptionShort);
        model = QPATHTOF(data\crs_stp8000.p3d);
        picture = QPATHTOF(data\ui\crs_stp8000_ca.paa);
        // ACE3 arsenal stats, shown by ACRE2's ace_interact: band in Hz, power in mW, range as
        // text like ACRE2's own radios (the BF-888S: 5 W, "3-5km (2-3km)")
        acre_arsenalStats_frequencyMin = 136e6;
        acre_arsenalStats_frequencyMax = 430e6;
        acre_arsenalStats_transmitPower = 1800;
        acre_arsenalStats_effectiveRange = "2-3km (1-2km)";
        acre_arsenalStats_externalSpeaker = 1;
        class ItemInfo: CBA_MiscItem_ItemInfo {
            // 275 g with battery, about the VX-8's
            mass = 8;
            scope = 0;
        };
        class Library {
            libTextDesc = CSTRING(DisplayName);
        };
    };

    CRS_RADIO_IDS(ACRE_CRS_STP8000)
};
