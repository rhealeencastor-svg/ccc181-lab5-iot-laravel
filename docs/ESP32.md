# Lab 5 · BME280 wiring and setup

## Wiring

Unplug USB first. Use a 3.3 V-compatible BME280 breakout with I²C pull-ups. Follow the printed pin names, since module pin order varies. Use only the column for your board.

| BME280 | ESP32-WROOM DevKit (esp32dev) | ESP32-S3-DevKitC-1 |
| --- | --- | --- |
| VIN or VCC | 3V3 | 3V3 |
| GND | GND | GND |
| SDA or SDI | GPIO 21 | GPIO 8 |
| SCL or SCK | GPIO 22 | GPIO 9 |

For a six-pin breakout, follow its I²C jumper instructions. If the pins are unstrapped, connect CSB (CS) to 3V3 and SDO to GND for 0x76 or 3V3 for 0x77. The firmware checks both addresses. A four-pin I²C module needs only the table above. A BMP280 lacks humidity sensing.

[Adafruit wiring guide](https://learn.adafruit.com/adafruit-bme280-humidity-barometric-pressure-temperature-sensor-breakout/arduino-test) · [Bosch BME280 datasheet](https://www.bosch-sensortec.com/media/boschsensortec/downloads/datasheets/bst-bme280-ds002.pdf)

## PlatformIO in VS Code

Open the `esp32` folder. Copy `include/greenhouse_config.example.h` to `include/greenhouse_config.h` and edit only the local copy.

| Setting | What to enter |
| --- | --- |
| WIFI_SSID / WIFI_PASSWORD | Your 2.4 GHz Wi-Fi credentials |
| SERVER_URL | `http://COMPUTER_LAN_IP:8000/api/iot/readings` |
| DEVICE_TOKEN | Same IOT_DEVICE_TOKEN as Laravel's local .env |
| DEVICE_ID | An identifier such as ESP32-GREENHOUSE-01 |
| USE_SIMULATED_READINGS | false for a real sensor; true only for a labeled simulation |

Do not use `localhost` or `127.0.0.1` as the ESP32's server address: they refer to the ESP32 itself. Find the computer's Wi-Fi LAN address in macOS System Settings → Wi-Fi → Details → TCP/IP, or run `ipconfig` on Windows.

On the original Mac, keep the dashboard server on localhost. In a second terminal at the project root, run `bash scripts/start-board.sh BOARD_IP` with the ESP32 address shown in Serial Monitor. SERVER_URL must point to the Mac’s current Wi-Fi address. On another computer, follow the README for the PHP listener.

CLI alternatives to VS Code's Build and Upload buttons:

```bash
cd esp32
pio run -e esp32-wroom
pio run -e esp32-wroom -t upload
pio device monitor --baud 115200
```

Use `-e esp32-s3` instead for the S3. Do not upload until the correct board environment and USB port are selected. PlatformIO downloads the pinned platform and Adafruit libraries on first build.

## Expected behavior

At 115200 baud, reset the board and look for `BME280 detected` with its address. This check runs even without Wi-Fi credentials in physical mode. The sketch then checks local configuration, connects to Wi-Fi, reads the sensor, and sends JSON every 15 seconds. It attempts Wi-Fi reconnection when disconnected. NTP provides an optional UTC device timestamp; without NTP, readings can still be sent with the server's receipt time. Failed sensor reads are skipped. The sketch does not queue or replay lost readings.

Serial Monitor displays measurement values and HTTP status. **201** means saved; **401** means token mismatch; **422** means invalid input. Negative HTTP codes usually mean the server cannot be reached. Check LAN IP, port 8000, server binding, and the firewall on your trusted network.

This is a local HTTP lab example. The physical test used the WROOM target and a BME280 at 0x76.

## Arduino IDE alternative

PlatformIO is the primary layout, matching the earlier VS Code lab workflow. For Arduino IDE, create a sketch folder named `GreenhouseMonitor`, copy `src/main.cpp` into `GreenhouseMonitor.ino`, and copy your local `include/greenhouse_config.h` into that folder. Install the Espressif ESP32 board package, Adafruit BME280 Library, Adafruit BusIO, and Adafruit Unified Sensor. Select the matching board and serial port. Then compile and upload. Keep that local credential file out of Git.
