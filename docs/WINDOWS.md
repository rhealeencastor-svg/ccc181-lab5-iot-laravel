# Lab 5 on Windows

Install Git for Windows, VS Code, PHP 8.2 or later, Composer and MySQL or XAMPP. Enable pdo_mysql, pdo_sqlite, mbstring and the usual Laravel PHP extensions. Open a new PowerShell window. If XAMPP supplies PHP and php is not on your PATH, run `$env:Path = "C:\xampp\php;$env:Path"` in each terminal.

## First run

Use a short folder path such as C:\dev. Run these commands once.

```powershell
New-Item -ItemType Directory -Force C:\dev
Set-Location C:\dev
git clone https://github.com/rhealeencastor-svg/ccc181-lab5-iot-laravel.git
Set-Location .\ccc181-lab5-iot-laravel
composer install
php scripts/configure.php
php artisan key:generate
code .
```

Start MySQL in XAMPP. Create an empty database named `iot_laravel` in phpMyAdmin. Set DB_HOST, DB_PORT, DB_DATABASE, DB_USERNAME and DB_PASSWORD in the local .env to match your own MySQL installation. Keep the generated IOT_DEVICE_TOKEN private. Run the following from the project root.

```powershell
php artisan migrate
php artisan test
php artisan serve --host=127.0.0.1 --port=8000
```

Keep the terminal open. Visit http://127.0.0.1:8000/iot-dashboard on this PC. A new database starts empty. The screenshots and exported records document a previous run.

## Without a board

Import postman/Lab5.postman_collection.json in Postman. Create a local, unshared variable named deviceToken using the IOT_DEVICE_TOKEN generated on this PC. Run the collection in order. Expect two simulated rows. See [API examples](API.md).

## With an ESP32-WROOM and BME280

1. Install PlatformIO IDE in VS Code. Open a second PowerShell terminal at the repository root. Create the private header only if it does not already exist.

   ```powershell
   if (!(Test-Path esp32/include/greenhouse_config.h)) {
     Copy-Item esp32/include/greenhouse_config.example.h esp32/include/greenhouse_config.h
   }
   ipconfig
   ```

2. Edit only greenhouse_config.h. Use the local Wi-Fi name and password, the PC Wi-Fi IPv4 address in SERVER_URL, and the token from this PC's .env. Use a trusted network that allows device-to-device traffic. The example values do not connect.
3. Follow [the wiring guide](ESP32.md). Open the .code-workspace file, upload using esp32-wroom, and read the board IP in Serial Monitor at 115200 baud. A board programmed for another PC needs a new upload with your local settings.
4. Leave the dashboard running. In the second terminal at the Laravel root, replace the two example addresses with the board and PC addresses respectively.

   ```powershell
   $env:LAB5_BOARD_IP = "192.168.1.20"
   $env:APP_DEBUG = "false"
   php -d display_errors=0 -S 192.168.1.10:8000 -t public scripts/board-router.php
   ```

5. Check for HTTP 201 in Serial Monitor. Online submissions and dashboard checks each run every 15 seconds. Keep both terminals open for the demo. Stop the servers with Ctrl+C when finished.

Never commit .env, greenhouse_config.h, Postman environments or firmware binaries. If you have an existing clone, save your work and use `git pull --ff-only` instead of cloning again.
