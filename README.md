# ESP32-C3 27MHz Wi-Fi RC Bridge

Turn any classic **27 MHz toy RC car** (using a standard `TX-2B` / `RX-2B` chipset) into a **Wi-Fi smartphone-controlled RC rig** using an **ESP32-C3 Super Mini**—with zero modifications required inside the car itself.

Built for a 1:24 **Porsche Cayenne Turbo** desk build, this project hijacks the 4 tactile switch signal pads on a standard 27 MHz remote transmitter PCB and serves a zero-dependency offline web cockpit (`http://192.168.4.1`) with a custom SVG ignition splash screen, live telemetry HUD, and hardware `BOOT` button override.

## Features
- **Universal 27 MHz Compatibility:** Works out of the box with standard active-low `TX-2B` / `RX-2B` 27 MHz RC cars.
- **Offline Wi-Fi Cockpit:** Broadcasts its own Access Point (`Porsche-Turbo`)—no internet or external libraries required.
- **Two-Way Telemetry HUD:** Displays live Drive (`FORWARD / REV`, `REVERSE`, `PARK / IDLE`) and Steering (`LEFT`, `CENTER`, `RIGHT`) state, including physical `BOOT` button presses.
- **Hardware Safety Interlock:** Prevents `Forward` and `Reverse` from firing simultaneously and uses high-impedance (`INPUT`) idle states so physical remote buttons remain usable without bus contention.

## Hardware Required
- **ESP32-C3 Super Mini** (or any ESP32-C3 board)
- **27 MHz RC Transmitter PCB** (`TX-2B` encoder, active-low tactile button matrix)
- **330Ω Resistors (×2)** *(optional current-limiting protection on steering lines)*
- **USB-C Power Supply** (laptop port or 5V USB power bank)

## Wiring Pinout

| Remote PCB Pad | ESP32-C3 Pin | Notes |
| :--- | :--- | :--- |
| `VCC` (Battery `+`) | `3V3` | Powers the 27 MHz remote directly from the ESP32-C3 |
| `GND` (Battery `-`) | `GND` | Common ground |
| `Forward` Signal | `GPIO 21` (`TX`) | Active `LOW` (`0V` = pressed, `INPUT` floating = released) |
| `Reverse` Signal | `GPIO 3` | Active `LOW` |
| `Left` Signal | `GPIO 4` | Active `LOW` (optional `330Ω` series resistor) |
| `Right` Signal | `GPIO 0` | Active `LOW` (optional `330Ω` series resistor) |
| *Onboard Rev Test* | `GPIO 9` (`BOOT`) | Built-in button triggers `Forward / Rev` directly |

> **Tip:** Probe the 4 legs of each push-button on your 27 MHz remote with a `GND` jumper (ideally through a `330Ω` resistor) to identify the two `Signal` legs before soldering.

## Quick Start
1. Open `esp32_27mhz_wifi_rc.ino` in **Arduino IDE** or **Arduino Cloud Editor**.
2. Select **`ESP32C3 Dev Module`** as your target board.
3. Disconnect external jumper wires from the ESP32-C3 during initial USB flashing, upload the sketch, and press **`RST`** once.
4. Reconnect the remote PCB wires using the pinout table above.
5. On your phone, temporarily disable Mobile Data, connect to Wi-Fi **`Porsche-Turbo`** (Password: `12345678`), and open **`http://192.168.4.1`**.

## License
MIT License — free to modify, remix, and adapt for any 27 MHz / 49 MHz RC build.
