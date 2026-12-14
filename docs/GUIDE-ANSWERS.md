# CCC181 Laboratory 5 · Guide questions

1. **What is Laravel’s role?** Laravel receives the readings, checks the device token and values, saves accepted data in the database, and supplies the latest readings to the dashboard.

2. **Why use a REST API instead of connecting directly to MySQL?** The ESP32 only needs the API address and device token. Laravel keeps the database credentials on the computer and checks each submission before writing it.

3. **What does the SensorReading model do?** It represents a row in sensor_readings. It allows the device ID, temperature, humidity and measurement time to be saved, and converts the measurements to numbers and the device timestamp to a date object.

4. **Why validate data?** Invalid readings would make the dashboard misleading. The API rejected 150 °C and 120% humidity with HTTP 422. Neither value entered the table.

5. **How do 201, 401 and 422 differ?** A 201 means Laravel saved the reading. A 401 means the token was missing or incorrect. A 422 means the submitted data failed validation.

6. **How does the bearer token help?** The middleware checks the submitted token against the configured value before the controller processes the reading. It protects submissions. The classroom GET routes remain open, and the token itself does not encrypt traffic.

7. **Why use the computer’s LAN IP?** On the ESP32, localhost refers to the board. The board needs the computer’s network address and a Laravel server reachable on that network. Postman can use localhost when it runs on the same Mac as Laravel.

8. **What happens during Wi-Fi loss?** The sketch continues to print readings over USB while disconnected and attempts Wi-Fi reconnection every 30 seconds. If a request fails in transit, it logs the error. It does not buffer missed readings for later delivery. This behavior was reviewed in code only.

9. **How could the dashboard refresh every five seconds?** Change the refresh timer from 15000 to 5000 milliseconds and update the status text. The current dashboard checks /iot-dashboard every 15 seconds. When the latest ID changes, the script replaces the cards and history without reloading the page. A failed request leaves the last values visible and displays a warning.

10. **How could the system support a temperature alert or pump?** Compare each accepted temperature with a configurable threshold and display a warning with the device ID and time. A pump extension would need authorized commands, a suitable driver, a separate power supply and an automatic runtime limit. Neither extension was tested.
