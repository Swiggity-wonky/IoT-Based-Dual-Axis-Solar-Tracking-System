#pragma once
#include HTU.h;
#include <ESPAsyncWebServer.h>
#include <AsyncTCP.h>


// Web handler functions outside the HTU21D class
void handleTemperature(AsyncWebServerRequest *request) {
    float temp = sensor.readTemperature();
    if (isnan(temp)) {
        request->send(500, "text/plain", "Failed to read temperature");
    } else {
        request->send(200, "text/plain", String(temp));
    }
}

void handleHumidity(AsyncWebServerRequest *request) {
    float humidity = sensor.readHumidity();
    if (isnan(humidity)) {
        request->send(500, "text/plain", "Failed to read humidity");
    } else {
        request->send(200, "text/plain", String(humidity));
    }
}

void handleGraph_Temp(AsyncWebServerRequest *request) {
    handleTemperature(request);  // Use the same logic as handleTemperature
}

void handleGraph_Humidity(AsyncWebServerRequest *request) {
    handleHumidity(request);  // Use the same logic as handleHumidity
}
