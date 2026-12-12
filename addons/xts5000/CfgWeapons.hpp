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
        model = QPATHTOF(data\crs_xts5000.p3d);
        picture = QPATHTOF(data\ui\crs_xts5000_ca.paa);
        // ACE3 arsenal stats, shown by ACRE2's ace_interact: band in Hz, power in mW, range as
        // text like ACRE2's own radios (the BF-888S: 5 W, "3-5km (2-3km)")
        acre_arsenalStats_frequencyMin = 136e6;
        acre_arsenalStats_frequencyMax = 470e6;
        acre_arsenalStats_transmitPower = 5000;
        acre_arsenalStats_effectiveRange = "3-5km (2-3km)";
        acre_arsenalStats_externalSpeaker = 1;
        class ItemInfo: CBA_MiscItem_ItemInfo {
            // 624 g with battery (the VX-8's 270 g is 8)
            mass = 18;
            scope = 0;
        };
        class Library {
            libTextDesc = CSTRING(DisplayName);
        };
    };

    CRS_RADIO_IDS(ACRE_CRS_XTS5000)
};
