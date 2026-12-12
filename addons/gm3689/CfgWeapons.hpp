class CfgWeapons {
    class CBA_MiscItem_ItemInfo;
    class ACRE_BaseRadio;

    // ACRE2 radio. The matching CfgAcreComponents class has the same name. ACRE2 needs the item for
    // the radio in a rack, but it isn't for carrying: hidden from the arsenals, Eden and Zeus.
    class RADIO_CLASS: ACRE_BaseRadio {
        author = AUTHOR;
        scope = 1;
        scopeCurator = 0;
        displayName = CSTRING(DisplayName);
        useActionTitle = CSTRING(DisplayName);
        descriptionShort = CSTRING(DescriptionShort);
        model = QPATHTOF(data\crs_gm3689.p3d);
        picture = QPATHTOF(data\ui\crs_gm3689_ca.paa);
        class ItemInfo: CBA_MiscItem_ItemInfo {
            // 1.01 kg (the VX-8's 270 g is 8)
            mass = 30;
            scope = 0;
        };
        class Library {
            libTextDesc = CSTRING(DisplayName);
        };
    };

    CRS_RADIO_IDS(ACRE_CRS_GM3689)
};
