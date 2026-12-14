#include <Arduino.h>
#include <WiFi.h>
#include <HTTPClient.h>
#include <Wire.h>
#include <Adafruit_BME280.h>
#include <time.h>
#include <math.h>

// A project-specific name avoids unrelated framework headers named config.h.
#if __has_include("greenhouse_config.h")
#include "greenhouse_config.h"
#else
#include "greenhouse_config.example.h"
#endif

Adafruit_BME280 bme;
uint8_t sensorAddress = 0;

bool connectSensor() {
    for (uint8_t address : {0x76, 0x77}) {
        Wire.beginTransmission(address);
        Wire.write(0xD0); // Chip identification register
        const uint8_t status = Wire.endTransmission();
        if (status != 0) {
            Serial.printf("I2C 0x%02X: status %d (SDA %d=%d, SCL %d=%d)\n",
                          address, status, SDA, digitalRead(SDA), SCL, digitalRead(SCL));
            continue;
        }
        if (Wire.requestFrom(address, (uint8_t)1) != 1) continue;
        const int chipId = Wire.read();
        Serial.printf("I2C 0x%02X: chip ID 0x%02X (BME280 expects 0x60)\n", address, chipId);
        if (chipId == 0x60 && bme.begin(address, &Wire)) {
            sensorAddress = address;
            Serial.printf("BME280 detected at 0x%02X (SDA %d, SCL %d)\n", address, SDA, SCL);
            return true;
        }
    }
    Serial.println("BME280 not detected. Check power, GND, SDA, SCL and sensor model.");
    return false;
}

const unsigned long INTERVAL_MS = 15000UL;
const unsigned long RECONNECT_MS = 30000UL;
unsigned long lastReading = 0;
unsigned long lastReconnect = 0;
bool configured = false;

bool hasConfiguration() {
    return String(WIFI_SSID) != "YOUR_WIFI_NAME" && strlen(WIFI_SSID) > 0 &&
           String(DEVICE_TOKEN) != "YOUR_DEVICE_TOKEN_FROM_LARAVEL_ENV" && strlen(DEVICE_TOKEN) > 0;
}

void sendReading() {
    float temperature;
    float humidity;
    if (USE_SIMULATED_READINGS) {
        temperature = 28.0f + 2.0f * sinf(millis() / 60000.0f);
        humidity = 65.0f + 5.0f * cosf(millis() / 60000.0f);
        Serial.println("SIMULATED reading (not a physical sensor measurement).");
    } else {
        if (!sensorAddress && !connectSensor()) return;
        Wire.beginTransmission(sensorAddress);
        if (Wire.endTransmission() != 0) {
            sensorAddress = 0;
            Serial.println("BME280 disconnected. Skipping reading.");
            return;
        }
        temperature = bme.readTemperature();
        humidity = bme.readHumidity();
    }

    if (!isfinite(temperature) || !isfinite(humidity)) {
        sensorAddress = 0;
        Serial.println("Invalid BME280 reading. Skipping submission.");
        return;
    }

    if (!configured || WiFi.status() != WL_CONNECTED) {
        Serial.printf("[%lu ms] %s | Temperature: %.2f C | Humidity: %.2f %% | USB only\n",
                      millis(), USE_SIMULATED_READINGS ? "SIMULATED" : "BME280", temperature, humidity);
        return;
    }

    String payload = "{\"device_id\":\"";
    payload += DEVICE_ID;
    payload += "\",\"temperature\":";
    payload += String(temperature, 2);
    payload += ",\"humidity\":";
    payload += String(humidity, 2);

    struct tm timeInfo;
    if (getLocalTime(&timeInfo, 10)) {
        char timestamp[25];
        strftime(timestamp, sizeof(timestamp), "%Y-%m-%dT%H:%M:%SZ", &timeInfo);
        payload += ",\"recorded_at\":\"";
        payload += timestamp;
        payload += "\"";
    } else {
        Serial.println("NTP not ready; sending without optional recorded_at.");
    }
    payload += "}";

    WiFiClient client;
    HTTPClient http;
    http.setTimeout(5000);
    if (!http.begin(client, SERVER_URL)) {
        Serial.println("Cannot initialize HTTP request. Check SERVER_URL.");
        return;
    }
    http.addHeader("Content-Type", "application/json");
    http.addHeader("Accept", "application/json");
    http.addHeader("Authorization", String("Bearer ") + DEVICE_TOKEN);

    int status = http.POST(payload);
    Serial.printf("Temperature: %.2f C | Humidity: %.2f %% | HTTP status: %d\n", temperature, humidity, status);
    if (status > 0) {
        Serial.println(http.getString());
    } else {
        Serial.println(http.errorToString(status));
    }
    http.end();
}

void setup() {
    Serial.begin(115200);
    if (!USE_SIMULATED_READINGS) {
        Wire.begin(SDA, SCL, 50000);
        delay(50);
        if (!connectSensor()) {
            // Check for reversed jumpers once, then restore the documented pinout.
            Wire.end();
            Wire.begin(SCL, SDA, 100000);
            for (uint8_t addr : {0x76, 0x77}) {
                Wire.beginTransmission(addr);
                if (Wire.endTransmission() == 0) {
                    Serial.printf("I2C reversed pins responded at 0x%02X. Check SDA/SCL.\n", addr);
                }
            }
            Wire.end();
            Wire.begin(SDA, SCL, 50000);
        }
    }
    configured = hasConfiguration();
    if (!configured) {
        Serial.println("USB sensor test only. For Wi-Fi, copy include/greenhouse_config.example.h to include/greenhouse_config.h and set Wi-Fi, server IP, and token.");
        return;
    }
    WiFi.mode(WIFI_STA);
    WiFi.setAutoReconnect(true);
    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
    Serial.println("Connecting to Wi-Fi...");
    configTime(0, 0, "pool.ntp.org", "time.google.com");
    lastReading = millis() - INTERVAL_MS;
    lastReconnect = millis();
}

void loop() {
    if (!configured) {
        sendReading();
        delay(3000);
        return;
    }
    unsigned long now = millis();
    if (WiFi.status() != WL_CONNECTED && now - lastReconnect >= RECONNECT_MS) {
        lastReconnect = now;
        WiFi.disconnect();
        WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
        Serial.println("Retrying Wi-Fi...");
    }
    static bool online = false;
    bool connected = WiFi.status() == WL_CONNECTED;
    if (connected && !online) {
        Serial.print("ESP32 IP: ");
        Serial.println(WiFi.localIP());
        lastReading = now - INTERVAL_MS;
    }
    online = connected;
    if (now - lastReading >= (connected && (sensorAddress || USE_SIMULATED_READINGS) ? INTERVAL_MS : 3000UL)) {
        lastReading = now;
        sendReading();
    }
    delay(10);
}
