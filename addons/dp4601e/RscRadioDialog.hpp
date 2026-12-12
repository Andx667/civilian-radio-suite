#include "gui_layout.hpp"

class RscPicture;
class RscText;
class EGVAR(common,LcdText);
class EGVAR(common,LcdSegment);
class EGVAR(common,LcdBar);
class EGVAR(common,KeyArea);
class EGVAR(common,KeyPressed);
class EGVAR(common,Knob);
class EGVAR(common,RadioDialog);

// The colour screen runs below the display region (the LCD glass object): its bottom softkey bar
// is painted on the front cover, so the build can't blank it. The LCD covers both, this much
// taller than the display region.
#define SCREEN_H_FACTOR 1.26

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
#define LCD_DISPLAY_H (GUI_DISPLAY_H * SCREEN_H_FACTOR)

class GVAR(RadioDialog): EGVAR(common,RadioDialog) {
    crs_keys[] = GUI_KEYS;
    // Like the real radio: MENU/OK opens the menu and confirms in it, the four-way pad's up and
    // down turn the pages (on the home page they step through the channels) and left and right
    // too, BACK/HOME goes home. P1 and P2 are programmable: P1 switches the band, P2 opens the
    // LINK page (see common's menuKey). No number keys: CHAN, FREQ and TONE only show their value.
    crs_keyActions[] = {
        {"p1", "band", ""}, {"p2", "last", ""}, {"menu_ok", "menu", ""}, {"back", "clear", ""},
        {"up", "up", ""}, {"down", "down", ""}, {"left", "prev", ""}, {"right", "next", ""}
    };
    // The battery is on the back and doesn't show: its button puts the fullest spare in
    crs_batteryButton = "swap";
    class controlsBackground {
        class Radio: RscPicture {
            idc = -1;
            text = QPATHTOF(data\ui\crs_dp4601e_gui_ca.paa);
            x = QUOTE(BOX_X);
            y = QUOTE(BOX_Y);
            w = QUOTE(BOX_W);
            h = QUOTE(BOX_H);
        };
        // The whip isn't in the background (it would shrink the radio in the window): it runs out
        // of the top of the window
        class AntennaPicture: RscPicture {
            idc = -1;
            text = QPATHTOF(data\ui\knobs\antenna_overlay_0_ca.paa);
            x = QUOTE(BOX_X + GUI_ANTENNA_OVERLAY_X * BOX_W);
            y = QUOTE(BOX_Y + GUI_ANTENNA_OVERLAY_Y * BOX_H);
            w = QUOTE(GUI_ANTENNA_OVERLAY_W * BOX_W);
            h = QUOTE(GUI_ANTENNA_OVERLAY_H * BOX_H);
        };
        // The screen, over the blanked display and the baked softkey bar
        class Screen: RscText {
            idc = -1;
            text = "";
            colorBackground[] = {0.82, 0.84, 0.86, 1};
            x = QUOTE(BOX_X + LCD_DISPLAY_X * BOX_W);
            y = QUOTE(BOX_Y + LCD_DISPLAY_Y * BOX_H);
            w = QUOTE(LCD_DISPLAY_W * BOX_W);
            h = QUOTE(LCD_DISPLAY_H * BOX_H);
        };
    };

    class controls {
        // LCD, laid out like the original's home screen: status icons on top, the channel number,
        // the frequency large and the channel name (set by the mission) where the softkeys are
        class LcdRxTx: EGVAR(common,LcdText) {LCD_POS(0.04,0.03,0.12,0.1); crs_field = "rxtx";};
        class LcdBand: EGVAR(common,LcdText) {LCD_POS(0.18,0.03,0.16,0.1); crs_field = "band";};
        class LcdSquelch: EGVAR(common,LcdText) {LCD_POS(0.36,0.03,0.22,0.1); crs_field = "squelch"; crs_format = "CT %1";};
        class LcdPower: EGVAR(common,LcdText) {LCD_POS(0.62,0.03,0.14,0.1); crs_field = "power";};
        class LcdBattery1: EGVAR(common,LcdSegment) {LCD_POS(0.79,0.04,0.035,0.08); crs_field = "batteryBars"; crs_segment = 1;};
        class LcdBattery2: LcdBattery1 {LCD_POS(0.835,0.04,0.035,0.08); crs_segment = 2;};
        class LcdBattery3: LcdBattery1 {LCD_POS(0.88,0.04,0.035,0.08); crs_segment = 3;};
        class LcdBattery4: LcdBattery1 {LCD_POS(0.925,0.04,0.035,0.08); crs_segment = 4;};
        class LcdChannel: EGVAR(common,LcdText) {LCD_POS(0.04,0.22,0.5,0.15); crs_field = "channel2"; crs_format = "CH %1";};
        class LcdFrequency: EGVAR(common,LcdText) {LCD_POS(0.04,0.42,0.92,0.28); crs_field = "frequency";};
        class LcdName: EGVAR(common,LcdText) {LCD_POS(0.04,0.8,0.92,0.15); crs_field = "channelName";};

        // Menu pages: title and page number, a large line, a small line and a hint
        class MenuTitle: EGVAR(common,LcdText) {LCD_POS(0.04,0.03,0.6,0.14); crs_page = "menu"; crs_field = "title";};
        class MenuNumber: MenuTitle {LCD_POS(0.64,0.03,0.32,0.14); style = 1; crs_field = "number";};
        class MenuLine1: MenuTitle {LCD_POS(0.04,0.24,0.92,0.26); crs_field = "line1";};
        class MenuLine2: MenuTitle {LCD_POS(0.04,0.56,0.92,0.14); crs_field = "line2";};
        class MenuHint: MenuTitle {LCD_POS(0.04,0.8,0.92,0.14); crs_field = "hint";};

        // Boot screen: the radio's name in place of a brand logo, then the name and a progress bar
        class BootLogo: EGVAR(common,LcdText) {LCD_POS(0.04,0.3,0.92,0.3); style = 2; crs_page = "logo"; text = "DP4601e";};
        class BootName: EGVAR(common,LcdText) {LCD_POS(0.04,0.12,0.92,0.22); style = 2; crs_page = "boot"; crs_field = "name";};
        class BootProgress: EGVAR(common,LcdBar) {LCD_POS(0.1,0.56,0.8,0.1); crs_page = "boot"; crs_field = "progress";};

        // Keys: the shade under the invisible key area over the keypad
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

        // The front under the keypad, down to the radio's bottom edge (the housing's, see
        // build_models.py): puts the fullest spare battery in (common's onBattery)
        class BatteryButton: EGVAR(common,Knob) {
            idc = IDC_BATTERY;
            x = QUOTE(BOX_X + GUI_BATTERY_X * BOX_W);
            y = QUOTE(BOX_Y + (GUI_KEYPAD_Y + GUI_KEYPAD_H) * BOX_H);
            w = QUOTE(GUI_BATTERY_W * BOX_W);
            h = QUOTE((GUI_BATTERY_Y + GUI_BATTERY_H - GUI_KEYPAD_Y - GUI_KEYPAD_H) * BOX_H);
            onMouseButtonUp = QUOTE(_this call EFUNC(common,onBattery));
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

#undef SCREEN_H_FACTOR
#undef LCD_BOX_X
#undef LCD_BOX_Y
#undef LCD_BOX_W
#undef LCD_BOX_H
#undef LCD_DISPLAY_X
#undef LCD_DISPLAY_Y
#undef LCD_DISPLAY_W
#undef LCD_DISPLAY_H
