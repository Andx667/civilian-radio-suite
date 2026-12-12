#include "gui_layout.hpp"

class RscPicture;
class EGVAR(common,LcdText);
class EGVAR(common,LcdBar);
class EGVAR(common,KeyArea);
class EGVAR(common,KeyPressed);
class EGVAR(common,Knob);
class EGVAR(common,RadioDialog);

// The picture is twice as wide as high, unlike the handhelds' square box (common's
// script_radio.hpp): as large as fits 85 % of the screen height and 95 % of its width, centred.
// Positions come from gui_layout.hpp (fractions of it). The region names are written out: the
// preprocessor doesn't expand pasted macro names.
#define LCD_BOX_H ((0.85 * safeZoneH) min (0.95 * safeZoneW * pixelH / pixelW / 2))
#define LCD_BOX_W (LCD_BOX_H * 2 * pixelW / pixelH)
#define LCD_BOX_X (0.5 - LCD_BOX_W / 2)
#define LCD_BOX_Y (0.5 - LCD_BOX_H / 2)
#define LCD_DISPLAY_X GUI_DISPLAY_X
#define LCD_DISPLAY_Y GUI_DISPLAY_Y
#define LCD_DISPLAY_W GUI_DISPLAY_W
#define LCD_DISPLAY_H GUI_DISPLAY_H

class GVAR(RadioDialog): EGVAR(common,RadioDialog) {
    crs_keys[] = GUI_KEYS;
    // P1 to P4 are programmable on the real radio; here the display's bottom line says what they
    // do, above each key: MENU opens the menu and confirms in it, BAND switches the band, LINK
    // opens the LINK page and HOME goes home (see common's menuKey). The up/down key steps through
    // the channels on the home page and turns the pages in the menu.
    crs_keyActions[] = {
        {"p1", "menu", ""}, {"p2", "band", ""}, {"p3", "last", ""}, {"p4", "clear", ""},
        {"up", "up", ""}, {"down", "down", ""}
    };
    class controlsBackground {
        class Radio: RscPicture {
            idc = -1;
            text = QPATHTOF(data\ui\crs_gm3689_gui_ca.paa);
            x = QUOTE(LCD_BOX_X);
            y = QUOTE(LCD_BOX_Y);
            w = QUOTE(LCD_BOX_W);
            h = QUOTE(LCD_BOX_H);
        };
        // The microphone's cord isn't in the background (it would shrink the radio in the window):
        // it runs out of the bottom of the picture
        class CordPicture: RscPicture {
            idc = -1;
            text = QPATHTOF(data\ui\knobs\cord_overlay_0_ca.paa);
            x = QUOTE(LCD_BOX_X + GUI_CORD_OVERLAY_X * LCD_BOX_W);
            y = QUOTE(LCD_BOX_Y + GUI_CORD_OVERLAY_Y * LCD_BOX_H);
            w = QUOTE(GUI_CORD_OVERLAY_W * LCD_BOX_W);
            h = QUOTE(GUI_CORD_OVERLAY_H * LCD_BOX_H);
        };
    };

    class controls {
        // LCD: a status line, the channel number and the frequency large, the channel name (set by
        // the mission) and what P1 to P4 do at the bottom, above the keys
        class LcdRxTx: EGVAR(common,LcdText) {LCD_POS(0.03,0.05,0.1,0.15); crs_field = "rxtx";};
        class LcdBand: EGVAR(common,LcdText) {LCD_POS(0.16,0.05,0.14,0.15); crs_field = "band";};
        class LcdSquelch: EGVAR(common,LcdText) {LCD_POS(0.34,0.05,0.25,0.15); crs_field = "squelch"; crs_format = "CT %1";};
        class LcdPower: EGVAR(common,LcdText) {LCD_POS(0.77,0.05,0.2,0.15); style = 1; crs_field = "power";};
        class LcdChannel: EGVAR(common,LcdText) {LCD_POS(0.03,0.23,0.2,0.36); crs_field = "channel2";};
        class LcdFrequency: EGVAR(common,LcdText) {LCD_POS(0.23,0.23,0.74,0.36); style = 1; crs_field = "frequency";};
        class LcdName: EGVAR(common,LcdText) {LCD_POS(0.03,0.62,0.94,0.15); crs_field = "channelName";};
        class LcdSoft1: EGVAR(common,LcdText) {LCD_POS(0.02,0.8,0.24,0.15); text = "MENU";};
        class LcdSoft2: LcdSoft1 {LCD_POS(0.22,0.8,0.2,0.15); style = 2; text = "BAND";};
        class LcdSoft3: LcdSoft2 {LCD_POS(0.5,0.8,0.2,0.15); text = "LINK";};
        class LcdSoft4: LcdSoft2 {LCD_POS(0.78,0.8,0.2,0.15); style = 1; text = "HOME";};

        // Menu pages: title and page number, a large line, a small line, a hint and the keys: P1
        // does what the page says ("enter", e.g. HEADSET; empty if it does nothing there)
        class MenuTitle: EGVAR(common,LcdText) {LCD_POS(0.03,0.05,0.6,0.15); crs_page = "menu"; crs_field = "title";};
        class MenuNumber: MenuTitle {LCD_POS(0.67,0.05,0.3,0.15); style = 1; crs_field = "number";};
        class MenuLine1: MenuTitle {LCD_POS(0.03,0.22,0.94,0.22); crs_field = "line1";};
        class MenuLine2: MenuTitle {LCD_POS(0.03,0.46,0.94,0.15); crs_field = "line2";};
        class MenuHint: MenuTitle {LCD_POS(0.03,0.62,0.94,0.15); crs_field = "hint";};
        class MenuSoft1: LcdSoft1 {LCD_POS(0.02,0.8,0.24,0.15); crs_page = "menu"; crs_field = "enter"; text = "";};
        class MenuSoft2: LcdSoft2 {LCD_POS(0.22,0.8,0.2,0.15); crs_page = "menu";};
        class MenuSoft3: LcdSoft3 {LCD_POS(0.5,0.8,0.2,0.15); crs_page = "menu";};
        class MenuSoft4: LcdSoft4 {LCD_POS(0.78,0.8,0.2,0.15); crs_page = "menu";};

        // Boot screen: the radio's name in place of a brand logo, then the name and a progress bar
        class BootLogo: EGVAR(common,LcdText) {LCD_POS(0.03,0.3,0.94,0.4); style = 2; crs_page = "logo"; text = "GM3689";};
        class BootName: EGVAR(common,LcdText) {LCD_POS(0.03,0.14,0.94,0.34); style = 2; crs_page = "boot"; crs_field = "name";};
        class BootProgress: EGVAR(common,LcdBar) {LCD_POS(0.1,0.62,0.8,0.14); crs_page = "boot"; crs_field = "progress";};

        // Keys: the shade under the invisible key area over P1 to P4 and the up/down key
        class KeyPressed: EGVAR(common,KeyPressed) {};
        class Keys: EGVAR(common,KeyArea) {
            x = QUOTE(LCD_BOX_X + GUI_KEYPAD_X * LCD_BOX_W);
            y = QUOTE(LCD_BOX_Y + GUI_KEYPAD_Y * LCD_BOX_H);
            w = QUOTE(GUI_KEYPAD_W * LCD_BOX_W);
            h = QUOTE(GUI_KEYPAD_H * LCD_BOX_H);
        };

        // Knob pictures (one per position, set by renderGui) under the invisible knob button
        class VolumePicture: RscPicture {
            idc = IDC_VOLUME_PICTURE;
            text = QPATHTOF(data\ui\knobs\volume_4_ca.paa);
            x = QUOTE(LCD_BOX_X + GUI_VOLUME_X * LCD_BOX_W);
            y = QUOTE(LCD_BOX_Y + GUI_VOLUME_Y * LCD_BOX_H);
            w = QUOTE(GUI_VOLUME_W * LCD_BOX_W);
            h = QUOTE(GUI_VOLUME_H * LCD_BOX_H);
        };
        class VolumeKnob: EGVAR(common,Knob) {
            idc = IDC_VOLUME;
            x = QUOTE(LCD_BOX_X + GUI_VOLUME_X * LCD_BOX_W);
            y = QUOTE(LCD_BOX_Y + GUI_VOLUME_Y * LCD_BOX_H);
            w = QUOTE(GUI_VOLUME_W * LCD_BOX_W);
            h = QUOTE(GUI_VOLUME_H * LCD_BOX_H);
            onMouseButtonUp = QUOTE([ARR_2('volume',_this select 1)] call EFUNC(common,onKnob));
        };
    };
};

#undef LCD_BOX_X
#undef LCD_BOX_Y
#undef LCD_BOX_W
#undef LCD_BOX_H
#undef LCD_DISPLAY_X
#undef LCD_DISPLAY_Y
#undef LCD_DISPLAY_W
#undef LCD_DISPLAY_H
