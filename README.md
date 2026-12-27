<div align="center">

![Header Image](doc/logo/watchface_collage.png)

<br>

[![GitHub tag](https://img.shields.io/github/tag/YOUR_USER/YOUR_REPO?include_prereleases=&sort=semver&color=blue)](https://github.com/YOUR_USER/YOUR_REPO/releases)
[![GitHub License](https://img.shields.io/github/license/InfiniTimeOrg/InfiniTime)](https://github.com/InfiniTimeOrg/InfiniTime/blob/main/LICENSE)
[![Issues](https://img.shields.io/github/issues/YOUR_USER/YOUR_REPO)](https://github.com/YOUR_USER/YOUR_REPO/issues)
[![Pull Requests](https://img.shields.io/github/issues-pr/YOUR_USER/YOUR_REPO)](https://github.com/YOUR_USER/YOUR_REPO/pulls)
[![Downloads](https://img.shields.io/github/downloads/YOUR_USER/YOUR_REPO/total)](https://github.com/YOUR_USER/YOUR_REPO)
[![Stars](https://img.shields.io/github/stars/YOUR_USER/YOUR_REPO?style=social)](https://github.com/YOUR_USER/YOUR_REPO/stargazers)
[![Forks](https://img.shields.io/github/forks/YOUR_USER/YOUR_REPO?style=social)](https://github.com/YOUR_USER/YOUR_REPO/network/members)

# FreeTime

*Independent, AI-friendly fork of [InfiniTime](https://github.com/InfiniTimeOrg/InfiniTime) — fast open-source firmware for the [PineTime smartwatch](https://pine64.org/devices/pinetime/) in modern C++.*

<br>

</div>

> **Fork note:** This repository is not affiliated with or endorsed by `InfiniTimeOrg`. AI-assisted code, agents, and experimental changes are allowed here; see [CONTRIBUTING.md](CONTRIBUTING.md) for local contribution notes.

## New to FreeTime?

- [Getting started](doc/gettingStarted/gettingStarted-1.0.md)
- [Updating the software](doc/gettingStarted/updating-software.md)
- [About the firmware and bootloader](doc/gettingStarted/about-software.md)
- [Available apps](doc/gettingStarted/Applications.md)
- [Available watch faces](/doc/gettingStarted/Watchfaces.md)
- [PineTimeStyle Watch face](https://pine64.org/documentation/PineTime/Watchfaces/PineTimeStyle)
  - [Weather integration](https://pine64.org/documentation/PineTime/Software/InfiniTime_weather/)

### Companion apps

- [Gadgetbridge](https://gadgetbridge.org/) (Android)
- [Amazfish](https://github.com/piggz/harbour-amazfish/) ([SailfishOS](https://sailfishos-chum.github.io/apps/harbour-amazfish/), [Ubuntu Touch](https://open-store.io/app/uk.co.piggz.amazfish), [Flatpak](https://flathub.org/apps/uk.co.piggz.amazfish))
- [Siglo](https://github.com/alexr4535/siglo) (Linux)
- [InfiniLink](https://github.com/InfiniTimeOrg/InfiniLink) (iOS)
- [ITD](https://gitea.elara.ws/Elara6331/itd) (Linux)
- [WatchMate](https://github.com/azymohliad/watchmate) (Linux)
- [InfiniTimeExplorer](https://infinitimeexplorer.netlify.app) (Web)

<br>

> *InfiniTimeExplorer is only compatible with web browsers that support Web BLE. Current fully supported browsers include Chrome and Microsoft Edge.*
>
> *We removed mentions to NRFConnect as this app is closed source and recent versions do not work anymore with InfiniTime (the last version known to work is 4.24.3). If you used NRFConnect in the past, we recommend you switch to [Gadgetbridge](https://gadgetbridge.org/).*

## Development

- [Upstream Vision](doc/InfiniTimeVision.md)
- [Rough structure of the code](doc/code/Intro.md)
- [How to implement an application](doc/code/Apps.md)
- [Generate the fonts and symbols](src/displayapp/fonts/README.md)
- [Tips on designing an app UI](doc/ui_guidelines.md)
- [Bootloader, OTA and DFU](bootloader/README.md)
- [External resources](doc/ExternalResources.md)

### Contributing

- [How to contribute](CONTRIBUTING.md)
- [Coding conventions](doc/coding-convention.md)

### Build, flash and debug

- [InfiniTime simulator](https://github.com/InfiniTimeOrg/InfiniSim)
- [Build the project](doc/buildAndProgram.md)
- [Build the project with Docker](doc/buildWithDocker.md)
- [Build the project with VSCode](doc/buildWithVScode.md)
- [Flash the firmware using OpenOCD and STLinkV2](doc/openOCD.md)
- [Flash the firmware using SWD interface](doc/SWD.md)
- [Flash the firmware using JLink](doc/jlink.md)
- [Flash the firmware using GDB](doc/gdb.md)
- [Stub using NRF52-DK](doc/PinetimeStubWithNrf52DK.md)

### API

- [BLE implementation and API](doc/ble.md)

### Architecture and technical topics

- [Memory analysis](doc/MemoryAnalysis.md)

### Project management

- [Maintainer's guide](doc/maintainer-guide.md)
- [Versioning](doc/versioning.md)
- [Project branches](doc/branches.md)
- [Files included in the release notes](doc/filesInReleaseNotes.md)
- [Files needed by the factory](doc/files-needed-by-factory.md)

## Licenses

This project is forked from [InfiniTime](https://github.com/InfiniTimeOrg/InfiniTime) and is released under the GNU General Public License version 3 or, at your option, any later version.

It integrates the following projects:

- RTOS: **[FreeRTOS](https://freertos.org)** under the MIT license
- UI: **[LittleVGL/LVGL](https://lvgl.io/)** under the MIT license
- BLE stack: **[NimBLE](https://github.com/apache/mynewt-nimble)** under the Apache 2.0 license
- Font: **[Jetbrains Mono](https://www.jetbrains.com/fr-fr/lp/mono/)** under the Apache 2.0 license

## Credits

This fork builds on the work of the [InfiniTime](https://github.com/InfiniTimeOrg/InfiniTime) maintainers, contributors, and the broader `#pinetime` community.

Upstream highlights carried over from InfiniTime:

- [Atc1441](https://github.com/atc1441/): Arduino-based firmware for PineTime and related smartwatches, plus early BMA421 motion sensor and I²C driver work.
- [Koen](https://github.com/bosmoment): RiotOS-based firmware work and NimBLE/LVGL integration experience.
- [Lup Yuen Lee](https://github.com/lupyuen): Rust firmware, MCUBoot bootloader work, Flutter companion app work, and PineTime documentation.
