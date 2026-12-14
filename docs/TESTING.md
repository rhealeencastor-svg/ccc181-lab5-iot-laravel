# CCC181 Lab 5 · Smart Greenhouse Monitoring System

**Software demonstration · 15 December 2026, 12:17 AM Philippine time**

The test used two simulated readings. Postman’s Newman 6.2.3 runner sent HTTP requests to Laravel 12.72.0 on this Mac. The API checked the bearer token, validated each reading and saved accepted values through the SensorReading model. The Blade dashboard queried the latest 20 rows and displayed their receipt times in Manila time.

## Results

All 9 requests completed and all 18 Postman assertions passed. The local database contained zero readings before the run and exactly two afterward. A separate Laravel test suite passed 11 tests with 69 assertions using in-memory SQLite, including the empty dashboard and the 20-row history limit.

| Test | Observed result | Outcome |
|---|---|---|
| Database migration | 2026_11_16_000001_create_sensor_readings_table ran in batch 1 | Pass |
| Submit SIM-LAB5-A | 201, saved ID 1 | Pass |
| Submit SIM-LAB5-B | 201, saved ID 2 | Pass |
| Missing token | 401, no insert | Pass |
| Incorrect token | 401, no insert | Pass |
| 150 °C and 120% humidity | 422, both fields rejected | Pass |
| Missing humidity | 422, humidity required | Pass |
| GET latest | 200, ID 2 | Pass |
| GET history | 200, IDs 2 then 1 | Pass |
| Dashboard and browser refresh | 200, both devices visible, B shown as latest | Pass |
| Firmware builds | BME280 firmware compiled for ESP32-WROOM and ESP32-S3 with PlatformIO | Pass |
| ESP32-WROOM upload and BME280 detection | Flash verified, chip ID 0x60 at 0x76 | Pass |
| USB measurements and Wi-Fi association | Two physical readings and a Wi-Fi connection | Pass |
| Board to Laravel | Initial connection failed. Three real readings saved after Wi-Fi listener started | Pass |

## Physical retest · 15 December 2026, 12:44 AM Philippine time

The ESP32 read 30.29 °C and 71.78% RH over USB, then 30.30 °C and 71.90% RH after Wi-Fi connected. The sensor used SDA GPIO 21 and SCL GPIO 22. Simulation was disabled. The second reading was not saved by Laravel. The server listened only on 127.0.0.1:8000. See the [serial log](bme280-usb-retest.txt).

## End-to-end Wi-Fi retest · 15 December 2026

After starting the board-only listener, the authenticated Laravel endpoint saved these physical readings from ESP32-GREENHOUSE-01. Times are Philippine local receipt times.

| ID | Received | Temperature | Relative humidity |
|---|---|---:|---:|
| 3 | 12:46:23 AM | 30.07 °C | 69.75% |
| 4 | 12:46:54 AM | 29.97 °C | 70.08% |
| 5 | 12:47:24 AM | 29.95 °C | 70.21% |

The page advanced from ID 4 to ID 5 automatically. The latest API response and a direct database query matched the displayed values. The original SIM- rows remain in history.

![Physical BME280 readings](dashboard-bme280.jpg)

### Restart on this Mac

Use trusted Wi-Fi. Run `bash scripts/start-lab5.sh` in one terminal if the local dashboard is offline. In another, run `bash scripts/start-board.sh BOARD_IP`, replacing BOARD_IP with the ESP32 IP from Serial Monitor. Leave both running. If the Mac changes IP, update SERVER_URL in the private header and re-upload. The board listener accepts only the specified IP and POST path. The dashboard stays at http://127.0.0.1:8000/iot-dashboard. Stop the board listener with Ctrl+C after the demo.

The following database records and screenshot belong to the earlier Postman simulation.

## Database evidence

A direct query of iot_laravel.sensor_readings returned the following records after testing. The requests omitted the optional device timestamp, so the dashboard shows “Not provided” in that column.

| ID | Simulated device | Temperature | Humidity | Received (UTC) |
|---|---|---:|---:|---|
| 1 | SIM-LAB5-A | 27.50 °C | 65.25% | 2026-12-14 16:17:49 |
| 2 | SIM-LAB5-B | 28.75 °C | 68.50% | 2026-12-14 16:17:49 |

![Dashboard after simulated submissions](dashboard-simulated.jpg)

[Postman collection](../postman/Lab5.postman_collection.json) · [Saved responses](../postman/results.json) · [Architecture and API](API.md) · [Guide answers](GUIDE-ANSWERS.md)

## Repeat the demo on this Mac

1. Open the project root in VS Code. If the site is offline, run `bash scripts/start-lab5.sh` and leave the terminal open.
2. Open [the dashboard](http://127.0.0.1:8000/iot-dashboard). Use a second terminal for `node scripts/test-lab5.cjs`. Every complete run adds two simulated rows. Click **Refresh readings**. The results above describe the first run.
3. To use Postman Desktop instead, import the collection and set a local, unshared secret environment variable named `deviceToken` from the local IOT_DEVICE_TOKEN. Run requests in order. Keep tokens and .env out of screenshots and submissions.

The application uses the MySQL driver with XAMPP MariaDB 10.4.28 in a separate local directory at ~/Documents/Codex/.ccc181-lab5-db. The database accepts local socket connections only. It will not appear in the default XAMPP phpMyAdmin instance. The startup script is specific to this Mac. Other computers should follow README setup and install Newman 6 if using the command-line runner.

## Limits

The retest confirms sensor communication, not calibration accuracy. The successful test was verified through database and browser observations. The [PlatformIO Serial Monitor screenshot](serial-live.jpg) confirms HTTP 201 for the physical readings. See the [database check](database-check.txt) for the matching rows.

## Automated feature coverage

The feature suite uses an isolated in-memory SQLite database. It checks:

- Valid POST returns 201 and saves the record.
- Offset device timestamps are normalized to UTC.
- Omitted optional timestamp is accepted.
- Missing/wrong tokens return 401 and save no row.
- Blank configured token fails closed.
- Missing fields, out-of-range values, nonnumeric values, long/invalid device IDs, and invalid dates return 422.
- Range boundaries are accepted.
- Empty history returns an empty array; empty latest returns 404.
- History is limited to 20, newest first.
- Empty and populated dashboard states work; device text is escaped.

## 15-second retest on 15 December 2026

After the earlier screenshots, the board and dashboard were set to independent 15-second intervals. Laravel received records 27, 28 and 29 at 00:58:34, 00:58:49 and 00:59:04 Philippine time. Serial Monitor reported 201 for all three. Offline readings remain at three seconds, with Wi-Fi retries every 30 seconds.
