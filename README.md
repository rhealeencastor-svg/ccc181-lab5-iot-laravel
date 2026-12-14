# CCC181 Lab 5: ESP32 + Laravel

A Smart Greenhouse Monitoring System for CCC181 Laboratory No. 5. An ESP32 sends temperature and humidity to a Laravel API. MySQL stores the readings, and a Blade dashboard shows the latest measurement and 20 recent readings.

**[Start here on Windows](docs/WINDOWS.md)**

[Technical report](docs/report/CCC181-Lab5-Report.pdf) · [Editable report](docs/report/CCC181-Lab5-Report.docx) · [Architecture](docs/report/CCC181-Lab5-Architecture.pdf)

## Programs

- The repository root is the Laravel 12 application.
- `esp32` is the PlatformIO program for one ESP32-WROOM or ESP32-S3.
- `docs` contains the API guide, wiring, testing checklist, and integration notes.
- `tests/Feature/SensorReadingTest.php` tests the API and dashboard using an isolated in-memory database.

This standalone Lab 5 project uses an ESP32-WROOM and a BME280. For the recorded demonstration, see [testing evidence](docs/TESTING.md) and [demo checklist](docs/DEMO.md).

## Run Laravel first

Install PHP 8.2+ with MySQL and SQLite extensions, Composer, and MySQL (XAMPP is fine). No Node.js build is needed for this dashboard.

1. Clone the repository or extract the submitted source folder and open the folder containing `artisan` in VS Code.

2. Install dependencies and prepare local configuration:

   ```bash
   composer install
   php scripts/configure.php
   php artisan key:generate
   ```

3. Start MySQL. Create an empty database named `iot_laravel` using phpMyAdmin or your MySQL client. Edit `DB_*` settings in `.env` to match your local database. The example assumes local MySQL, user `root`, and a blank password; change these if your setup differs.

4. Create the table and start the server:

   ```bash
   php artisan migrate
   php artisan serve
   ```

5. Open http://127.0.0.1:8000/iot-dashboard. It will be empty until you submit a reading. Follow [the API guide](docs/API.md) to test with Postman before connecting hardware.

The configuration script generates a random `IOT_DEVICE_TOKEN` in your local `.env` and preserves an existing token. Use that same token in Postman and the ESP32 configuration. Keep the real `.env` and `esp32/include/greenhouse_config.h` private; Git ignores both. After changing `.env`, run `php artisan config:clear` and restart the server. The app uses `config('iot.device_token')`, so device authentication also works with Laravel's configuration cache.

Composer resolves dependencies for PHP 8.2 compatibility to avoid the PHP-version mismatch encountered in the earlier CRUD setup. Keep the generated `composer.lock` when working as a group.

## Connect one ESP32

Install PlatformIO in VS Code. Open the `esp32` folder as a separate project.

1. Copy `esp32/include/greenhouse_config.example.h` to `esp32/include/greenhouse_config.h`.
2. Set your 2.4 GHz Wi-Fi name and password, computer LAN IP in `SERVER_URL`, and the matching Laravel device token. Use an identifier such as `ESP32-GREENHOUSE-01` with letters, digits, and hyphens.
3. Select `esp32-wroom` for an ESP32-WROOM board or `esp32-s3` for an ESP32-S3-DevKitC-1. Build before uploading.
4. Wire the BME280 over I²C using [the board-specific wiring table](docs/ESP32.md). The sketch checks addresses 0x76 and 0x77.
5. Keep the dashboard on localhost. On the original Mac, follow [the local restart steps](docs/TESTING.md). On a different computer with the database and localhost server running, use a second terminal at the project root. On a trusted private network, replace BOARD_IP with the board address printed in Serial Monitor and COMPUTER_IP with the Wi-Fi address used in SERVER_URL. In PowerShell run:

   ```powershell
   $env:LAB5_BOARD_IP="BOARD_IP"
   $env:APP_DEBUG="false"
   php -d display_errors=0 -S COMPUTER_IP:8000 -t public scripts/board-router.php
   ```

6. Keep the computer and ESP32 on the same trusted Wi-Fi network. Upload, then open Serial Monitor at **115200 baud**. A saved reading returns **HTTP 201**.
7. Refresh the dashboard to see the new reading. The sketch sends every 15 seconds.

The firmware compiles with placeholder configuration, but intentionally does not connect until you add your local settings. If you do not have a sensor, set `USE_SIMULATED_READINGS` to `true`; Serial Monitor labels those readings as simulated. Do not present simulated values as real sensor evidence.

## Test

```bash
composer test
```

Tests cover valid readings, invalid data, authentication, empty configuration, timestamp conversion, the latest 20 records, and dashboard rendering/escaping. They use SQLite in memory and do not touch your MySQL data.

The GitHub Actions workflow runs the PHP tests and builds both ESP32 board targets. See the actual results in the **Actions** tab. The manual checklist and report are in [docs/TESTING.md](docs/TESTING.md).

## Verification

The physical WROOM board submitted BME280 readings to Laravel. See docs/TESTING.md for the measured results. To repeat the Postman collection, import postman/Lab5.postman_collection.json or install Newman locally with `npm install --no-save --package-lock=false newman@6.2.3` and run `node scripts/test-lab5.cjs`. Run the collection with the board disconnected to avoid interleaved submissions. The test adds two simulated records.
