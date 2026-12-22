# Changelog

All notable changes to this project will be documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/),
and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

<!-- TEMPLATE: `hemtt publish` looks up the entry whose heading exactly
matches the current project version (see .hemtt/project.toml's
[version] / addons/main/script_version.hpp) -- so before publishing,
rename "[Unreleased]" below to "[X.Y.Z] - YYYY-MM-DD" matching that
version, and start a fresh empty [Unreleased] section above it. -->

## [Unreleased]

## [1.2.1] - 2026-12-22

### Fixed

* Common - Fix batteries in multiplayer: other players hear a radio right after a battery swap instead of up to 5 s later, the battery button works under Zeus remote control, and the power tooltip of an empty radio shows the switch's position (#21) by Andx

## [1.2.0] - 2026-12-12

### Changed

* DP4601e - Change the boot screen to show the radio's name instead of the brand (#16) by Andx
* Common - Change ▲ / ▼ in the radio menus: ▲ is now the next page and ▼ the previous one, and they no longer leave the menu for the home screen (#17) by Andx

### Added

* XTS 5000 - Add the XTS 5000 as an ACRE2 radio, with a radio window, channel and volume knobs, soft keys, a keypad and a battery (#15) by Andx
* GM3689 - Add the GM3689 as an ACRE2 vehicle radio, with a radio window, a rack for vehicles and a radio station to place in Eden and Zeus (#17) by Andx
* STP8000 - Add the STP8000, the handheld of European police and fire services, as an ACRE2 radio, with a radio window, context keys, a keypad, GPS and a battery (#18) by Andx

### Fixed

* Common - Fix the grid on the GPS page being cut off on the DP4601e (#18) by Andx

## [1.1.0] - 2026-12-11

### Added

* DP4601e - Add the DP4601e as an ACRE2 radio, with a radio window, channel and volume knobs, GPS and a battery (#13) by Andx

## [1.0.1] - 2026-12-05

### Fixed

* UV-5R, VX-8 - Fix a script error and a dropped transmission when two radios reach a receiver at exactly the same signal strength (#9) by Andx

## [1.0.0] - 2026-12-04

### Added

* Main - Add the Baofeng UV-5R and Yaesu VX-8 as ACRE2 radios, with radio windows, menus, CTCSS, two bands, GPS (VX-8) and optional batteries by Andx
