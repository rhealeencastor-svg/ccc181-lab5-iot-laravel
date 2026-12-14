#!/bin/bash
set -eu
cd "$(dirname "$0")/.."
host=$(ipconfig getifaddr en0)
export LAB5_BOARD_IP="${1:?Pass the ESP32 IP shown in Serial Monitor}"
php -r 'foreach (array_slice($argv, 1) as $ip) {
    if (!filter_var($ip, FILTER_VALIDATE_IP, FILTER_FLAG_IPV4) ||
        !preg_match("/^(10\\.|192\\.168\\.|172\\.(1[6-9]|2[0-9]|3[01])\\.)/", $ip)) exit(1);
}' "$host" "$LAB5_BOARD_IP" || { echo "Use private Wi-Fi addresses."; exit 1; }
grep -Fq "http://$host:8000/api/iot/readings" esp32/include/greenhouse_config.h || { echo "Update SERVER_URL to use $host and re-upload."; exit 1; }
bash scripts/start-lab5.sh --db-only
export APP_DEBUG=false
exec php -d display_errors=0 -S "$host:8000" -t public scripts/board-router.php
