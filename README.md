# Car HUD

Car HUD is a DIY heads-up display that shows real-time vehicle data on an ESP32-based screen using a BLE OBD2 ELM327 Mini adapter.

The system communicates with the vehicle ECU over ISO 15765-4 (CAN) and renders telemetry using LVGL.

## Features

- BLE connection to OBD2 ELM327 Mini adapter
- ISO 15765-4 CAN protocol
- Real-time vehicle telemetry
- ESP32-based display

## Hardware

- [`OBD2 ELM327 Mini adapter (BLE)`](https://www.google.com/search?q=elm327+mini)

![ELM 327](images/elm_327_mini.png?raw=true "elm_327")

- [`Viewe SmartRing Display`](https://viewedisplay.com/product/esp32-1-8-inch-round-amoled-touch-display-arduino-lvgl-wifi-voice-assistant-ai-smart-displays/)

![Viewe SmartRing](images/viewe_smartring.png?raw=true "smartring")

## Parameters

- Engine RPM
- Vehicle Speed
- Coolant Temperature
- Fuel Level

Protocol: ISO 15765-4 CAN

## UI

Built with [`LVGL Pro`](https://pro.lvgl.io/).

| Boot                                                     | Dashboard                                                               | Settings                                                             |
| -------------------------------------------------------- | ----------------------------------------------------------------------- | -------------------------------------------------------------------- |
| ![Boot](lib/hud_ui/screenshots/boot.png?raw=true "boot") | ![Dashboard](lib/hud_ui/screenshots/dashboard.png?raw=true "dashboard") | ![Settings](lib/hud_ui/screenshots/settings.png?raw=true "settings") |

## Changes compared to the upstream repository

This project is a fork of [fbiego/car-hud](https://github.com/fbiego/car-hud). The changes below are the working-tree differences from upstream `master` (commit `fc1d22e`).

### New hardware target: ESP32-C6 with GC9A01 (240x240)

- New PlatformIO environment `esp32_c6` in [platformio.ini](platformio.ini). It is now the default environment.
- It uses the pioarduino fork of the `espressif32` platform, because the official platform does not support the ESP32-C6 with Arduino core 3.x.
- Display driver is LovyanGFX 1.2.36 and BLE is NimBLE-Arduino 2.6.1.
- New pin set `ESP32C6_GC9A01` in [include/displays/pins.h](include/displays/pins.h), with the wiring table in its header comment. Touch (CST816S) is enabled on GPIO 22/23/18/19. Set these to `-1` if your module has no touch.
- `generic.hpp` now takes the SPI write frequency from `SPI_WRITE_FREQ`, skips touch setup when no I2C pins are defined, and has a `setFlipMode()` helper for the HUD mirroring setting.

### Layout for 240x240 screens

- The LVGL Pro screens are designed for 466x466. [include/ui_scale.hpp](include/ui_scale.hpp) scales the screens at runtime, so the generated files were not edited.
- `setup()` in [src/main.cpp](src/main.cpp) calls `ui_scale_tree()` for the boot, dashboard and settings screens when the screen is narrower than 466 px.
- Small fonts (14, 21 and 77 px) in [src/fonts/](src/fonts/) replace the 24, 40 and 150 px fonts on small screens.

### Boot logo

- The Subaru logo was replaced with the Fiat Automobiles badge (400x400 px, RGB565A8).
- The image files were renamed to `images/fiat_logo.png` and `images/fiat_logo_data.c`. The LVGL symbol is `fiat_logo`, and it is referenced from `globals.xml`, `boot.xml` and the generated `hud_ui_gen.c`/`.h`.

### Fuel level

- The fuel level (PID 0x2F) is converted to litres using `FUEL_TANK_LITRES` in [src/main.cpp](src/main.cpp), set to 35 L. The upstream code assumed a 50 L tank.

### Other

- `platformio.ini`: `default_envs` is `esp32_c6`. The `viewe_smartring` line is commented out.
- `.vscode/extensions.json` recommends `pioarduino.pioarduino-ide`.
- Upstream's `README.md` formatting was reflowed (whitespace and the screenshot table).

### Not yet tested

- The ESP32-C6 build and the GC9A01 display have not been tested on hardware. The wiring is a proposal and needs checking against your module.
- The fuel calculation has not been tested in a car.