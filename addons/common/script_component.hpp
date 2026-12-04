#define COMPONENT common
#define COMPONENT_BEAUTIFIED Common
#include "\z\crs\addons\main\script_mod.hpp"
#include "\z\crs\addons\main\script_macros.hpp"
#include "script_radio.hpp"

// Channel plan shared by all radios, so they are in the same net by default. Each preset has
// CHANNEL_COUNT channels per band; channel indexes 0-15 are the lower band, 16-31 the upper band
// (BAND page and key). Lower band: the suite's own VHF net, 25 kHz apart, no tone; the four
// presets continue each other (default 145.000-145.375, default2 145.400-145.775 and so on).
// Upper band: exactly ACRE2's Baofeng BF-888S presets (400.00 MHz upwards, 10 kHz apart, CTCSS
// 69.3 Hz), so the radios talk to the BF-888S out of the box.
#define CHANNEL_COUNT 16
#define LOWER_BASE_FREQUENCY 145
#define LOWER_CHANNEL_SPACING 0.025
#define UPPER_BASE_FREQUENCY 400
#define UPPER_CHANNEL_SPACING 0.01
#define UPPER_TONE 69.3
// Band names on the displays, lower band first
#define BAND_NAMES ["VHF", "UHF"]
// Characters of a channel name the radio displays show (menuHome); ACRE2's hints show it all
#define CHANNEL_NAME_LENGTH 7

// Battery charge (0-1) below which the battery on the LCD blinks
#define BATTERY_LOW 0.1

// How often (seconds) a player's radios are checked for an empty battery, for the hint
#define BATTERY_CHECK_INTERVAL 10

// How often (seconds) the open radio dialog's LCD is updated
#define LCD_REFRESH_INTERVAL 0.25

// Switching a radio on (startBoot), timed like ACRE2's AN/PRC-152: its on/off state while it boots
// (ACRE2 only uses radios whose state is 1) and how long that takes (seconds), with the logo on
// the LCD. After that the radio works, but the LCD shows a progress bar and the keys do nothing
// until BOOT_SCREEN_TIME (seconds from switching on).
#define RADIO_BOOTING 0.5
#define BOOT_TIME 3
#define BOOT_SCREEN_TIME 8.25

// Battery swap animation in the radio dialog (changeBattery): seconds per slide off or on, and
// the pause without battery between them
#define BATTERY_SLIDE_TIME 0.6
#define BATTERY_SWAP_PAUSE 0.3

// The 50 standard CTCSS tones (Hz) the TONE menu page accepts
#define CTCSS_TONES [67, 69.3, 71.9, 74.4, 77, 79.7, 82.5, 85.4, 88.5, 91.5, 94.8, 97.4, 100, 103.5, 107.2, 110.9, 114.8, 118.8, 123, 127.3, 131.8, 136.5, 141.3, 146.2, 151.4, 156.7, 159.8, 162.2, 165.5, 167.9, 171.3, 173.8, 177.3, 179.9, 183.5, 186.2, 189.9, 192.8, 196.6, 199.5, 203.5, 206.5, 210.7, 218.1, 225.7, 229.1, 233.6, 241.8, 250.3, 254.1]

// Volume knob step; five steps from off to full
#define VOLUME_STEP 0.2
