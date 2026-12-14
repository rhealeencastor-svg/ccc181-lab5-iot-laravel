# CCC181 Laboratory 5 demonstration

## Before class

Keep the private .env and greenhouse_config.h on the demo computer. Confirm the network permits device-to-device traffic. Follow TESTING.md to start both servers on the original Mac. If the network changed, update the private Wi-Fi settings and SERVER_URL before uploading. Never project the private files or the Postman authorization field.

## Suggested three-minute sequence

1. **Database and API (35 seconds).** Run `php artisan migrate:status` and `php artisan route:list --path=iot`. Point out the sensor_readings migration, POST route and both GET routes.
2. **Live sensor (55 seconds).** Show the four wires, then PlatformIO Monitor at 115200 baud. Wait for a reading and HTTP 201. Compare its response ID and values with the dashboard. Explain that the board submits every 15 seconds and the browser checks independently every 15 seconds.
3. **Validation and token (45 seconds).** Show the retained Newman responses for HTTP 401 and 422. To demonstrate live, run only the missing-token and outside-limits requests in the imported collection. The outside-limits request requires a valid local deviceToken. Both should fail without inserting a row.
4. **Readback (30 seconds).** Open http://127.0.0.1:8000/api/iot/readings/latest and http://127.0.0.1:8000/api/iot/readings. Compare the newest ID with the first dashboard row.
5. **Limits (15 seconds).** Explain that Wi-Fi loss interrupts uploads. The board keeps printing local readings and retries, but missed samples are not replayed. The lab did not calibrate the sensor.

## If the live network is unavailable

Present the saved serial screenshot, dashboard screenshot and database output as evidence of the earlier run. Label any Postman data as simulated. A recorded result does not count as a new live submission.
