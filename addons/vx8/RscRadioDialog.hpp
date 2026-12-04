#include "gui_layout.hpp"

class RscPicture;
class EGVAR(common,LcdText);
class EGVAR(common,LcdSegment);
class EGVAR(common,LcdBar);
class EGVAR(common,KeyArea);
class EGVAR(common,KeyPressed);
class EGVAR(common,Knob);
class EGVAR(common,RadioDialog);

// Positions come from gui_layout.hpp (fractions of the picture box, see common's
// script_radio.hpp). The region names are written out: the preprocessor doesn't expand
// pasted macro names.
#define LCD_BOX_X BOX_X
#define LCD_BOX_Y BOX_Y
#define LCD_BOX_W BOX_W
#define LCD_BOX_H BOX_H
#define LCD_DISPLAY_X GUI_DISPLAY_X
#define LCD_DISPLAY_Y GUI_DISPLAY_Y
#define LCD_DISPLAY_W GUI_DISPLAY_W
#define LCD_DISPLAY_H GUI_DISPLAY_H

class GVAR(RadioDialog): EGVAR(common,RadioDialog) {
    crs_keys[] = GUI_KEYS;
    // Like the real radio: MENU opens the menu and confirms in it, the arrows turn the pages (on
    // the home page they step through the channels), HM/RV (home) deletes a digit or goes home,
    // BAND switches the band, APRS opens the LINK page (see common's menuKey). MODE and V/M have
    // no use here.
    crs_keyActions[] = {
        {"up", "up", ""}, {"down", "down", ""}, {"menu", "menu", ""},
        {"band", "band", ""}, {"1", "", "1"}, {"2", "", "2"}, {"3", "", "3"}, {"mode", "", ""},
        {"hm_rv", "clear", ""}, {"4", "", "4"}, {"5", "", "5"}, {"6", "", "6"}, {"v_m", "", ""},
        {"aprs", "last", ""}, {"7", "", "7"}, {"8", "", "8"}, {"9", "", "9"}, {"0", "", "0"}
    };
    // The battery is on the back and doesn't show: its button puts the fullest spare in
    crs_batteryButton = "swap";
    class controlsBackground {
        class Radio: RscPicture {
            idc = -1;
            text = QPATHTOF(data\ui\crs_vx8_gui_ca.paa);
            x = QUOTE(BOX_X);
            y = QUOTE(BOX_Y);
            w = QUOTE(BOX_W);
            h = QUOTE(BOX_H);
        };
    };

    class controls {
        // LCD: status icons on top, the frequency large with the channel number on its left, and
        // the channel name (set by the mission) below
        class LcdRxTx: EGVAR(common,LcdText) {LCD_POS(0.04,0.04,0.12,0.17); crs_field = "rxtx";};
        class LcdBand: EGVAR(common,LcdText) {LCD_POS(0.18,0.04,0.16,0.17); crs_field = "band";};
        class LcdSquelch: EGVAR(common,LcdText) {LCD_POS(0.36,0.04,0.22,0.17); crs_field = "squelch"; crs_format = "CT %1";};
        class LcdPower: EGVAR(common,LcdText) {LCD_POS(0.6,0.04,0.14,0.17); crs_field = "power";};
        class LcdBattery1: EGVAR(common,LcdSegment) {LCD_POS(0.79,0.06,0.035,0.13); crs_field = "batteryBars"; crs_segment = 1;};
        class LcdBattery2: LcdBattery1 {LCD_POS(0.835,0.06,0.035,0.13); crs_segment = 2;};
        class LcdBattery3: LcdBattery1 {LCD_POS(0.88,0.06,0.035,0.13); crs_segment = 3;};
        class LcdBattery4: LcdBattery1 {LCD_POS(0.925,0.06,0.035,0.13); crs_segment = 4;};
        class LcdChannel: EGVAR(common,LcdText) {LCD_POS(0.04,0.3,0.14,0.22); crs_field = "channel2";};
        class LcdFrequency: EGVAR(common,LcdText) {LCD_POS(0.2,0.24,0.77,0.44); style = 1; crs_field = "frequency";};
        class LcdName: EGVAR(common,LcdText) {LCD_POS(0.04,0.74,0.92,0.21); crs_field = "channelName";};

        // Menu pages: title and page number, a large line, a small line and a hint
        class MenuTitle: EGVAR(common,LcdText) {LCD_POS(0.04,0.03,0.6,0.18); crs_page = "menu"; crs_field = "title";};
        class MenuNumber: MenuTitle {LCD_POS(0.64,0.03,0.32,0.18); style = 1; crs_field = "number";};
        class MenuLine1: MenuTitle {LCD_POS(0.04,0.24,0.92,0.32); crs_field = "line1";};
        class MenuLine2: MenuTitle {LCD_POS(0.04,0.6,0.92,0.18); crs_field = "line2";};
        class MenuHint: MenuTitle {LCD_POS(0.04,0.8,0.92,0.17); crs_field = "hint";};

        // Boot screen: the logo, then its name and a progress bar
        class BootLogo: EGVAR(common,LcdText) {LCD_POS(0.04,0.25,0.92,0.45); style = 2; crs_page = "logo"; text = "YAESU";};
        class BootName: EGVAR(common,LcdText) {LCD_POS(0.04,0.08,0.92,0.3); style = 2; crs_page = "boot"; crs_field = "name";};
        class BootProgress: EGVAR(common,LcdBar) {LCD_POS(0.1,0.6,0.8,0.14); crs_page = "boot"; crs_field = "progress";};

        // Keys: the shade under the invisible key area over the keypad and the keys left of the
        // grille
        class KeyPressed: EGVAR(common,KeyPressed) {};
        class Keys: EGVAR(common,KeyArea) {
            x = QUOTE(BOX_X + GUI_KEYPAD_X * BOX_W);
            y = QUOTE(BOX_Y + GUI_KEYPAD_Y * BOX_H);
            w = QUOTE(GUI_KEYPAD_W * BOX_W);
            h = QUOTE(GUI_KEYPAD_H * BOX_H);
        };

        // Knob pictures (one per position, set by renderGui) under the invisible knob buttons
        class ChannelPicture: RscPicture {
            idc = IDC_CHANNEL_PICTURE;
            text = QPATHTOF(data\ui\knobs\channel_0_ca.paa);
            x = QUOTE(BOX_X + GUI_CHANNEL_X * BOX_W);
            y = QUOTE(BOX_Y + GUI_CHANNEL_Y * BOX_H);
            w = QUOTE(GUI_CHANNEL_W * BOX_W);
            h = QUOTE(GUI_CHANNEL_H * BOX_H);
        };
        class VolumePicture: RscPicture {
            idc = IDC_VOLUME_PICTURE;
            text = QPATHTOF(data\ui\knobs\volume_4_ca.paa);
            x = QUOTE(BOX_X + GUI_VOLUME_X * BOX_W);
            y = QUOTE(BOX_Y + GUI_VOLUME_Y * BOX_H);
            w = QUOTE(GUI_VOLUME_W * BOX_W);
            h = QUOTE(GUI_VOLUME_H * BOX_H);
        };

        // The strip under the keypad, down to the radio's bottom edge: puts the fullest spare
        // battery in (common's onBattery)
        class BatteryButton: EGVAR(common,Knob) {
            idc = IDC_BATTERY;
            x = QUOTE(BOX_X + GUI_BATTERY_X * BOX_W);
            y = QUOTE(BOX_Y + (GUI_KEYPAD_Y + GUI_KEYPAD_H) * BOX_H);
            w = QUOTE(GUI_BATTERY_W * BOX_W);
            h = QUOTE((GUI_BATTERY_Y + GUI_BATTERY_H - GUI_KEYPAD_Y - GUI_KEYPAD_H) * BOX_H);
            onMouseButtonUp = QUOTE(_this call EFUNC(common,onBattery));
        };
        // Power key right of the grille. After the key area, which reaches over its corner: the
        // later control takes the click.
        class PowerKey: EGVAR(common,Knob) {
            idc = IDC_POWER;
            x = QUOTE(BOX_X + GUI_POWER_X * BOX_W);
            y = QUOTE(BOX_Y + GUI_POWER_Y * BOX_H);
            w = QUOTE(GUI_POWER_W * BOX_W);
            h = QUOTE(GUI_POWER_H * BOX_H);
            onMouseButtonUp = QUOTE([ARR_2('power',_this select 1)] call EFUNC(common,onKnob));
        };
        class ChannelKnob: EGVAR(common,Knob) {
            idc = IDC_CHANNEL;
            x = QUOTE(BOX_X + GUI_CHANNEL_X * BOX_W);
            y = QUOTE(BOX_Y + GUI_CHANNEL_Y * BOX_H);
            w = QUOTE(GUI_CHANNEL_W * BOX_W);
            h = QUOTE(GUI_CHANNEL_H * BOX_H);
            onMouseButtonUp = QUOTE([ARR_2('channel',_this select 1)] call EFUNC(common,onKnob));
        };
        class VolumeKnob: EGVAR(common,Knob) {
            idc = IDC_VOLUME;
            x = QUOTE(BOX_X + GUI_VOLUME_X * BOX_W);
            y = QUOTE(BOX_Y + GUI_VOLUME_Y * BOX_H);
            w = QUOTE(GUI_VOLUME_W * BOX_W);
            h = QUOTE(GUI_VOLUME_H * BOX_H);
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
