#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>

const char *ssid = "ESP32-Hotspot";
const char *password = ""; // kosong = open WiFi

WebServer server(80);

// Fungsi baca suhu internal (ESP32 built-in)
float readCPUTemperature()
{
    // Suhu internal ESP32 (tidak super akurat)
    return temperatureRead();
}

void handleRoot()
{
    float t = readCPUTemperature();
    String resp = "{\"data\": "+ String(t) + "}";
    server.send(200, "application/json", resp);
}

void setup()
{
    Serial.begin(115200);

    // ESP32 jadi Hotspot
    Serial.println("Starting Access Point...");
    WiFi.softAP(ssid, password);

    Serial.print("AP IP: ");
    Serial.println(WiFi.softAPIP());

    // Web server
    server.on("/", handleRoot);
    server.begin();
    Serial.println("Web server started");
}

void loop()
{
    server.handleClient();
}
